// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x1415448e0
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpStaticCompoundShape {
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

void hknpClosestPointFuncs_externMeshVsShape_hknpStaticCompoundShape(Walker* walker, const Query* query, const Context* context,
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
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpStaticCompoundShape

// @f4 0x141544b20
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpStaticCompoundShape {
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
void hknpClosestPointFuncs_compoundVsShape_hknpStaticCompoundShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpStaticCompoundShape

// @f4 0x141544e60
namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpStaticCompoundShape {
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

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpStaticCompoundShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpStaticCompoundShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpStaticCompoundShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpStaticCompoundShape(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpStaticCompoundShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpStaticCompoundShape

// @f4 0x141545b20
namespace ns_hkMemoryAllocator_bufAlloc_hkAabb {
extern "C" void* hkMemoryAllocator_bufAlloc_hkAabb(void* self, uint32_t* value)
{
    uint32_t arg = *value << 5;
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint32_t*)>(vtable[3])(self, &arg);
    *value = static_cast<uint32_t>(static_cast<int32_t>(arg) / 32);
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkAabb

// @f4 0x141545b60
namespace ns_hkMemoryAllocator_bufAlloc_unsigned_int64 {
// hkMemoryAllocator: vtable pointer is its only member.  // src: PDB 1.10.155
struct hkMemoryAllocatorVtbl;

struct hkMemoryAllocator
{
	hkMemoryAllocatorVtbl* vtable;
};

// bufAlloc occupies vtable slot 3 (offset 0x18).  // src: PDB 1.10.155
struct hkMemoryAllocatorVtbl
{
	void* (*unknown0)();
	void* (*unknown1)();
	void* (*unknown2)();
	void* (*bufAlloc)(hkMemoryAllocator* self, int* reqNumInOut);
};

// hkMemoryAllocator::_bufAlloc<unsigned __int64>  // src: PDB 1.10.155
unsigned long long* hkMemoryAllocator_bufAlloc_unsigned_int64(hkMemoryAllocator* self, int* reqNumInOut)
{
	int n = 8 * *reqNumInOut;
	void* mem = self->vtable->bufAlloc(self, &n);
	*reqNumInOut = n / 8;
	return (unsigned long long*)mem;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_unsigned_int64

// @f4 0x141545ea0
namespace ns_hkcdTreeQueries_aabbCastExternal_hknpStaticCompoundShape {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpStaticCompoundShape_12(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141545ea0
void hkcdTreeQueries_aabbCast(const void* tree, const Ray& ray, const __m128& halfExtents, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_12(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_aabbCastExternal_hknpStaticCompoundShape

// @f4 0x141546000
namespace ns_hkcdTreeQueries_aabbCastExternal_hknpStaticCompoundShape_2 {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpStaticCompoundShape_13(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141546000
void hkcdTreeQueries_aabbCast(const void* tree, const Ray& ray, const __m128& halfExtents, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_13(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_aabbCastExternal_hknpStaticCompoundShape_2

// @f4 0x1415462e0
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape_2 {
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

struct hkAabb {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_15(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x1415462e0
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpStaticCompoundShape_15(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape_2

// @f4 0x141546460
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape_3 {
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

struct hkAabb {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_16(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x141546460
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpStaticCompoundShape_16(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape_3

// @f4 0x1415465e0
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape_4 {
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

struct hkAabb {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_17(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x1415465e0
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpStaticCompoundShape_17(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape_4

// @f4 0x141546760
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape {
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

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_18(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141546760
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_18(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape

// @f4 0x1415468a0
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape_2 {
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

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_19(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x1415468a0
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_19(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape_2

// @f4 0x1415469e0
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape_3 {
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

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_20(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x1415469e0
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_20(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape_3

// @f4 0x141546b20
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape_4 {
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

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hknpStaticCompoundShape_21(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141546b20
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_21(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpStaticCompoundShape_4

// @f4 0x141548c80
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape_5 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x141548d80

struct FilterBits {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject {
    char pad0[8];
    FilterBits* m_filter;
};

struct Aabb {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper {
    QueryObject* m_query;
    char pad0[8];
    Aabb m_aabb;
};

struct NodeContext {
    Aabb m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb& a, const Aabb& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper& q, const NodeContext& node)
{
    QueryObject* query = q.m_query;
    if (query->m_filter)
    {
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((query->m_filter->m_bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return overlaps(node.m_aabb, q.m_aabb) ? 1u : 0u;
}

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hkn in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks:)
extern "C" int hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape_3(Wrapper& q, const NodeContext* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape_5

// @f4 0x141548d80
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape_6 {
// src: PC_PDB_2019 0x141548d80

struct FilterBits {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject {
    char pad0[8];
    FilterBits* m_filter;
};

struct Aabb {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper {
    QueryObject* m_query;
    char pad0[8];
    Aabb m_aabb;
};

struct NodeContext {
    Aabb m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb& a, const Aabb& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper& q, const NodeContext& node)
{
    QueryObject* query = q.m_query;
    if (query->m_filter)
    {
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((query->m_filter->m_bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return overlaps(node.m_aabb, q.m_aabb) ? 1u : 0u;
}

extern "C" int hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape_4(Wrapper& q, const NodeContext* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape_6

// @f4 0x14154a770
namespace ns_hknpCompoundShapeInternals_castRayImpl_hknpStaticCompoundShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char string_92;
extern char hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2;
extern char hkBaseObject_vftable;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern uint32_t hkMonitorStream_m_instance;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void hkcdTreeQueries_visible_hknpStaticCompoundShape(void* table, void* source, ScaleAndTransformCollector* collector);
void hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void hknpCompoundShapeInternals_castRayImpl_hknpStaticCompoundShape(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2;
    collector.field_50 = g_vectorfConstants_34_m128_f32_0;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        hkcdTreeQueries_visible_hknpStaticCompoundShape(target->table->field_10, source->field_20, &collector);
    else
        hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape(target->table->field_10, source->field_20, &collector);
    collector.vtable = &hkBaseObject_vftable;

    RecordTimer(timers, &string_92);
}
}   // namespace ns_hknpCompoundShapeInternals_castRayImpl_hknpStaticCompoundShape

// @f4 0x14154a8b0
namespace ns_hknpCompoundShapeInternals_castRayImpl_hknpStaticCompoundShape_2 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char string_92;
extern char hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2;
extern char hkBaseObject_vftable;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern uint32_t hkMonitorStream_m_instance;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void hkcdTreeQueries_visible_hknpStaticCompoundShape_2(void* table, void* source, ScaleAndTransformCollector* collector);
void hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape_2(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void hknpCompoundShapeInternals_castRayImpl_hknpStaticCompoundShape_2(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2;
    collector.field_50 = g_vectorfConstants_34_m128_f32_0;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        hkcdTreeQueries_visible_hknpStaticCompoundShape_2(target->table->field_10, source->field_20, &collector);
    else
        hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape_2(target->table->field_10, source->field_20, &collector);
    collector.vtable = &hkBaseObject_vftable;

    RecordTimer(timers, &string_92);
}

}   // namespace ns_hknpCompoundShapeInternals_castRayImpl_hknpStaticCompoundShape_2

// @f4 0x14154b3d0
namespace ns_hkcdStaticTree_Tree_collectLeavesWithCollector {
// Node in the tree's packed six-byte storage. // src: PDB 1.10.155
struct hkcdStaticTreeNode
{
    unsigned char unused[3];
    signed char m_hiData;
    unsigned short m_loData;
};

// Array of leaf indices gathered by the collector. // src: PDB 1.10.155
struct hkIntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Collects leaf indices while walking the tree. // src: PDB 1.10.155
struct LeafIndexCollector
{
    hkIntArray* m_indicesArray;
};

// Static collision tree with dynamically stored nodes. // src: PDB 1.10.155
struct hkcdStaticTree
{
    hkcdStaticTreeNode* m_nodeData;
};

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(void* allocator, void** data, int itemSize);

// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::collectLeavesWithCollector
// // src: PDB 1.10.155
void collectLeavesWithCollector(hkcdStaticTree* tree, int node, LeafIndexCollector* collector)
{
    int currentNode = node;
    int lastNode = node;
    int cursor = node;
    do
    {
        uintptr_t nodeAddr = (uintptr_t)(cursor * 6) + (uintptr_t)tree->m_nodeData;
        signed char hiData = *(signed char*)(nodeAddr + 3);
        if (hiData < 0)
        {
            int childIndex = currentNode + 2 * (*(unsigned short*)(nodeAddr + 4) | (((unsigned char)hiData & 0x7F) << 16));
            if (lastNode > childIndex)
                childIndex = lastNode;
            lastNode = childIndex;
        }
        else
        {
            hkIntArray* indices = collector->m_indicesArray;
            if (indices->m_size == (indices->m_capacityAndFlags & 0x3FFFFFFF))
                hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (void**)&indices->m_data, 4);
            indices->m_data[indices->m_size++] = currentNode;
        }
        ++currentNode;
        ++cursor;
    } while (currentNode <= lastNode);
}
}   // namespace ns_hkcdStaticTree_Tree_collectLeavesWithCollector

// @f4 0x14154b660
namespace ns_hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShapeTree_u_int {
// The query record passed to hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShape.
struct Query
{
    __m128  a;      // 0x00
    __m128  b;      // 0x10
    int32_t flags;  // 0x20
    uint8_t unk24[0xc];
    void*   owner;  // 0x30
};

struct Object;
bool hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShape(Object* object, Query* query, void* result);

struct Object
{
    bool hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShapeTree_u_int(void* result);

    void*    owner;   // 0x00
    uint32_t enabled; // 0x08
    uint8_t  unk0C[4];
    __m128   a;       // 0x10
    __m128   b;       // 0x20
};

bool Object::hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShapeTree_u_int(void* result)
{
    if (enabled)
    {
        Query query;
        query.a = a;
        query.b = b;
        query.flags = 0;
        query.owner = owner;
        return hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShape(this, &query, result);
    }
    return false;
}
}   // namespace ns_hkcdStaticTree_Filtering_1_computeFilter_hknpStaticCompoundShapeTree_hknpStaticCompoundShapeTree_u_int

// @f4 0x14154be10
namespace ns_hkArrayUtil_destruct_hknpStaticCompoundShape {
// src: PC_PDB_2019 0x14154be10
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14154be10
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class Arr
{
public:
	__int64* m_data;
	int m_size;
	int m_capacityAndFlags;

	~Arr()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(__int64));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	Arr m_items;
	char m_pad[0x30];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpStaticCompoundShape

// @f4 0x14154be90
namespace ns_hkArrayUtil_destruct_hknpStaticCompoundShape_2 {
// One element of the array being released.  src: reasoned name
// (an array block: data, size, capacity packed with flags; the element stride
// is 32 bytes)
struct ArrayEntry {
    void* data;                 // 0x00
    uint32_t size;              // 0x08
    int32_t capacityAndFlags;   // 0x0c (bit 31: do not deallocate)
    uint8_t unknown010[0x10];   // 0x10
};

// The engine's global memory allocator.  src: reasoned name
// (the object at hkContainerHeapAllocator_s_alloc; its vtable entry +0x20 releases a block)
struct MemoryAllocator {
    virtual void v0();                              // 0x00
    virtual void v1();                              // 0x08
    virtual void v2();                              // 0x10
    virtual void v3();                              // 0x18
    virtual void bufFree(void* block, int bytes);   // 0x20
};

extern "C" MemoryAllocator hkContainerHeapAllocator_s_alloc;

// Releases every element's block and marks the element as not owning memory.
// src: reasoned name (array block release helper)
void hkArrayUtil_destruct_hknpStaticCompoundShape(ArrayEntry* entries, int count)
{
    MemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;

    for (int i = count - 1; i >= 0; --i)
    {
        ArrayEntry& entry = entries[i];
        entry.size = 0;
        if (entry.capacityAndFlags >= 0)
            allocator->bufFree(entry.data,
                               static_cast<int>((entry.capacityAndFlags & 0x3fffffffu) * 8));
        entry.data = 0;
        entry.capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpStaticCompoundShape_2

// @f4 0x141564520
namespace ns_hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpStaticCompoundShape_24(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141564520
void hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_24(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape

// @f4 0x141564680
namespace ns_hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpStaticCompoundShape_25(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141564680
void hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpStaticCompoundShape_25(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape_2

// @f4 0x14156ed70
namespace ns_hkcdTreeQueries_visible_hknpStaticCompoundShape {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpStaticCompoundShape_26(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14156ed70
bool hkcdTreeQueries_visible(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hknpStaticCompoundShape_26(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace ns_hkcdTreeQueries_visible_hknpStaticCompoundShape

// @f4 0x14156eed0
namespace ns_hkcdTreeQueries_visible_hknpStaticCompoundShape_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpStaticCompoundShape_27(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14156eed0
bool hkcdTreeQueries_visible(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hknpStaticCompoundShape_27(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace ns_hkcdTreeQueries_visible_hknpStaticCompoundShape_2

// @f4 0x141571050
namespace ns_hknpStaticCompoundShapeKeyMask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompoundShapeInternalsKeyMask_dtor(void* self);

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
    hknpCompoundShapeInternalsKeyMask_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hknpStaticCompoundShapeKeyMask_scalar_deleting_dtor

// @f4 0x141571120
namespace ns_hkArrayBase_unsigned_int64_append {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571120
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase141571120<T>::_append(hkMemoryAllocator& alloc, const T* a, int numElems)
{
    int newSize = m_size + numElems;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy(m_data + m_size, a, numElems);
    m_size = newSize;
}

template class hkArrayBase141571120<Element>;
}   // namespace ns_hkArrayBase_unsigned_int64_append

// @f4 0x1415711c0
namespace ns_hkArrayBase_hknpShapeKeyMask_clearAndDeallocate {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpShapeKeyMask_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpShapeKeyMask_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpShapeKeyMask_clearAndDeallocate

// @f4 0x141571220
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_clearAndDeallocate {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hkcdStaticTree {
public:
    // class key unknown (no RTTI)
    struct Codec3Axis6 {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkcdStaticTree::Codec3Axis6>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkcdStaticTree::Codec3Axis6)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_clearAndDeallocate

// @f4 0x141571270
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_clearAndDeallocate {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element64
{
    unsigned char unknown000[0x40];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hkcdDynamicTree_CodecRawUlong_clearAndDeallocate(MemoryAllocator& allocator);

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hkcdDynamicTree_CodecRawUlong_clearAndDeallocate(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_clearAndDeallocate

// @f4 0x1415712d0
namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape

// @f4 0x141571330
namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_2 {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    void clear() throw() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
    }
};

struct Entry64 {
    hkArray<uint64_t> items;
    uint64_t extra0;
    uint64_t extra1;
    uint64_t extra2;
    uint64_t extra3;
    uint64_t extra4;
    uint64_t extra5;
};

void hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_2(hkArray<Entry64>* array, hkMemoryAllocator* allocator) throw()
{
    Entry64* base = array->data;
    for (int32_t i = array->size - 1; i >= 0; --i) {
        base[i].~Entry64();
    }
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        allocator->bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * sizeof(Entry64));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_2

// @f4 0x141571400
namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_3 {
// src: PC_PDB_2019 0x141571400 (twin 0x141571400)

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
    uint64_t f[2];

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 8);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_3(hkMemoryAllocator& alloc) {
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
    a->hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_3(alloc);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_3

// @f4 0x1415714d0
namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_4 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_4(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_4(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpStaticCompoundShape_4

// @f4 0x141571520
namespace ns_hkArrayBase_unsigned_int64_clearAndDeallocate {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_unsigned_int64_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_unsigned_int64_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_unsigned_int64_clearAndDeallocate

// @f4 0x141571580
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_expandBy {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* hkArrayBase_hkcdDynamicTree_CodecRawUlong_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::hkArrayBase_hkcdDynamicTree_CodecRawUlong_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_expandBy

// @f4 0x1415715f0
namespace ns_hkArrayBase_expandBy_hknpStaticCompoundShape {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* hkArrayBase_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::hkArrayBase_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_expandBy_hknpStaticCompoundShape

// @f4 0x141571660
namespace ns_hkArrayBase_expandOne_hknpStaticCompoundShape {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_hknpStaticCompoundShape(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_hknpStaticCompoundShape(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_expandOne_hknpStaticCompoundShape

// @f4 0x1415716b0
namespace ns_hkArrayBase_expandOne_hknpStaticCompoundShape_2 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hknpStaticCompoundShape_2(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hknpStaticCompoundShape_2

// @f4 0x141571700
namespace ns_hkArrayBase_unsigned_int64_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_unsigned_int64_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_unsigned_int64_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_unsigned_int64_pushBack

// @f4 0x141571750
namespace ns_hkArrayBase_hknpShapeKeyMask_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpShapeKeyMask_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpShapeKeyMask_reserve

// @f4 0x1415717a0
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_reserve {
// A hash slot filled in by the insertion helper.
struct HashSlot
{
    uint32_t value;
};

// The table whose live-entry count sits at 0x0C.
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

// Looks up a proportional hash slot, inserting or clearing it as needed.
HashSlot* hkArrayBase_hkcdStaticTree_Codec3Axis6_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 6);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_reserve

// @f4 0x1415717f0
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkcdDynamicTree_CodecRawUlong_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_reserve

// @f4 0x141571840
namespace ns_hkArrayBase_reserve_hknpStaticCompoundShape {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hknpStaticCompoundShape(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hknpStaticCompoundShape

// @f4 0x141571890
namespace ns_hkArrayBase_reserve_hknpStaticCompoundShape_2 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hknpStaticCompoundShape_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hknpStaticCompoundShape_2

// @f4 0x1415718e0
namespace ns_hkArrayBase_reserve_hknpStaticCompoundShape_3 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hknpStaticCompoundShape_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hknpStaticCompoundShape_3

// @f4 0x141571930
namespace ns_hkArrayBase_unsigned_int64_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_unsigned_int64_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_unsigned_int64_reserve

// @f4 0x141571980
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkcdDynamicTree_CodecRawUlong_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_reserveExactly

// @f4 0x1415719e0
namespace ns_hkArrayBase_unsigned_int_setSize_hkMemoryAllocator_int_u_int {
// src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill) for a 4-byte element): reserves max(n, twice the capacity)
// through hkArrayUtil::_reserve when needed, fills the new elements with the given value, and sets the size to n.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x4];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1415719e0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1415719e0<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

template class hkArrayBase1415719e0<Element>;
}   // namespace ns_hkArrayBase_unsigned_int_setSize_hkMemoryAllocator_int_u_int

// @f4 0x141571a70
namespace ns_hkArrayBase_hknpShapeKeyMask_setSize {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void hkArrayBase_hknpShapeKeyMask_setSize(PointerArray* array, ArrayAllocator* allocator, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace ns_hkArrayBase_hknpShapeKeyMask_setSize

// @f4 0x141571b00
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_setSize {
// src: Havok (hkArrayBase<T>::_setSize for a 6-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x6];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571b00
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141571b00<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141571b00<Element>;
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_setSize

// @f4 0x141571b60
namespace ns_hkArrayBase_unsigned_int64_setSize_hkMemoryAllocator_int_u_int64 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

extern void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

struct hkPointerArray
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n, void* const& fill);
};

// src: reasoned name (Havok hkArrayBase::_setSize for an 8-byte element: grow, then fill the new slots)
void hkPointerArray::_setSize(hkMemoryAllocator& alloc, int n, void* const& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 8);
    }
    int count = n - m_size;
    void** dst = m_data + m_size;
    for (int i = 0; i < count; i++)
        dst[i] = fill;
    m_size = n;
}
}   // namespace ns_hkArrayBase_unsigned_int64_setSize_hkMemoryAllocator_int_u_int64

// @f4 0x141571d30
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_addHit_hknpStaticCompoundShape {
// src: PC_PDB_2019 0x141571d30

class hkTransformf;

class hkVector4f
{
public:
    __m128 m_quad;

    inline void mul(hkVector4f const& a)
    {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    inline void _setTransformedPos(hkTransformf const& t, hkVector4f const& v);
    inline void _setRotatedDir(hkTransformf const& t, hkVector4f const& v);
    inline void normalize();
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];   // col0, col1, col2
    hkVector4f m_translation;
};

extern __m128 hkMath_hkSse_floatThree;    // 1.5  (rsqrt Newton constant)
extern __m128 hkMath_hkSse_floatHalf;    // 0.5  (rsqrt Newton constant)

struct hknpCollisionResult;

class hknpCollisionQueryCollector
{
public:
    virtual void v0() = 0;                     // slot 0
    virtual void v1() = 0;                     // slot 1
    virtual void v2() = 0;                     // slot 2
    virtual void addHit(hknpCollisionResult const& hit) = 0;  // slot 3

    void* m_field8;                            // 0x08..0x10
    hkVector4f m_field10;                      // 0x10..0x20
};

struct hknpCollisionResult
{
    hkVector4f m_position;     // 0x00
    hkVector4f m_normal;       // 0x10
    float m_fraction;          // 0x20
    float m_fraction_pad;      // 0x24
    unsigned char m_queryBodyInfo[16]; // 0x28..0x38
    unsigned char m_queryBodyInfo2[8]; // 0x38..0x40
    unsigned char m_hitBodyInfo[24];   // 0x40..0x58
    int m_queryType;           // 0x58
    int m_queryType2;          // 0x5c
};

class hknpStaticCompoundShapeInternals
{
};

void hkVector4f::_setTransformedPos(hkTransformf const& t, hkVector4f const& v)
{
    __m128 vy = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 vx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 vz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, t.m_rotation[1].m_quad),
                                             _mm_mul_ps(vx, t.m_rotation[0].m_quad)),
                                   _mm_mul_ps(vz, t.m_rotation[2].m_quad)),
                        t.m_translation.m_quad);
}

void hkVector4f::_setRotatedDir(hkTransformf const& t, hkVector4f const& v)
{
    __m128 vy = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 vx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 vz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, t.m_rotation[1].m_quad),
                                   _mm_mul_ps(vx, t.m_rotation[0].m_quad)),
                        _mm_mul_ps(vz, t.m_rotation[2].m_quad));
}

void hkVector4f::normalize()
{
    __m128 n2 = _mm_mul_ps(m_quad, m_quad);
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(n2, n2, 0x55), _mm_shuffle_ps(n2, n2, 0)), _mm_shuffle_ps(n2, n2, 0xaa));
    __m128 r = _mm_rsqrt_ps(len2);
    r = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(len2, r), r)), _mm_mul_ps(r, hkMath_hkSse_floatHalf));
    m_quad = _mm_mul_ps(m_quad, r);
}

template <class TR>
class hknpCompoundShapeInternals
{
public:
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;                    // 0x20
        hkVector4f m_invScale;                 // 0x30
        hkTransformf const* m_transform;       // 0x40
        hknpCollisionQueryCollector* m_childCollector; // 0x48

        virtual void addHit(hknpCollisionResult const& flippedHit);
    };
};

template <class TR>
void hknpCompoundShapeInternals<TR>::ScaleAndTransformCollector::addHit(hknpCollisionResult const& flippedHit)
{
    hknpCollisionResult hit = flippedHit;
    hit.m_position.mul(m_scale);
    hit.m_position._setTransformedPos(*m_transform, hit.m_position);
    hit.m_normal.mul(m_invScale);
    hit.m_normal._setRotatedDir(*m_transform, hit.m_normal);
    hit.m_normal.normalize();
    m_childCollector->addHit(hit);
    m_field10.m_quad = m_childCollector->m_field10.m_quad;
}

template class hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>;
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_addHit_hknpStaticCompoundShape

// @f4 0x141571e40
namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_hknpStaticCompoundShape {
struct PoolEntry {
    int64_t next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct GrowTag {
    uint64_t unk00;
};

// A pool of 64-byte entries chained into a free list by index.
struct EntryPool {
    PoolEntry* entries;
    uint64_t unk08;
    int64_t freeHead;
};

void hkcdDynamicTree_DynamicStorage_reserveNodes_hknpStaticCompoundShape(EntryPool* pool, GrowTag* tag, uint32_t count);

// Takes a free entry index, growing the pool first when none is free.
int64_t hkcdDynamicTree_DynamicStorage_allocateNode_hknpStaticCompoundShape(EntryPool* pool) {
    if (!pool->freeHead) {
        GrowTag tag;
        hkcdDynamicTree_DynamicStorage_reserveNodes_hknpStaticCompoundShape(pool, &tag, 1);
    }
    int64_t head = pool->freeHead;
    pool->freeHead = pool->entries[static_cast<int32_t>(head)].next;
    return head;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_hknpStaticCompoundShape

// @f4 0x141571ea0
namespace ns_hkcdStaticTree_Tree_LeafIndexCollector_append {
struct Array
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct Container
{
    Array* array;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, Array* array, int entrySize);

void hkcdStaticTree_Tree_LeafIndexCollector_append(Container* object, void* owner, uint32_t value)
{
    Array* array = object->array;
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(uint32_t));
    array->entries[array->count++] = value;
}
}   // namespace ns_hkcdStaticTree_Tree_LeafIndexCollector_append

// @f4 0x141571f70
namespace ns_hknpCompoundShapeInternalsKeyMask_calcSize {
struct Obj
{
    int hknpCompoundShapeInternalsKeyMask_calcSize();
};

int Obj::hknpCompoundShapeInternalsKeyMask_calcSize()
{
    return 0x30;
}
}   // namespace ns_hknpCompoundShapeInternalsKeyMask_calcSize

// @f4 0x141571f80
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_clear

// @f4 0x141571f90
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_clear {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern uint64_t hkContainerHeapAllocator_s_alloc[];

namespace hkcdDynamicTree {

struct DynamicStoragePtr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t m_firstFree;
};

template <typename Storage>
struct Tree : public Storage {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned __int64 m_root;

    void clear();
};

// src: PC_PDB_2019 0x141571f90
template <>
void Tree<DynamicStoragePtr>::clear() {
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
}

}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_clear
