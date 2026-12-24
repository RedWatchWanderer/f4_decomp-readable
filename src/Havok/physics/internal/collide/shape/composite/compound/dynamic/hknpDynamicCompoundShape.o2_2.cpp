// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1415261d0
namespace ns_hkcdTreeQueries_aabbCastExternal_hknpDynamicCompoundShape {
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
void __fastcall hkcdTreeQueries_unary_hknpDynamicCompoundShape_7(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[2];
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
// src: PC_PDB_2019 0x1415261d0
void hkcdTreeQueries_aabbCast(const void* tree, const Ray& ray, const __m128& halfExtents, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_7(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_aabbCastExternal_hknpDynamicCompoundShape

// @f4 0x141526630
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpDynamicCompoundShape {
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
void __fastcall hkcdTreeQueries_unary_hknpDynamicCompoundShape_10(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[2];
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

struct Aabb {
    __m128 minV;
    __m128 maxV;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Aabb aabb;
};

// Allocates a LIFO-backed traversal stack and runs an AABB overlap tree query.
// src: PC_PDB_2019 0x141526630
void hkcdTreeQueries_aabbOverlaps(const void* tree, const Aabb& aabb, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.aabb = aabb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_10(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpDynamicCompoundShape

// @f4 0x141526770
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpDynamicCompoundShape_2 {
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
void __fastcall hkcdTreeQueries_unary_hknpDynamicCompoundShape_11(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[2];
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

struct Aabb {
    __m128 minV;
    __m128 maxV;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Aabb aabb;
};

// Allocates a LIFO-backed traversal stack and runs an AABB overlap tree query.
// src: PC_PDB_2019 0x141526770
void hkcdTreeQueries_aabbOverlaps(const void* tree, const Aabb& aabb, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.aabb = aabb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_11(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpDynamicCompoundShape_2

// @f4 0x141526d30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape {
// twin propagate: copied from matched 0x141527a60 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141527a60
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
    unsigned char pad[0x48];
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

int hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape(AabbCastWrapperExternal& q, const NodeContext* c)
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
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141526e80
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141526e80
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape_2

// @f4 0x141526f70
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape_3 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141526f70
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpDynamicCompoundShape_3

// @f4 0x1415283b0
namespace ns_hknpCompoundShapeInternals_castRayImpl_hknpDynamicCompoundShape {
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
extern char hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable;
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

void hkcdTreeQueries_visible_hknpDynamicCompoundShape(void* table, void* source, ScaleAndTransformCollector* collector);
void hkcdTreeQueries_rayCastExternal_hknpDynamicCompoundShape(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void hknpCompoundShapeInternals_castRayImpl_hknpDynamicCompoundShape(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable;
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
        hkcdTreeQueries_visible_hknpDynamicCompoundShape(target->table->field_10, source->field_20, &collector);
    else
        hkcdTreeQueries_rayCastExternal_hknpDynamicCompoundShape(target->table->field_10, source->field_20, &collector);
    collector.vtable = &hkBaseObject_vftable;

    RecordTimer(timers, &string_92);
}
}   // namespace ns_hknpCompoundShapeInternals_castRayImpl_hknpDynamicCompoundShape

// @f4 0x141528840
namespace ns_hkcdTreeQueries_closest_hknpDynamicCompoundShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot of the per-thread memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct SimdReal
{
    __m128 real;
    SimdReal() {}
    void operator=(const SimdReal& v) { real = v.real; }
};

// Constant 0.5 in every lane.
extern SimdReal g_vectorfConstants_18_m128_f32_0;

struct Vector4
{
    __m128 quad;
    Vector4() {}
    void operator=(const Vector4& v) { quad = v.quad; }
    void SetAdd(const Vector4& a, const Vector4& b) { quad = _mm_add_ps(a.quad, b.quad); }
    void SetSub(const Vector4& a, const Vector4& b) { quad = _mm_sub_ps(a.quad, b.quad); }
    void SetMul(const Vector4& v, const SimdReal& s) { quad = _mm_mul_ps(v.quad, s.real); }
};

struct Aabb
{
    Vector4 min;
    Vector4 max;
    void GetCenter(Vector4& center) const
    {
        Vector4 sum;
        sum.SetAdd(min, max);
        center.SetMul(sum, g_vectorfConstants_18_m128_f32_0);
    }
    void GetHalfExtents(Vector4& halfExtents) const
    {
        Vector4 extents;
        extents.SetSub(max, min);
        halfExtents.SetMul(extents, g_vectorfConstants_18_m128_f32_0);
    }
};

// Per-thread last-in-first-out allocator used for temporary stack memory.
struct LifoAllocator
{
    const void* const* vtable;
    void* impl;
    int slabSize;
    char* cur;
    char* end;
    char* firstNonLifoEnd;

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);

    void* Allocate(int numBytes)
    {
        char* p = cur;
        char* next = p + numBytes;
        if (numBytes <= slabSize && next <= end)
        {
            cur = next;
            return p;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    void Free(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(p) + alignedSize == cur && firstNonLifoEnd != p)
            cur = static_cast<char*>(p);
        else
            hkLifoAllocator_slowBlockFree(p, alignedSize);
    }
};

struct MemoryRouter
{
    LifoAllocator stack;
};

inline LifoAllocator& GetStackAllocator()
{
    return static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->stack;
}

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int numBytes);
    virtual void BlockFree(void* p, int numBytes);
    virtual void* BufAlloc(int& numBytes);
    virtual void BufFree(void* p, int numBytes);
};

// Heap allocator used by containers.
extern MemoryAllocator hkContainerHeapAllocator_s_alloc;

// Growable array of 16-bit values on the container heap.
struct UInt16Array
{
    uint16_t* data;
    int size;
    int capacityAndFlags;

    UInt16Array() : data(0), size(0), capacityAndFlags(0x80000000) {}

    void Destroy()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            MemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->BufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

inline void* AllocateStack(int numBytes)
{
    return GetStackAllocator().Allocate(numBytes);
}

inline void DeallocateStack(void* p, int numBytes)
{
    GetStackAllocator().Free(p, numBytes);
}

// Array of node indices whose first block lives on the thread's stack allocator.
struct NodeStack : UInt16Array
{
    uint16_t* localMemory;
    int initialCapacity;

    NodeStack(int capacity)
    {
        initialCapacity = capacity;
        data = static_cast<uint16_t*>(AllocateStack((capacity * 2 + 127) & ~127));
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    void ReleaseLocalMemory()
    {
        if (localMemory == data)
            size = 0;
        DeallocateStack(localMemory, (initialCapacity * 2 + 127) & ~127);
    }
};

struct DynamicTree;
struct ClosestCollector;

// Query state for the closest-node search of an AABB against the tree.
struct AabbClosestQuery
{
    ClosestCollector* collector;
    Aabb aabb;
    Vector4 center;
    Vector4 halfExtents;
    SimdReal distance;
    int hits;
};

void hkcdTreeQueries_unary_hknpDynamicCompoundShape_12(const DynamicTree* tree, NodeStack& stack, AabbClosestQuery& query);

SimdReal hkcdTreeQueries_closest_hknpDynamicCompoundShape(const DynamicTree* tree, const Aabb& aabb, ClosestCollector* collector, const SimdReal& maxDistance)
{
    AabbClosestQuery query;
    query.collector = collector;
    aabb.GetCenter(query.center);
    aabb.GetHalfExtents(query.halfExtents);
    query.aabb = aabb;
    query.hits = 0;
    query.distance = maxDistance;
    NodeStack stack(64);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_12(tree, stack, query);
    // The stack has no destructor: release its block, then the array.
    stack.ReleaseLocalMemory();
    stack.Destroy();
    return query.distance;
}
}   // namespace ns_hkcdTreeQueries_closest_hknpDynamicCompoundShape

// @f4 0x1415289d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_collectLeavesWithCollector_hknpDynamicCompoundShape {
// hkcdDynamicTree::Tree<DynamicStorage16>::collectLeavesWithCollector<UpdateNodeToLeafMapping>: walk the leaves
// under a node left to right without a stack and record each leaf's node index in the shape instance it refers to.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        void collectLeavesWithCollector(Index node, COLLECTOR& collector) const;
    };
};

// Private stand-in: only the instance array (+0x60, 0x80-byte instances) is touched here.
struct hknpDynamicCompoundShapeInstanceStandIn
{
    hkUint8 m_pad0[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_pad40[0x40];
};

class hknpDynamicCompoundShape
{
public:
    hkUint8 m_pad0[0x60];
    hknpDynamicCompoundShapeInstanceStandIn* m_instances;
};

struct hknpDynamicCompoundShapeInternals
{
    // Private stand-in: stores each leaf's node index (tagged 0x3f000000) in the instance the leaf refers to.
    struct UpdateNodeToLeafMapping
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            const hkInt16 instanceId = (hkInt16)tree.getChild(leaf, 1);
            m_shape->m_instances[instanceId].m_leafIndex = leaf | 0x3f000000;
        }

        hknpDynamicCompoundShape* m_shape;
    };
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> hkcdDynamicTree16;

// src: PC_PDB_2019 0x1415289d0
template <>
template <>
void hkcdDynamicTree16::collectLeavesWithCollector<hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping>(Index node, hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping& collector) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    collector.append(*this, node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            collector.append(*this, node);
        }
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_collectLeavesWithCollector_hknpDynamicCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141528ec0
namespace ns_hkArrayUtil_destruct_hknpDynamicCompoundShape {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArray {
    __forceinline ~hkArray() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            hkContainerHeapAllocator_s_alloc.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Section {
    hkArray<uint16_t> indices;
    uint8_t unk10[0x30];
};

// Destroys count sections, last first.
void hkArrayUtil_destruct_hknpDynamicCompoundShape(Section* sections, int32_t count) {
    for (int32_t i = count - 1; i >= 0; --i) {
        sections[i].~Section();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpDynamicCompoundShape

// @f4 0x141528f40
namespace ns_hkArrayUtil_destruct_hknpDynamicCompoundShape_2 {
class hkArrayUtil_destruct_hknpDynamicCompoundShape_2_Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* block, uint32_t size);
};

extern hkArrayUtil_destruct_hknpDynamicCompoundShape_2_Allocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil_destruct_hknpDynamicCompoundShape_2_Element {
    void* data;
    uint32_t unknown8;
    uint32_t capacity;
    char unknown10[8];

    void Clear()
    {
        unknown8 = 0;
        if ((int)capacity >= 0) {
            hkArrayUtil_destruct_hknpDynamicCompoundShape_2_Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacity = 0x80000000;
    }
};

// Clears the first count elements, last to first, freeing each one's heap block.
void hkArrayUtil_destruct_hknpDynamicCompoundShape_2(hkArrayUtil_destruct_hknpDynamicCompoundShape_2_Element* elements, int count)
{
    for (int index = count - 1; index >= 0; index--) {
        elements[index].Clear();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpDynamicCompoundShape_2

// @f4 0x14153c030
namespace ns_hkArrayBase_reserve_hknpDynamicCompoundShape_2 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hknpDynamicCompoundShape_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hknpDynamicCompoundShape_2

// @f4 0x14153c080
namespace ns_hkArrayBase_reserve_hknpDynamicCompoundShape_3 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hknpDynamicCompoundShape_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hknpDynamicCompoundShape_3

// @f4 0x14153c0d0
namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_reserveExactly {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_hkcdDynamicTree_Codec32_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, arg4, 0x20);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_reserveExactly

// @f4 0x14153c120
namespace ns_hkArrayBase_unsigned_short_setSize_hkMemoryAllocator_int_u_short {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

void hkArrayBase_unsigned_short_setSize(WordArray* array, ArrayAllocator* allocator, int32_t size, const uint16_t& fill)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int32_t doubledCapacity = capacity * 2;
        int32_t newCapacity = size < doubledCapacity ? doubledCapacity : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->entries));
    }

    int32_t count = size - array->size;
    uint16_t* appended = array->entries + array->size;
    for (int32_t index = 0; index < count; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace ns_hkArrayBase_unsigned_short_setSize_hkMemoryAllocator_int_u_short

// @f4 0x14153c400
namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_hknpDynamicCompoundShape {
// A 32-byte slot; free slots link through their first word.
struct Slot
{
    uint16_t next;
    uint8_t  unk02[0x1E];
};

struct Pool
{
    uint16_t hkcdDynamicTree_DynamicStorage_allocateNode_hknpDynamicCompoundShape();
    void     hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape(uint32_t* added, uint32_t count); // grows the pool

    Slot* slots;    // 0x00
    uint64_t        unk08;
    uint16_t        freeHead; // 0x10
};

// Takes a slot off the free list, growing the pool when it is empty; returns its index.
uint16_t Pool::hkcdDynamicTree_DynamicStorage_allocateNode_hknpDynamicCompoundShape()
{
    if (freeHead == 0)
    {
        uint32_t added;
        hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape(&added, 1);
    }
    uint16_t index = freeHead;
    freeHead = slots[index].next;
    return index;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_allocateNode_hknpDynamicCompoundShape

// @f4 0x14153c4d0
namespace ns_hknpShapeUtil_calcScalingParameters_hknpDynamicCompoundShape {
// src: PC_PDB_2019 0x14153c4d0
// hknpShapeUtil::calcScalingParameters(const hknpConvexShape&, ...) (Havok hknpDynamicCompoundShape.cpp): forwards the
// shape's type and vertex array to the overload that takes them explicitly.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkcdVertex)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (hkRelArray<T>: elements stored at a 16-bit offset from the array header)
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

    uint16_t m_size;     // +00
    uint16_t m_offset;   // +02
};

// src: PC_PDB_2019 (hknpShapeType)
struct hknpShapeType
{
    enum Enum
    {
        CONVEX = 0
    };
};

// src: PC_PDB_2019 (hknpShape, reduced)
class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual hknpShapeType::Enum getType() const;   // slot 4
};

// src: PC_PDB_2019 (hknpConvexShape, reduced)
class hknpConvexShape : public hknpShape
{
public:
    char unused08[0x30 - 0x08];
    hkRelArray<hkcdVertex> m_vertices;   // +30
};

// src: PC_PDB_2019 (hknpShapeUtil)
class hknpShapeUtil
{
public:
    static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices,
                                      int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut,
                                      float* __restrict radiusInOut, hkVector4f* __restrict offsetOut);
    static void calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode,
                                      hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut);
};

void hknpShapeUtil::calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode,
                                          hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut)
{
    calcScalingParameters(convexShape.getType(), convexShape.m_vertices.begin(), convexShape.m_vertices.getSize(), mode,
                          scaleInOut, radiusInOut, offsetOut);
}
}   // namespace ns_hknpShapeUtil_calcScalingParameters_hknpDynamicCompoundShape

// @f4 0x14153c550
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_clear {
// Resets the object: empties its array of 32-byte elements, releasing the buffer when it owns one, and clears the
// trailing state fields.
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator14153c550 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 32-byte elements; the top bit of the capacity marks storage it does not own.
struct Object {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint16_t unk10;
    uint8_t unk12[6];
    void* unk18;
    uint16_t unk20;

    void FreeBuffer()
    {
        if (!(capacity & 0x80000000))
            reinterpret_cast<Allocator14153c550*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 32);
        data = 0;
        capacity = 0x80000000;
    }

    void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_clear();
};

void Object::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_clear()
{
    size = 0;
    FreeBuffer();
    unk10 = 0;
    unk20 = 0;
    unk18 = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_clear

// @f4 0x14153c5d0
namespace ns_hkArrayBase_clear_hknpDynamicCompoundShape {
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct Entry {
    ItemList items;
    uint8_t unk10[0x30];
};

struct EntryArray {
    Entry* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clear_hknpDynamicCompoundShape(EntryArray* array)
{
    Entry* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator()->unk20(entry.items.data, (capacity & 0x3fffffff) * 2);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpDynamicCompoundShape

// @f4 0x14153c670
namespace ns_hkArrayBase_clear_hknpDynamicCompoundShape_2 {
// The container heap allocator used by hkArray.
class hkContainerAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;

static inline hkContainerAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct ShortArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint64_t unk10;

    void Clear() {
        size = 0;
        if (capacityAndFlags >= 0)
            ContainerAllocator().bufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct ShortArrayList {
    ShortArray* data;
    int size;
    int capacityAndFlags;
};

void hkArrayBase_clear_hknpDynamicCompoundShape_2(ShortArrayList* self)
{
    ShortArray* items = self->data;
    for (int i = self->size - 1; i >= 0; --i) {
        items[i].Clear();
    }
    self->size = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpDynamicCompoundShape_2

// @f4 0x14153c700
namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpDynamicCompoundShape(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape

// @f4 0x14153c760
namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape_2 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hknpDynamicCompoundShape_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape_2

// @f4 0x14153c7c0
namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape_3 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry {
    ItemList items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray {
    Entry* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hknpDynamicCompoundShape_3(EntryArray* array)
{
    Entry* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.items.data, (capacity & 0x3fffffff) * 2);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape_3

// @f4 0x14153c880
namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape_4 {
// src: PC_PDB_2019 0x14153c880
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

class ArrShort
{
public:
	short* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrShort()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(short));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	ArrShort m_items;
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14153c880
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpDynamicCompoundShape_4

// @f4 0x14153c940
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_collectLeaves {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves: append the indices of all leaves under
// a node, found by a stackless left-to-right walk.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    return getChild(node, 0);
                }
                Index prev = node;
                Index parent = this->getNode(node).m_parent;
                while (parent != root && getChild(parent, 1) == prev)
                {
                    prev = parent;
                    parent = this->getNode(parent).m_parent;
                }
                Index next = parent ? getChild(parent, 1) : prev;
                if (parent == root && next == prev)
                {
                    return 0;
                }
                return next;
            }
            return 0;
        }

        void collectLeaves(Index node, hkArray<Index>& indices) const;
    };
};

// src: PC_PDB_2019 0x14153c940
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves(Index node, hkArray<Index>& indices) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    indices.pushBack(node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            indices.pushBack(node);
        }
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_collectLeaves
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14153cab0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_compactIndices {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned short m10;
    uint8_t pad12[0xe];
    unsigned short m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
    unsigned short m10;
    uint8_t pad12[0x6];
    void* m18;
    unsigned short m20;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkcdDynamicTree_Tree_copyTo_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16(Object*, void*);
extern "C" void hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap(void*, Object*);

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_compactIndices(Object* apArg1)
{
    StackObj20 copy;
    if (apArg1->m20 != 0)
    {
        copy.m8 = 0;
        copy.m0 = 0;
        copy.m10 = 0;
        copy.m20 = 0;
        copy.m18 = 0;
        copy.mc = 0x80000000;
        hkcdDynamicTree_Tree_copyTo_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16(apArg1, &copy);
        hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap(&copy, apArg1);
        unsigned short oldRoot = (&apArg1->m10)[0];
        unsigned short newRoot = copy.m10;
        unsigned int count = copy.mc;
        copy.m10 = oldRoot;
        apArg1->m10 = newRoot;
        copy.m8 = 0;
        apArg1->m20 = 1;
        if ((int)count >= 0)
        {
            ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(copy.m0, (count & 0x3fffffff) * 0x20);
        }
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_compactIndices

// @f4 0x14153cbe0
namespace ns_hkcdDynamicTree_DynamicStorage_exchange_hknpDynamicCompoundShape {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned short u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap();

void hkcdDynamicTree_DynamicStorage_exchange_hknpDynamicCompoundShape(Object* apThis, Arg1* apArg1)
{
	hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap();
	unsigned short v0 = apArg1->u10;
	unsigned short v1 = apThis->u10;
	apThis->u10 = (unsigned short)v0;
	apArg1->u10 = (unsigned short)v1;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_exchange_hknpDynamicCompoundShape

// @f4 0x14153cc20
namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 32-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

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
    char data[0x20];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14153cc20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14153cc20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14153cc20 : public hkArrayBase14153cc20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray14153cc20<Element>;
}   // namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_expandBy

// @f4 0x14153cc90
namespace ns_hkArray_expandBy_hknpDynamicCompoundShape {
struct Elem {
    unsigned char bytes[0x30];
};

struct Array {
    Elem* data;
    int32_t size;
    uint32_t capacity;
};

struct AllocCtx {
    void* vtable;
};

extern AllocCtx hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(int* out, AllocCtx* alloc, Array* arr, int newCapacity, int itemSize);

Elem* hkArray_expandBy_hknpDynamicCompoundShape(Array* self, int count)
{
    int32_t oldSize = self->size;
    int32_t cap = (int32_t)(self->capacity & 0x3fffffff);
    int32_t newSize = oldSize + count;
    if (cap < newSize) {
        int32_t doubleCap = cap + cap;
        int32_t newCap = newSize;
        if (newCap < doubleCap) {
            newCap = doubleCap;
        }
        int grown;
        hkArrayUtil_reserve(&grown, &hkContainerHeapAllocator_s_alloc, self, newCap, 0x30);
    }
    self->size += count;
    return self->data + oldSize;
}
}   // namespace ns_hkArray_expandBy_hknpDynamicCompoundShape

// @f4 0x14153cd70
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_expandOne {
struct Entry
{
    uint16_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArray_unsigned_short_hkContainerHeapAllocator_expandOne(Array* array)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_expandOne

// @f4 0x14153cdc0
namespace ns_hkArray_expandOne_hknpDynamicCompoundShape {
extern "C" {
    extern void hkArrayUtil_reserveMore(void* allocator, void* array, unsigned int itemSize);
    extern unsigned char hkContainerHeapAllocator_s_alloc;
}

// Fixed-size slot appended to the table.  src: reasoned name (opaque record).
struct SlotRecord {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
    uint64_t value5;
};

// src: reasoned name — growable slot table, append returning the new slot.
class SlotTable {
public:
    SlotRecord* append();

private:
    SlotRecord* slots;  // +0x00
    int count;          // +0x08
    uint32_t capacity;  // +0x0c
};

SlotRecord* SlotTable::append() {
    if (count == (capacity & 0x3fffffffu)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(SlotRecord));
    }
    SlotRecord* slot = slots + count;
    ++count;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hknpDynamicCompoundShape
