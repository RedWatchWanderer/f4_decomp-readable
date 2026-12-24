// Functions of Havok/behavior/internal/hkbScriptGeneratorInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd3b10
namespace ns_hkbScriptGenerator_activate {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char string_1970[];
extern const char string_92[];

class hkbContext {};

extern "C" int callLua_hkbScriptGeneratorInternal(uint64_t generatorState, void* data, unsigned int state,
                             const hkbContext& context, uint64_t a, uint64_t b, float c);

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    struct TimerCommandWithData
    {
        void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
        void* m_data;
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    void endTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkbScriptGenerator
{
public:
    virtual void activate(const hkbContext& context);

    void beginMonitor(const char* name)
    {
        hkMonitorStream::TimerCommandWithData* h = reinterpret_cast<hkMonitorStream::TimerCommandWithData*>(
            hkMonitorStream::getInstance().m_end);
        h->m_commandAndMonitor = name;
        uint64_t state = *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x38);
        h->m_data = reinterpret_cast<void*>(state & ~1ui64);
        uint32_t stamp = static_cast<uint32_t>(__rdtsc());
        unsigned long index = hkMonitorStream_m_instance;
        h += 1;
        (h - 1)->m_time0 = stamp;
        void* tls = TlsGetValue(index);
        *reinterpret_cast<char**>(reinterpret_cast<char*>(tls) + 8) = reinterpret_cast<char*>(h);
    }
};

// src: PC_PDB_2019 0x141fd3b10
void hkbScriptGenerator::activate(const hkbContext& context)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TthkbScriptGenerator::activate";
        h->setTime();
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    if (hkMonitorStream::getInstance().memoryAvailable())
    {
        beginMonitor(string_1970);
    }

    char* self = reinterpret_cast<char*>(this);
    uint64_t state = *reinterpret_cast<uint64_t*>(self + 0x38);
    unsigned int value = *reinterpret_cast<unsigned int*>(self + 0xb8);
    *reinterpret_cast<unsigned int*>(self + 0xb8) = callLua_hkbScriptGeneratorInternal(
        state & ~1ui64, self + 0x90, value, context, 0ui64, 0ui64, 0.0f);

    hkMonitorStream::getInstance().endTimer(string_92);
    hkMonitorStream::getInstance().endTimer(string_92);
}
}   // namespace ns_hkbScriptGenerator_activate

// @f4 0x141fd3c70
namespace ns_hkbScriptGenerator_deactivate {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char string_92[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    struct TimerBeginObjectNameCommand : TimerCommand { const char *m_objectName; };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *hkMonitorStream_m_instance.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};


extern const char string_1970[];
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int unloadScript(const LuaOptions *);
};
int callLua_hkbScriptGeneratorInternal(const char *, const hkStringPtr &, int, const hkbContext &, hkbGeneratorOutput *, const hkbEvent *, float);
class hkbScriptGenerator {
    char m_nodeState[0x30];
    hkStringPtr m_name;
    char m_generatorState[0x48];
    void *m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
public:
    virtual void deactivate(const hkbContext &);
};

// src: PC_PDB_2019 0x141fd3c70
void hkbScriptGenerator::deactivate(const hkbContext &context) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::deactivate");
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    if (monitor.m_end < monitor.m_capacityMinus16) {
        hkMonitorStream::TimerBeginObjectNameCommand *cmd = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(hkMonitorStream::getInstance().m_end.val());
        cmd->m_command = string_1970;
        cmd->m_objectName = m_name.cString();
        unsigned time = static_cast<unsigned>(__rdtsc());
        const unsigned long slot = hkMonitorStream_m_instance.m_slotID;
        cmd->m_time0 = time;
        static_cast<hkMonitorStream *>(TlsGetValue(slot))->m_end = reinterpret_cast<char *>(cmd + 1);
    }
    m_refOnDeactivate = callLua_hkbScriptGeneratorInternal(m_name.cString(), m_onDeactivateScript, m_refOnDeactivate, context, 0, 0, 0.0f);
    hkbLuaBase::LuaOptions options(&context);
    options.m_internalData = 0x7344ee80;
    options.m_script = m_onActivateScript.cString();
    options.m_refId = m_refOnActivate;
    m_refOnActivate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onPreUpdateScript.cString();
    options.m_refId = m_refOnPreUpdate;
    m_refOnPreUpdate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onGenerateScript.cString();
    options.m_refId = m_refOnGenerate;
    m_refOnGenerate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onHandleEventScript.cString();
    options.m_refId = m_refOnHandleEvent;
    m_refOnHandleEvent = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onDeactivateScript.cString();
    options.m_refId = m_refOnDeactivate;
    m_refOnDeactivate = hkbLuaBase::unloadScript(&options);
    hkMonitorStream::getInstance().timer(string_92);
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hkbScriptGenerator_deactivate

// @f4 0x141fd3ec0
namespace ns_hkbScriptGenerator_handleEvent {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char string_92[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    struct TimerBeginObjectNameCommand : TimerCommand { const char *m_objectName; };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *hkMonitorStream_m_instance.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};


extern const char string_1970[];
class hkbContext;
class hkbEvent {
public:
  int m_id;
  void *m_payload;
  void *m_sender;
};
class hkbGeneratorOutput;
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int unloadScript(const LuaOptions *);
};
int callLua_hkbScriptGeneratorInternal(const char *, const hkStringPtr &, int, const hkbContext &, hkbGeneratorOutput *, const hkbEvent *, float);
class hkbScriptGenerator {
    char m_nodeState[0x30];
    hkStringPtr m_name;
    char m_generatorState[0x48];
    void *m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
public:
    virtual void handleEvent(const hkbContext &, hkbEvent);
};

// src: PC_PDB_2019 0x141fd3ec0
void hkbScriptGenerator::handleEvent(const hkbContext &context, hkbEvent e) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::preUpdate");
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    if (monitor.m_end < monitor.m_capacityMinus16) {
        hkMonitorStream::TimerBeginObjectNameCommand *cmd = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(hkMonitorStream::getInstance().m_end.val());
        cmd->m_command = string_1970;
        cmd->m_objectName = m_name.cString();
        unsigned time = static_cast<unsigned>(__rdtsc());
        const unsigned long slot = hkMonitorStream_m_instance.m_slotID;
        cmd->m_time0 = time;
        static_cast<hkMonitorStream *>(TlsGetValue(slot))->m_end = reinterpret_cast<char *>(cmd + 1);
    }
    m_refOnHandleEvent = callLua_hkbScriptGeneratorInternal(m_name.cString(), m_onHandleEventScript, m_refOnHandleEvent, context, 0, &e, 0.0f);
    hkMonitorStream::getInstance().timer(string_92);
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hkbScriptGenerator_handleEvent
