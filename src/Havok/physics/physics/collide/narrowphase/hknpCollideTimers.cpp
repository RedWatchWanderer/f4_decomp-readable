// Functions of Havok/physics/physics/collide/narrowphase/hknpCollideTimers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1419d1870
namespace ns_hknpCvxCvxDetectorTimers_exportTimers {
extern const char string_1640[];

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
            h->m_commandAndMonitor = string_1640;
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
            h->m_commandAndMonitor = string_1640;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCvxDetectorTimers {
    typedef hkMonitorStream::TimerCommand TimerCommand;
    TimerCommand m_cvx;
    TimerCommand m_checkContactCache;
    unsigned m_maxRotationExceeded;
    unsigned m_maxPositionExceeded;
    TimerCommand m_reuseContactCache;
    unsigned m_numCachesReused;
    unsigned m_pad;
    TimerCommand m_cvxReuse;
    TimerCommand m_gsk;
    unsigned m_rerunGsk;
    unsigned m_skipped;
    TimerCommand m_buildJac;

    void exportTimers(hkMonitorStream& stream);
};

// src: reasoned name, from the timer strings and the class layout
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
        if (m_numCachesReused)
            stream.addValue("MicompositeNumCachesReused", m_numCachesReused, cap);
        stream.timerEnd(m_reuseContactCache, cap);
    }
    stream.command("YtCvxCvx", cap);
    stream.command("YtGsk", cap);
    if (m_rerunGsk)
        stream.addValue("MirerunGskBecauseOfNormal", m_rerunGsk, cap);
    if (m_skipped)
        stream.addValue("MiskippedSinceNoPredictedHit", m_skipped, cap);
    stream.timerEnd(m_gsk, cap);
    stream.timerEnd(m_cvxReuse, cap);
    if ((unsigned)m_buildJac.m_time1) {
        stream.command("YtbuildJac", cap);
        stream.timerEndTimes(m_buildJac, cap);
    }
    stream.timerEndTimes(m_cvx, cap);
}
}   // namespace ns_hknpCvxCvxDetectorTimers_exportTimers

// @f4 0x1419d1b40
namespace ns_hknpSdfDetectorTimers_exportTimers {
// src: PC_PDB_2019 0x1419d1b40 (declaration types; members are read and written at byte offsets)

extern uint8_t string_1640[];
extern uint8_t string_1641[];
extern uint8_t string_1642[];

void hknpSdfDetectorTimers_exportTimers(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(a1 + 0x8);
    t1 = *(uint64_t*)(a1 + 0x18);
    if ((t0 < t1)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)8) - 0x8) = (uint64_t)string_1642;
        *(uint64_t*)(a1 + 0x8) = (t0 + (uint64_t)8);
        v0 = (t0 + (uint64_t)8);
    } else {
        v0 = t0;
    }
    if ((*(uint32_t*)(self + 0x28) != 0)) {
        t2 = *(uint64_t*)(a1 + 0x8);
        if ((t2 < t1)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t2 + (uint64_t)8) - 0x8) = (uint64_t)string_1641;
            *(uint64_t*)(a1 + 0x8) = (t2 + (uint64_t)8);
            v1 = (t2 + (uint64_t)8);
        } else {
            v1 = t2;
        }
        t3 = *(uint64_t*)(a1 + 0x8);
        if ((t3 < t1)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10) = *(uint64_t*)(self + 0x28);
            ((uint64_t*)((uint8_t*)(uint8_t*)t3))[0] = (uint64_t)string_1640;
            *(uint64_t*)(a1 + 0x8) = (t3 + (uint64_t)0x18);
            v2 = (t3 + (uint64_t)0x18);
        } else {
            v2 = v1;
        }
        v3 = v2;
    } else {
        v3 = v0;
    }
    t4 = *(uint64_t*)(a1 + 0x8);
    if ((t4 < t1)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = *(uint64_t*)(self + 0x8);
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x10) = *(uint64_t*)(self + 0x10);
        ((uint64_t*)((uint8_t*)(uint8_t*)t4))[0] = (uint64_t)string_1640;
        *(uint64_t*)(a1 + 0x8) = (t4 + (uint64_t)0x18);
        v4 = (t4 + (uint64_t)0x18);
    } else {
        v4 = v3;
    }
}
}   // namespace ns_hknpSdfDetectorTimers_exportTimers

