// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1415227b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicCompoundShape_castRayImpl {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t pad_0c;
};

struct TimerBuffer {
    uint64_t pad_00;
    TimerEntry* cursor;
    uint64_t pad_10;
    TimerEntry* end;
};

struct hknpCollisionQueryContext {
    uint8_t pad_00[8];
    void* m_shapeTagCodec;
};

struct hknpRayCastQuery {
    uint8_t pad_00[0x20];
    hkcdRay m_ray;
};

struct hknpQueryFilterData {
    uint8_t pad_00[8];
};

struct hknpShapeQueryInfo {
    uint8_t pad_00[0x28];
    void* m_shapeKeyMask;
};

extern char string_92;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern uint32_t hkMonitorStream_m_instance;

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector()
        : m_hints(0)
        , m_earlyOutThreshold(g_vectorfConstants_34_m128_f32_0)
    {
    }
    int32_t m_hints;
    __m128 m_earlyOutThreshold;
};

struct hknpDynamicCompoundShapeTree {
    uint8_t pad_00[0x10];
};

struct hknpDynamicCompoundShapeData {
    uint8_t pad_00[0x10];
    hknpDynamicCompoundShapeTree m_aabbTree;
};

class hknpDynamicCompoundShape {
public:
    uint8_t pad_00[0xb8];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;

    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
};

struct hknpCollisionResult;
struct hknpDynamicCompoundShapeInternals {};

template <typename T>
struct hknpCompoundShapeInternals {
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector {
    public:
        __m128 m_scale;
        __m128 m_offset;
        const float* m_transform;
        void* m_child;

        virtual void addHit(const hknpCollisionResult&);
    };

    template <int N>
    struct RayCast {
        const hknpDynamicCompoundShape* m_shape;
        void* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        void* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;
    };
};

struct hkcdTreeQueriesStacks {
    struct Dynamic {};
};

template <typename Stack, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Tree, typename Collector>
    static unsigned int visible(const Tree& tree, const hkcdRay& ray, Collector& collector);

    template <typename Tree, typename Collector>
    static void rayCastExternal(const Tree& tree, const hkcdRay& ray, Collector& collector);
};

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

struct hkTimerScope {
    TimerBuffer* m_timers;
    hkTimerScope(const char* label)
        : m_timers((TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance))
    {
        RecordTimer(m_timers, label);
    }
    ~hkTimerScope()
    {
        RecordTimer(m_timers, &string_92);
    }
};

// src: PC_PDB_2019 0x1415227b0
void hknpDynamicCompoundShape::castRayImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    hkTimerScope timer("TtCompoundCastRay");

    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> rc;
    rc.m_shapeKeyMask = targetShapeInfo.m_shapeKeyMask;
    rc.m_targetShapeInfo = &targetShapeInfo;
    rc.m_collector = collector;
    rc.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    rc.m_shape = this;
    rc.m_query = &query;
    rc.m_queryContext = queryContext;
    rc.m_targetShapeFilterData = &targetShapeFilterData;
    if (collector->m_hints & 1)
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::visible(
            m_boundingVolumeData->m_aabbTree, query.m_ray, rc);
    else
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCastExternal(
            m_boundingVolumeData->m_aabbTree, query.m_ray, rc);
}
}   // namespace ns_hknpDynamicCompoundShape_castRayImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
