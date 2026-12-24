// Functions of Havok/behavior/internal/hkbScriptGeneratorInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4030
namespace ns_hkbScriptGenerator_generate {
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginObjectNameCommand : public TimerCommand
    {
        const char* m_objectName;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->setTime();
            m_end = (char*)(h + 1);
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

class hkbContext;
class hkbEvent;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    struct Tracks;

    Tracks* m_tracks;       // 00
    bool m_deleteTracks;    // 08
};

// src: PC_PDB_2019 (hkbGeneratorOutputUtils)
class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& from, hkbGeneratorOutput& to);
};

// src: Havok (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;         // 10
    void* m_cachedBindables;            // 18
    int m_cachedBindablesSize;          // 20
    int m_cachedBindablesCapacity;      // 24
    bool m_areBindablesCached;          // 28
    bool m_hasEnableChanged;            // 29
};

// src: Havok (hkbNode, reduced)
class hkbNode : public hkbBindable
{
public:
    // hkStringPtr::cString(): the name pointer without the ownership flag in bit 0
    const char* getName() const { return reinterpret_cast<const char*>(m_name & ~hkUlong(1)); }

    hkUlong m_userData;         // 30
    hkUlong m_name;             // 38 hkStringPtr (string pointer, ownership flag in bit 0)
    char m_nodeData[0x48];      // 40
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
};

// file-local Lua call helper of hkbScriptGeneratorInternal.cpp
int callLua_hkbScriptGeneratorInternal(const char* nodeName, const hkUlong& script, int scriptRef, const hkbContext& context,
                  const hkbGeneratorOutput* output, const hkbEvent* evt, float timeStep);

// src: PC_PDB_2019 (hkbScriptGenerator)
class hkbScriptGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output,
                          float timeOffset) const;

    void* m_child;                          // 88
    hkUlong m_onActivateScript;               // 90
    hkUlong m_onPreUpdateScript;              // 98
    hkUlong m_onGenerateScript;               // a0
    hkUlong m_onHandleEventScript;            // a8
    hkUlong m_onDeactivateScript;             // b0
    int m_refOnActivate;                    // b8
    int m_refOnPreUpdate;                   // bc
    mutable int m_refOnGenerate;            // c0
    int m_refOnHandleEvent;                 // c4
    int m_refOnDeactivate;                  // c8
    float m_timeStep;                       // cc
};

// src: PC_PDB_2019 0x141fd4030
void hkbScriptGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                                  hkbGeneratorOutput& output, float timeOffset) const
{
    hkMonitorStream::getInstance().timerCommand("TthkbScriptGenerator::generate");
    if (hkMonitorStream::getInstance().memoryAvailable())
    {
        hkMonitorStream::TimerBeginObjectNameCommand* __restrict h =
            reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand*>(hkMonitorStream::getInstance().getEnd());
        h->m_commandAndMonitor = "Ot";
        h->m_objectName = getName();
        h->setTime();
        hkMonitorStream::getInstance().setEnd(reinterpret_cast<char*>(h + 1));
    }

    if (&output != activeChildrenOutput[0])
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

    m_refOnGenerate = callLua_hkbScriptGeneratorInternal(getName(), m_onGenerateScript, m_refOnGenerate, context, &output, 0, m_timeStep);

    hkMonitorStream::getInstance().timerCommand("Et");
    hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace ns_hkbScriptGenerator_generate

// @f4 0x141fd41d0
namespace ns_hkbScriptGenerator_preUpdate {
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
    virtual void preUpdate(const hkbContext &, float);
};

// src: PC_PDB_2019 0x141fd41d0
void hkbScriptGenerator::preUpdate(const hkbContext &context, float timestep) {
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
    m_timeStep = timestep;
    m_refOnPreUpdate = callLua_hkbScriptGeneratorInternal(m_name.cString(), m_onPreUpdateScript, m_refOnPreUpdate, context, 0, 0, timestep);
    hkMonitorStream::getInstance().timer(string_92);
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hkbScriptGenerator_preUpdate

// @f4 0x141fd4340
namespace ns_callLua {
// src: PC_PDB_2019 0x141fd4340
extern "C" void hkbLuaBase_LuaOptions_ctor_hkbContext(void* self, void* context);
extern "C" int hkbLuaBase_callLua(void* options, bool a, bool b);
struct Options {
    uint64_t flags;   // +0
    uint8_t pad[0x10];
    uint64_t p5;      // +0x18
    uint64_t p6;      // +0x20
    uint8_t pad2[8];
    float f7;         // +0x30
    uint32_t n3;      // +0x34
    uint32_t pConst;  // +0x38
    void* self;       // +0x40
};
uint32_t callLua_hkbScriptGeneratorInternal(void* self, uint64_t* p2, uint32_t n3, void* context, uint64_t p5, uint64_t p6, float f7)
{
    Options opts;
    hkbLuaBase_LuaOptions_ctor_hkbContext(&opts, context);
    opts.flags = *p2 & ~1ULL;
    opts.p5 = p5;
    opts.p6 = p6;
    opts.f7 = f7;
    opts.n3 = n3;
    opts.pConst = 0x7344ee80u;
    opts.self = self;
    return hkbLuaBase_callLua(&opts, true, false);
}
}   // namespace ns_callLua