// @f4 0x1419d1be0
namespace ns_hknpCvxCompositeKeysTimers_exportTimers {
extern const char string_1640[];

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
            h->m_commandAndMonitor = string_1640;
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
            h->m_commandAndMonitor = string_1640;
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
    TimerCommand m_cvx;
    TimerCommand m_gsk;
    unsigned m_rerunGsk;
    unsigned m_skipped;
    TimerCommand m_vsPlane;
    TimerCommand m_pad2;
    TimerCommand m_weld;
    TimerCommand m_modifiers;

    void exportTimers(hkMonitorStream& stream);
};

// src: reasoned name, from the timer strings and the class layout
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
    if (m_rerunGsk)
        stream.addValue("MirerunGskBecauseOfNormal", m_rerunGsk, cap);
    if (m_skipped)
        stream.addValue("MiskippedSinceNoPredictedHit", m_skipped, cap);
    stream.timerEnd(m_gsk, cap);
    stream.timerEnd(m_cvx, cap);
    if ((unsigned)m_vsPlane.m_time1) {
        stream.command("YtCvxVsPlane", cap);
        stream.timerEndTimes(m_vsPlane, cap);
    }
    if ((unsigned)m_weld.m_time1) {
        stream.command("YtweldingModifier", cap);
        stream.timerEndTimes(m_weld, cap);
    }
    if ((unsigned)m_modifiers.m_time1) {
        stream.command("YtprocessModifiers", cap);
        stream.timerEndTimes(m_modifiers, cap);
    }
}
}   // namespace ns_hknpCvxCompositeKeysTimers_exportTimers

// @f4 0x1419d1eb0
namespace ns_hknpCvxCompositeTimers_exportTimers {
extern const char string_1640[];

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
            h->m_commandAndMonitor = string_1640;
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
            h->m_commandAndMonitor = string_1640;
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hknpCvxCompositeKeysTimers {
    void exportTimers(hkMonitorStream*);
};

struct hknpCvxCompositeTimers {
    typedef hkMonitorStream::TimerCommand Timer;
    Timer composite;
    Timer queryAabb;
    Timer sort;
    unsigned numHits;
    Timer reuse;
    unsigned numReused;
    Timer checkCache;
    unsigned maxRotationExceeded;
    unsigned maxPositionExceeded;
    hknpCvxCompositeKeysTimers keys;
    void exportTimers(hkMonitorStream* stream);
};

// src: PC_PDB_2019 0x1419d1eb0
void hknpCvxCompositeTimers::exportTimers(hkMonitorStream* stream)
{
    if (!static_cast<unsigned>(composite.m_time1))
        return;
    char* end = stream->m_end;
    char* cap = stream->m_capacityMinus16;
    if (end < cap) {
        hkMonitorStream::Command* command = reinterpret_cast<hkMonitorStream::Command*>(end);
        command->m_commandAndMonitor = "YtCvxVsComposite";
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }
    stream->command("YtQueryAabb", cap);
    if (numHits)
        stream->addValue("MinumHits", numHits, cap);
    if (static_cast<unsigned>(sort.m_time1)) {
        stream->command("Ytsort", cap);
        stream->timerEnd(sort, cap);
    }
    stream->timerEnd(queryAabb, cap);
    if (static_cast<unsigned>(reuse.m_time1)) {
        stream->command("YtreuseContactCache", cap);
        if (numReused)
            stream->addValue("MicompositeNumCachesReused", numReused, cap);
        stream->timerEnd(reuse, cap);
    }
    stream->command("YtcheckContactCache", cap);
    if (maxRotationExceeded)
        stream->addValue("MimaxRotationExceeded", maxRotationExceeded, cap);
    if (maxPositionExceeded)
        stream->addValue("MimaxPositionExceeded", maxPositionExceeded, cap);
    stream->timerEnd(checkCache, cap);
    keys.exportTimers(stream);
    stream->timerEndTimes(composite, stream->m_capacityMinus16);
}
}   // namespace ns_hknpCvxCompositeTimers_exportTimers
