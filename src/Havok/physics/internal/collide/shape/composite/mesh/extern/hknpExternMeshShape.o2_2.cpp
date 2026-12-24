// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include <cstdint>
#include <intrin.h>

// @f4 0x14165f7c0
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpExternMeshShape {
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

void hknpClosestPointFuncs_externMeshVsShape_hknpExternMeshShape(Walker* walker, const Query* query, const Context* context,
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
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpExternMeshShape

// @f4 0x14165fa00
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape {
// sets the first transform to the one from the query space into the instance space (not bound yet)
extern void hkTransformf_setMul(hkTransformf* self, const hkTransformf& a, const hkTransformf& b);

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.getColumn(0).m_quad;
    const __m128 c1 = aTb.getColumn(1).m_quad;
    const __m128 c2 = aTb.getColumn(2).m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.getColumn(i);
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.getColumn(3).m_quad = _mm_add_ps(out.getColumn(3).m_quad, aTb.getColumn(3).m_quad);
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
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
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
    void appendSubKey(uint32_t subKey, int numBits)
    {
        const int newSize = m_size + numBits;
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
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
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
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransformf queryToInstance;
        hkTransformf_setMul(&queryToInstance, queryToTarget, instance.m_transform);

        hkTransformf instanceToWorld;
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
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.getColumn(0).m_quad.m128_u32[3] >> 5) & 1;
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape

// @f4 0x14165fd40
namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpExternMeshShape {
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

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpExternMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpExternMeshShape

// @f4 0x14168e020
namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpExternMeshShape {
class Object_14168eb90;

extern Object_14168eb90 hkContainerHeapAllocator_s_alloc;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* byteSize);
    virtual void unk20(void* block, int32_t byteSize);
};

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

struct Object_14168e020 {
    uint32_t* data;
    int32_t count;
    int32_t capacity;
    int32_t unk10;
    int32_t unk14;
};

Object_14168e020* hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpExternMeshShape(Object_14168e020* destination, const Object_14168e020* source)
{
    int32_t available = destination->capacity & 0x3fffffff;
    if (available < source->count) {
        if (destination->capacity >= 0)
            GlobalAllocator()->unk20(destination->data, available * 4);

        int32_t byteSize = source->count * 4;
        destination->data = static_cast<uint32_t*>(GlobalAllocator()->unk18(&byteSize));
        destination->capacity = byteSize / 4;
    }

    int32_t count = source->count;
    uint32_t* destinationData = destination->data;
    destination->count = count;
    uint32_t* sourceData = source->data;
    for (int32_t i = 0; i < count; ++i)
        destinationData[i] = sourceData[i];
    destination->unk10 = source->unk10;
    destination->unk14 = source->unk14;
    return destination;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpExternMeshShape

// @f4 0x14168e1a0
namespace ns_hkcdSimdTree_BuildContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdSimdTree_BuildContext_dtor(void* self);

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
    hkcdSimdTree_BuildContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkcdSimdTree_BuildContext_scalar_deleting_dtor

// @f4 0x14168e1f0
namespace ns_hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpExternMeshShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpExternMeshShape

// @f4 0x14168e270
namespace ns_hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor_hknpExternMeshShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor_hknpExternMeshShape

// @f4 0x14168e2f0
namespace ns_hknpExternMeshShapeBuildContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpExternMeshShapeBuildContext_dtor(void* self);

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
    hknpExternMeshShapeBuildContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hknpExternMeshShapeBuildContext_scalar_deleting_dtor

// @f4 0x14168e340
namespace ns_hknpExternMeshShapeData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpExternMeshShapeData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpExternMeshShapeData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpExternMeshShapeData_scalar_deleting_dtor

// @f4 0x14168e3a0
namespace ns_hkArrayBase_unsigned_int_append {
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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // src: PC_PDB_2019 0x14168e3a0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned int>::_append(hkMemoryAllocator& alloc, const unsigned int* a, int numtoinsert);
}   // namespace ns_hkArrayBase_unsigned_int_append

// @f4 0x14168e440
namespace ns_hkArrayBase_hkcdSimdTree_Node_append {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkcdSimdTree { struct __declspec(align(16)) Node { float m[28]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_14168e440(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkcdSimdTree::Node>::_append_14168e440(hkMemoryAllocator& alloc, const hkcdSimdTree::Node* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkcdSimdTree::Node* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkcdSimdTree::Node(t[i]);
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_append

// @f4 0x14168e520
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_clearAndDeallocate {
// src: PC_PDB_2019 0x14168e520

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_clearAndDeallocate

// @f4 0x14168e570
namespace ns_hkArrayBase_clearAndDeallocate_hknpExternMeshShape {
// src: PC_PDB_2019 0x141571400 (twin 0x14168e570)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t f[6];

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_hknpExternMeshShape(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_clearAndDeallocate_hknpExternMeshShape(alloc);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpExternMeshShape

// @f4 0x14168e640
namespace ns_hkArrayBase_clearAndDeallocate_hknpExternMeshShape_2 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14168e640
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            unsigned int                             unk10;
            unsigned int                             unk14;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpExternMeshShape_2

// @f4 0x14168e710
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_expandBy {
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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14168e710
    T* _expandBy(hkMemoryAllocator& alloc, int n)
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

template hkcdDynamicTree::CodecRawUint* hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_expandBy

// @f4 0x14168e780
namespace ns_hkArrayBase_pushBack_hknpExternMeshShape {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdStaticTree
{
    struct DynamicStorage6;
    struct Codec3Axis6;

    template <class Storage>
    struct Tree
    {
        typedef __m128 Vec16;

        __declspec(align(16)) struct NodeContext
        {
            Vec16 m_part0;
            Vec16 m_part1;
            unsigned int m_e;
            __declspec(align(16)) const Codec3Axis6* m_node;
        };
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x14168e780
template <>
void hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_pushBack(hkMemoryAllocator& alloc, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& t)
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeContext));
    }
    NodeContext* dest = m_data + m_size;
    dest->m_part0 = t.m_part0;
    dest->m_part1 = t.m_part1;
    dest->m_e = t.m_e;
    dest->m_node = t.m_node;
    ++m_size;
}
}   // namespace ns_hkArrayBase_pushBack_hknpExternMeshShape

// @f4 0x14168e7f0
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserve {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};

void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void* hkArrayBase_hkcdDynamicTree_CodecRawUint_reserve(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg4)
    {
        hkArrayUtil_reserve(apArg2, apArg3, apArg1, (apArg4 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg4), 0x30);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserve

// @f4 0x14168e840
namespace ns_hkArrayBase_reserve_hknpExternMeshShape {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e840
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_hknpExternMeshShape

// @f4 0x14168e890
namespace ns_hkArrayBase_reserve_hknpExternMeshShape_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e890
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_hknpExternMeshShape_2

// @f4 0x14168e8e0
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserveExactly {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkcdDynamicTree_CodecRawUint_reserveExactly(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUint_reserveExactly

// @f4 0x14168ea70
namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_hknpExternMeshShape {
namespace hkcdDynamicTree {

struct AnisotropicMetric {};

struct CodecRawUint {
    uint32_t m_next;
    uint32_t m_pad[11];
};

template <class T, class Allocator>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacity;
};

template <int N, class Metric, class Codec>
struct DynamicStorage;

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : AnisotropicMetric {
    hkArray<CodecRawUint, int> m_nodes;
    uint32_t m_firstFree;

    uint32_t allocateNode();
};

}

struct hkResult {
    int m_value;
};

extern "C" hkResult hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>* storage, hkResult* result, int count);

// src: PC_PDB_2019 0x14168ea70
uint32_t hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::allocateNode()
{
    hkResult reserveResult;
    if (m_firstFree == 0)
        hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(this, &reserveResult, 1);

    int newNode = static_cast<int>(m_firstFree);
    m_firstFree = m_nodes.m_data[newNode].m_next;
    return static_cast<uint32_t>(newNode);
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_hknpExternMeshShape

// @f4 0x14168eb90
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_clear {
class Object_14168eb90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_14168eb90 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t unk1c;
    uint32_t field20;
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_clear(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Object_14168eb90* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->field10 = 0;
    *(uint64_t*)&buffer->unk1c = 0;
    buffer->field18 = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_clear

// @f4 0x14168ec00
namespace ns_hkArrayBase_clear_hknpExternMeshShape {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x14168ec00
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::clear();
}   // namespace ns_hkArrayBase_clear_hknpExternMeshShape

// @f4 0x14168eca0
namespace ns_hkArrayBase_clear_hknpExternMeshShape_2 {
// src: PC_PDB_2019 0x14168eca0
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

struct MinMaxLevel
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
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

// src: PC_PDB_2019 0x14168eca0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel>;
}   // namespace ns_hkArrayBase_clear_hknpExternMeshShape_2

// @f4 0x14168ed30
namespace ns_hkArray_clearAndDeallocate_hknpExternMeshShape {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168ed30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpExternMeshShape

// @f4 0x14168ed90
namespace ns_hkArray_clearAndDeallocate_hknpExternMeshShape_2 {
// src: PC_PDB_2019 0x141572400 (twin 0x14168ed90)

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
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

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
}   // namespace ns_hkArray_clearAndDeallocate_hknpExternMeshShape_2

// @f4 0x14168ee50
namespace ns_hkArray_clearAndDeallocate_hknpExternMeshShape_3 {
// src: PC_PDB_2019 0x14168ee50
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

struct Elem
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrOut<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpExternMeshShape_3

// @f4 0x14168ef10
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14168ef10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14168ef70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdSimdTreeUtils_CompactAndCount_GenericSimd_compactAndCount_hkVector4fComparison_hkIntVector_hkIntVector {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Number of bits set in a 4-bit comparison mask.
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];

namespace hkcdSimdTreeUtils
{
	// Sorts the keys in decreasing order and applies the same permutation to the values.
	__forceinline void sort(hkVector4f& keys, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
	{
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XXZZ>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::YYWW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::YXWZ>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::YXWZ>(vIn);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, vIn);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYXY>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::ZWZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::ZWXY>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::ZWXY>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYYW>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::XZZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::XZYW>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::XZYW>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
	}

	struct CompactAndCount_GenericSimd
	{
		static int compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut);
	};
}

// Moves the selected lanes of vIn to the front of vOut, keeping their order, and returns how many there are.
// src: PC_PDB_2019 0x14168ef70
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
{
	hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
	keys.zeroIfFalse(comp);
	sort(keys, vIn, vOut);
	return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
}
}   // namespace ns_hkcdSimdTreeUtils_CompactAndCount_GenericSimd_compactAndCount_hkVector4fComparison_hkIntVector_hkIntVector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
