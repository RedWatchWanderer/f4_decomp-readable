// Functions of Havok/physics/physics/collide/narrowphase/hknpCollideTimers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "fields/hkMonitorStream.h"
#include "fields/hknpSdfDetectorTimers.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCvxCvxDetectorTimers.h"
#include "types/hknpSdfDetectorTimers.h"
#include "types/hknpCvxCompositeTimers.h"

// @f4 0x1419d1870  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:68
namespace ns_hknpCvxCvxDetectorTimers_exportTimers {

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned __int64 m_time0;
        unsigned __int64 m_time1;
    };
    struct AddValueCommand {
        const char* m_commandAndMonitor;
        float m_value;
    };
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    __forceinline void command(const char* name, char* cap)
    {
        if (m_end < cap) {
            Command* h = reinterpret_cast<Command*>(m_end);
            h->m_commandAndMonitor = name;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void addValue(const char* name, const unsigned& value, char* cap)
    {
        if (m_end < cap) {
            AddValueCommand* h = reinterpret_cast<AddValueCommand*>(m_end);
            h->m_commandAndMonitor = name;
            float v = (float)value;
            m_end = reinterpret_cast<char*>(h + 1);
            h->m_value = v;
        }
    }
    __forceinline void timerEnd(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            *h = t;
            h->m_commandAndMonitor = "Wt";
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void timerEndTimes(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            unsigned __int64* p = reinterpret_cast<unsigned __int64*>(m_end);
            p[1] = t.m_time0;
            p[2] = t.m_time1;
            h->m_commandAndMonitor = "Wt";
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCvxDetectorTimers {
    typedef hkMonitorStream::TimerCommand TimerCommand;
    TimerCommand m_CvxCvx;
    TimerCommand m_checkContactCache;
    unsigned m_maxRotationExceeded;
    unsigned m_maxPositionExceeded;
    TimerCommand m_reuseContactCache;
    unsigned m_reuseContactCache_m_compositeNumCachesReused;
    unsigned m_pad;
    TimerCommand m_cvxCvxTimers_m_CvxCvx;
    TimerCommand m_cvxCvxTimers_m_Gsk;
    unsigned m_cvxCvxTimers_m_rerunGskBecauseOfNormal;
    unsigned m_cvxCvxTimers_m_skippedSinceNoPredictedHit;
    TimerCommand m_buildJac;

    void exportTimers(hkMonitorStream& stream);
};

// src: PDB 1.10.155 (name), from the timer strings and the class layout
void hknpCvxCvxDetectorTimers::exportTimers(hkMonitorStream& stream)
{
    char* end = stream.m_end;
    char* cap = stream.m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* h = reinterpret_cast<hkMonitorStream::Command*>(end);
        h->m_commandAndMonitor = "YtCvxCvx";
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    stream.command("YtcheckContactCache", cap);
    if (m_maxRotationExceeded)
        stream.addValue("MimaxRotationExceeded", m_maxRotationExceeded, cap);
    if (m_maxPositionExceeded)
        stream.addValue("MimaxPositionExceeded", m_maxPositionExceeded, cap);
    stream.timerEnd(m_checkContactCache, cap);
    if ((unsigned)m_reuseContactCache.m_time1) {
        stream.command("YtreuseContactCache", cap);
        if (m_reuseContactCache_m_compositeNumCachesReused)
            stream.addValue("MicompositeNumCachesReused", m_reuseContactCache_m_compositeNumCachesReused, cap);
        stream.timerEnd(m_reuseContactCache, cap);
    }
    stream.command("YtCvxCvx", cap);
    stream.command("YtGsk", cap);
    if (m_cvxCvxTimers_m_rerunGskBecauseOfNormal)
        stream.addValue("MirerunGskBecauseOfNormal", m_cvxCvxTimers_m_rerunGskBecauseOfNormal, cap);
    if (m_cvxCvxTimers_m_skippedSinceNoPredictedHit)
        stream.addValue("MiskippedSinceNoPredictedHit", m_cvxCvxTimers_m_skippedSinceNoPredictedHit, cap);
    stream.timerEnd(m_cvxCvxTimers_m_Gsk, cap);
    stream.timerEnd(m_cvxCvxTimers_m_CvxCvx, cap);
    if ((unsigned)m_buildJac.m_time1) {
        stream.command("YtbuildJac", cap);
        stream.timerEndTimes(m_buildJac, cap);
    }
    stream.timerEndTimes(m_CvxCvx, cap);
}
}   // namespace ns_hknpCvxCvxDetectorTimers_exportTimers

// @f4 0x1419d1b40  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:78
// src: PC_PDB_2019 0x1419d1b40 (declaration types; members are read and written at byte offsets)


void hknpSdfDetectorTimers_exportTimers(uint8_t* self, uint8_t* stream)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t2;
    uint64_t t3;
    uint64_t t0 = *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage;
    uint64_t t1 = *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_capacityMinus16_m_storage;
    if (t0 < t1) {
        *(uint64_t*)((uint8_t*)(t0 + (uint64_t)8) - 0x8) = (uint64_t)"YtSdf";
        *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage = (t0 + (uint64_t)8);
        v0 = (t0 + (uint64_t)8);
    } else {
        v0 = t0;
    }
    if (((fields::hknpSdfDetectorTimers *)self)->m_buildJac_m_callCount != 0) {
        t2 = *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage;
        if (t2 < t1) {
            *(uint64_t*)((uint8_t*)(t2 + (uint64_t)8) - 0x8) = (uint64_t)"YtbuildJac";
            *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage = (t2 + (uint64_t)8);
            v1 = (t2 + (uint64_t)8);
        } else {
            v1 = t2;
        }
        t3 = *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage;
        if (t3 < t1) {
            *(uint64_t*)((uint8_t*)t3 + 0x8) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)((uint8_t*)t3 + 0x10) = *(uint64_t*)(self + 0x28);
            ((uint64_t*)((uint8_t*)t3))[0] = (uint64_t)"Wt";
            *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage = (t3 + (uint64_t)0x18);
            v2 = (t3 + (uint64_t)0x18);
        } else {
            v2 = v1;
        }
        v3 = v2;
    } else {
        v3 = v0;
    }
    uint64_t t4 = *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage;
    if (t4 < t1) {
        *(uint64_t*)((uint8_t*)t4 + 0x8) = *(uint64_t*)(self + 0x8);
        *(uint64_t*)((uint8_t*)t4 + 0x10) = *(uint64_t*)(self + 0x10);
        ((uint64_t*)((uint8_t*)t4))[0] = (uint64_t)"Wt";
        *(uint64_t *)&((fields::hkMonitorStream *)stream)->m_end_m_storage = (t4 + (uint64_t)0x18);
        v4 = (t4 + (uint64_t)0x18);
    } else {
        v4 = v3;
    }
}

// @f4 0x1419d1be0  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:87
namespace ns_hknpCvxCompositeKeysTimers_exportTimers {

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned __int64 m_time0;
        unsigned __int64 m_time1;
    };
    struct AddValueCommand {
        const char* m_commandAndMonitor;
        float m_value;
    };
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    __forceinline void command(const char* name, char* cap)
    {
        if (m_end < cap) {
            Command* h = reinterpret_cast<Command*>(m_end);
            h->m_commandAndMonitor = name;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void addValue(const char* name, const unsigned& value, char* cap)
    {
        if (m_end < cap) {
            AddValueCommand* h = reinterpret_cast<AddValueCommand*>(m_end);
            h->m_commandAndMonitor = name;
            float v = (float)value;
            m_end = reinterpret_cast<char*>(h + 1);
            h->m_value = v;
        }
    }
    __forceinline void timerEnd(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            *h = t;
            h->m_commandAndMonitor = "Wt";
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void timerEndTimes(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            unsigned __int64* p = reinterpret_cast<unsigned __int64*>(m_end);
            p[1] = t.m_time0;
            p[2] = t.m_time1;
            h->m_commandAndMonitor = "Wt";
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCompositeKeysTimers {
    typedef hkMonitorStream::TimerCommand TimerCommand;
    char m_pad0[0x20];
    TimerCommand m_getData;
    TimerCommand m_getLeafShapes;
    TimerCommand m_createNewCache;
    TimerCommand m_cvxCvxTimers_m_CvxCvx;
    TimerCommand m_cvxCvxTimers_m_Gsk;
    unsigned m_cvxCvxTimers_m_rerunGskBecauseOfNormal;
    unsigned m_cvxCvxTimers_m_skippedSinceNoPredictedHit;
    TimerCommand m_CvxVsPlane;
    TimerCommand m_pad2;
    TimerCommand m_weldingModifier;
    TimerCommand m_processModifiers;

    void exportTimers(hkMonitorStream& stream);
};

// src: PDB 1.10.155 (name), from the timer strings and the class layout
void hknpCvxCompositeKeysTimers::exportTimers(hkMonitorStream& stream)
{
    char* end = stream.m_end;
    char* cap = stream.m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* h = reinterpret_cast<hkMonitorStream::Command*>(end);
        h->m_commandAndMonitor = "YtgetData";
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
    stream.timerEndTimes(m_getData, cap);
    stream.command("YtgetLeafShapes", cap);
    stream.timerEndTimes(m_getLeafShapes, cap);
    stream.command("YtcreateNewCache", cap);
    stream.timerEndTimes(m_createNewCache, cap);
    stream.command("YtCvxCvx", cap);
    stream.command("YtGsk", cap);
    if (m_cvxCvxTimers_m_rerunGskBecauseOfNormal)
        stream.addValue("MirerunGskBecauseOfNormal", m_cvxCvxTimers_m_rerunGskBecauseOfNormal, cap);
    if (m_cvxCvxTimers_m_skippedSinceNoPredictedHit)
        stream.addValue("MiskippedSinceNoPredictedHit", m_cvxCvxTimers_m_skippedSinceNoPredictedHit, cap);
    stream.timerEnd(m_cvxCvxTimers_m_Gsk, cap);
    stream.timerEnd(m_cvxCvxTimers_m_CvxCvx, cap);
    if ((unsigned)m_CvxVsPlane.m_time1) {
        stream.command("YtCvxVsPlane", cap);
        stream.timerEndTimes(m_CvxVsPlane, cap);
    }
    if ((unsigned)m_weldingModifier.m_time1) {
        stream.command("YtweldingModifier", cap);
        stream.timerEndTimes(m_weldingModifier, cap);
    }
    if ((unsigned)m_processModifiers.m_time1) {
        stream.command("YtprocessModifiers", cap);
        stream.timerEndTimes(m_processModifiers, cap);
    }
}
}   // namespace ns_hknpCvxCompositeKeysTimers_exportTimers

// @f4 0x1419d1eb0  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:109
namespace ns_hknpCvxCompositeTimers_exportTimers {

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned __int64 m_time0;
        unsigned __int64 m_time1;
    };
    struct AddValueCommand {
        const char* m_commandAndMonitor;
        float m_value;
    };
    __forceinline void command(const char* name, char* cap)
    {
        if (m_end < cap) {
            Command* h = reinterpret_cast<Command*>(m_end);
            h->m_commandAndMonitor = name;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void addValue(const char* name, const unsigned& value, char* cap)
    {
        if (m_end < cap) {
            AddValueCommand* h = reinterpret_cast<AddValueCommand*>(m_end);
            h->m_commandAndMonitor = name;
            float v = (float)value;
            m_end = reinterpret_cast<char*>(h + 1);
            h->m_value = v;
        }
    }
    __forceinline void timerEnd(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            *h = t;
            h->m_commandAndMonitor = "Wt";
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void timerEndTimes(const TimerCommand& t, char* cap)
    {
        if (m_end < cap) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            unsigned __int64* p = reinterpret_cast<unsigned __int64*>(m_end);
            p[1] = t.m_time0;
            p[2] = t.m_time1;
            h->m_commandAndMonitor = "Wt";
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCompositeKeysTimers {
    void exportTimers(hkMonitorStream*);
};

struct hknpCvxCompositeTimers {
    typedef hkMonitorStream::TimerCommand Timer;
    Timer m_CvxVsComposite;
    Timer m_queryAabbTimers_m_queryAabb;
    Timer m_queryAabbTimers_m_sort;
    unsigned m_queryAabbTimers_m_numHits;
    Timer m_reuseContactCacheTimers_m_reuseContactCache;
    unsigned m_reuseContactCacheTimers_m_compositeNumCachesReused;
    Timer m_checkCacheTimers_m_checkContactCache;
    unsigned m_checkCacheTimers_m_maxRotationExceeded;
    unsigned m_checkCacheTimers_m_maxPositionExceeded;
    hknpCvxCompositeKeysTimers keys;
    void exportTimers(hkMonitorStream* stream);
};

// src: PC_PDB_2019 0x1419d1eb0
void hknpCvxCompositeTimers::exportTimers(hkMonitorStream* stream)
{
    if (!static_cast<unsigned>(m_CvxVsComposite.m_time1))
        return;
    char* end = stream->m_end;
    char* cap = stream->m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* command = reinterpret_cast<hkMonitorStream::Command*>(end);
        command->m_commandAndMonitor = "YtCvxVsComposite";
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }
    stream->command("YtQueryAabb", cap);
    if (m_queryAabbTimers_m_numHits)
        stream->addValue("MinumHits", m_queryAabbTimers_m_numHits, cap);
    if (static_cast<unsigned>(m_queryAabbTimers_m_sort.m_time1)) {
        stream->command("Ytsort", cap);
        stream->timerEnd(m_queryAabbTimers_m_sort, cap);
    }
    stream->timerEnd(m_queryAabbTimers_m_queryAabb, cap);
    if (static_cast<unsigned>(m_reuseContactCacheTimers_m_reuseContactCache.m_time1)) {
        stream->command("YtreuseContactCache", cap);
        if (m_reuseContactCacheTimers_m_compositeNumCachesReused)
            stream->addValue("MicompositeNumCachesReused", m_reuseContactCacheTimers_m_compositeNumCachesReused, cap);
        stream->timerEnd(m_reuseContactCacheTimers_m_reuseContactCache, cap);
    }
    stream->command("YtcheckContactCache", cap);
    if (m_checkCacheTimers_m_maxRotationExceeded)
        stream->addValue("MimaxRotationExceeded", m_checkCacheTimers_m_maxRotationExceeded, cap);
    if (m_checkCacheTimers_m_maxPositionExceeded)
        stream->addValue("MimaxPositionExceeded", m_checkCacheTimers_m_maxPositionExceeded, cap);
    stream->timerEnd(m_checkCacheTimers_m_checkContactCache, cap);
    keys.exportTimers(stream);
    stream->timerEndTimes(m_CvxVsComposite, stream->m_capacityMinus16);
}
}   // namespace ns_hknpCvxCompositeTimers_exportTimers

// @f4 0x1419d2140  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:122
namespace ns_hknpCompositeCompositeTimers_exportTimers {
struct hknpCompositeCompositeTimers;
struct hkMonitorStream;
struct Object3;

struct Object3
{
    const char* m0;
    uint64_t m8;
    uint64_t m10;
};

struct hknpCompositeCompositeTimers
{
    uint8_t pad0[0x8];
    void* m8;
    int m_CompositeVsComposite_m_callCount;
    uint8_t pad14[0xc];
    void* m20;
    void* m28;
    Object3 m_queryAabbTimers_m_queryAabb;
    Object3 m_queryAabbTimers_m_sort;
    int m_queryAabbTimers_m_numHits;
    uint8_t pad64[0x4];
    Object3 m_checkCacheTimers_m_checkContactCache;
    int m_checkCacheTimers_m_maxRotationExceeded;
    int m_checkCacheTimers_m_maxPositionExceeded;
    unsigned char m88;
    uint8_t pad89[0xff];
    Object3 m_reuseContactCacheTimers_m_reuseContactCache;
    int m_reuseContactCacheTimers_m_compositeNumCachesReused;
    void exportTimers(hkMonitorStream* apArg2);
};

struct hkMonitorStream
{
    uint8_t pad0[0x8];
    Object3* m_end_m_storage;
    uint8_t pad10[0x8];
    Object3* m_capacityMinus16_m_storage;
};

void hknpCvxCompositeKeysTimers_exportTimers(void*, void*);

void hknpCompositeCompositeTimers::exportTimers(hkMonitorStream* stream)
{
    if (m_CompositeVsComposite_m_callCount != 0)
    {
        Object3* value = stream->m_end_m_storage;
        Object3* capacityMinus16 = stream->m_capacityMinus16_m_storage;
        if (value < capacityMinus16)
        {
            stream->m_end_m_storage->m0 = "YtCompositeVsComposite";
            stream->m_end_m_storage = (Object3*)((uint8_t*)value + 8);
        }
        if (stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value4 = stream->m_end_m_storage;
            stream->m_end_m_storage->m0 = "YtCheckAndQueryAabb";
            stream->m_end_m_storage = (Object3*)((uint8_t*)value4 + 8);
        }
        if (stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value5 = stream->m_end_m_storage;
            stream->m_end_m_storage->m0 = "YtQueryAabb";
            stream->m_end_m_storage = (Object3*)((uint8_t*)value5 + 8);
        }
        if (m_queryAabbTimers_m_numHits != 0 && stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value6 = stream->m_end_m_storage;
            stream->m_end_m_storage->m0 = "MinumHits";
            float value7 = (float)((__int64)((unsigned int)m_queryAabbTimers_m_numHits));
            stream->m_end_m_storage = (Object3*)&value6->m10;
            *(float*)&value6->m8 = value7;
        }
        if (*(int*)&m_queryAabbTimers_m_sort.m10 != 0)
        {
            if (stream->m_end_m_storage < capacityMinus16)
            {
                Object3* value8 = stream->m_end_m_storage;
                stream->m_end_m_storage->m0 = "Ytsort";
                stream->m_end_m_storage = (Object3*)((uint8_t*)value8 + 8);
            }
            if (stream->m_end_m_storage < capacityMinus16)
            {
                Object3* value9 = stream->m_end_m_storage;
                *value9 = m_queryAabbTimers_m_sort;
                value9->m0 = "Wt";
                stream->m_end_m_storage = value9 + 1;
            }
        }
        if (stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value10 = stream->m_end_m_storage;
            *value10 = m_queryAabbTimers_m_queryAabb;
            value10->m0 = "Wt";
            stream->m_end_m_storage = value10 + 1;
        }
        if (stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value11 = stream->m_end_m_storage;
            (*(void**)&value11->m8) = m20;
            value11->m10 = (uint64_t)m28;
            (&value11->m0)[0] = "Wt";
            stream->m_end_m_storage = (Object3*)((uint8_t*)value11 + 0x18);
        }
        if (*(int*)&m_reuseContactCacheTimers_m_reuseContactCache.m10 != 0)
        {
            if (stream->m_end_m_storage < capacityMinus16)
            {
                Object3* value12 = stream->m_end_m_storage;
                stream->m_end_m_storage->m0 = "YtreuseContactCache";
                stream->m_end_m_storage = (Object3*)((uint8_t*)value12 + 8);
            }
            if (m_reuseContactCacheTimers_m_compositeNumCachesReused != 0 && stream->m_end_m_storage < capacityMinus16)
            {
                Object3* value13 = stream->m_end_m_storage;
                stream->m_end_m_storage->m0 = "MicompositeNumCachesReused";
                float value14 = (float)((__int64)((unsigned int)m_reuseContactCacheTimers_m_compositeNumCachesReused));
                stream->m_end_m_storage = (Object3*)&value13->m10;
                *(float*)&value13->m8 = value14;
            }
            if (stream->m_end_m_storage < capacityMinus16)
            {
                Object3* value15 = stream->m_end_m_storage;
                *value15 = m_reuseContactCacheTimers_m_reuseContactCache;
                value15->m0 = "Wt";
                stream->m_end_m_storage = value15 + 1;
            }
        }
        if (stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value16 = stream->m_end_m_storage;
            stream->m_end_m_storage->m0 = "YtcheckContactCache";
            stream->m_end_m_storage = (Object3*)((uint8_t*)value16 + 8);
        }
        if (m_checkCacheTimers_m_maxRotationExceeded != 0 && stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value17 = stream->m_end_m_storage;
            stream->m_end_m_storage->m0 = "MimaxRotationExceeded";
            float value18 = (float)((__int64)((unsigned int)m_checkCacheTimers_m_maxRotationExceeded));
            stream->m_end_m_storage = (Object3*)&value17->m10;
            *(float*)&value17->m8 = value18;
        }
        if (m_checkCacheTimers_m_maxPositionExceeded != 0 && stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value19 = stream->m_end_m_storage;
            stream->m_end_m_storage->m0 = "MimaxPositionExceeded";
            float value20 = (float)((__int64)((unsigned int)m_checkCacheTimers_m_maxPositionExceeded));
            stream->m_end_m_storage = (Object3*)&value19->m10;
            *(float*)&value19->m8 = value20;
        }
        if (stream->m_end_m_storage < capacityMinus16)
        {
            Object3* value21 = stream->m_end_m_storage;
            *value21 = m_checkCacheTimers_m_checkContactCache;
            value21->m0 = "Wt";
            stream->m_end_m_storage = value21 + 1;
        }
        hknpCvxCompositeKeysTimers_exportTimers(&m88, stream);
        if (stream->m_end_m_storage < stream->m_capacityMinus16_m_storage)
        {
            Object3* value23 = stream->m_end_m_storage;
            (*(void**)&value23->m8) = m8;
            value23->m10 = (uint64_t)(*(void**)&m_CompositeVsComposite_m_callCount);
            (&value23->m0)[0] = "Wt";
            stream->m_end_m_storage = (Object3*)((uint8_t*)value23 + 0x18);
        }
    }
}
}   // namespace ns_hknpCompositeCompositeTimers_exportTimers

// @f4 0x1419d2420  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:26
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants


struct hknpCompositeCompositeTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[106];
};

class __declspec(align(16)) hknpCollideTimers {
public:
    void clear(bool enabled);

private:
    hknpCvxCvxDetectorTimers m_cvxCvxTimers;
    hknpSdfDetectorTimers m_sdfTimers;
    hknpCvxCompositeTimers m_cvxCompositeTimers;
    hknpCompositeCompositeTimers m_compositeCompositeTimers;
    bool m_enabled;
};

// src: PC_PDB_2019 0x1419d2420
void hknpCollideTimers::clear(bool enabled)
{
    if (enabled)
        hkString::memClear16(this, sizeof(*this) / 16);
    else
        hkString::memSet4(this, 1, sizeof(*this) / sizeof(hkUint32));
    m_enabled = enabled;
}
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419d24c0  Havok/physics/physics/collide/narrowphase/hknpCollideTimers.cpp:137
namespace ns_hknpCollideTimers_exportTimers {
class hkMonitorStream;
struct hknpCollideTimers;

struct hknpCollideTimers
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x2f];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x18f];
    unsigned char m268; // +0x268
    uint8_t pad269[0x1a7];
    unsigned char m_enabled; // +0x410
    void exportTimers(hkMonitorStream* apArg2);
};

void hknpCvxCvxDetectorTimers_exportTimers(hknpCollideTimers*, void*);
void hknpSdfDetectorTimers_exportTimers(void*, void*);
void hknpCvxCompositeTimers_exportTimers(void*, void*);
void hknpCompositeCompositeTimers_exportTimers(void*, void*);

void hknpCollideTimers::exportTimers(hkMonitorStream* stream)
{
    if (m_enabled != 0)
    {
        hknpCvxCvxDetectorTimers_exportTimers(this, stream);
        hknpSdfDetectorTimers_exportTimers(&ma8, stream);
        hknpCvxCompositeTimers_exportTimers(&md8, stream);
        hknpCompositeCompositeTimers_exportTimers(&m268, stream);
    }
}
}   // namespace ns_hknpCollideTimers_exportTimers
