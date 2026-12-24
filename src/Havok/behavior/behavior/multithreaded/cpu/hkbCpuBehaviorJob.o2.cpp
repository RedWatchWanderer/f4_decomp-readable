// Functions of Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fae400
namespace ns_hkbCpuBehaviorJob_processGenerateBehaviorGraphJob {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" void hkbBehaviorGraph_generate_hkbContext_hkbGeneratorOutput_bool_float_bool(void* a, void* b, void* c, uint8_t d, float e, uint8_t f);
extern "C" int hkJobQueue_finishJobAndGetNextJob(void* a, void* b, void* c, uint32_t d);

extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char string_1374[];

struct TlsSlot {
    uint8_t unk00[8];
    uint8_t* cursor;
    uint8_t unk10[8];
    uint8_t* limit;
};

struct Job {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x20];
    float unk48;
    uint8_t unk4c[6];
    uint8_t unk52;
};

extern "C" int hkbCpuBehaviorJob_processGenerateBehaviorGraphJob(void* self, Job* job)
{
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(job) + 0x10);

    TlsSlot* tls = static_cast<TlsSlot*>(TlsGetValue(hkMonitorStream_m_instance));
    uint8_t* r8 = tls->cursor;
    if (r8 < tls->limit) {
        *reinterpret_cast<const char**>(r8) = "LtprocessGenerateBehaviorGraphJob";
        *reinterpret_cast<const char**>(r8 + 0x10) = "Stgenerate";
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(r8 + 8) = static_cast<uint32_t>(tsc);
        tls->cursor = r8 + 0x18;
    }

    float f = *reinterpret_cast<float*>(rbx + 0x48);
    uint8_t b = *reinterpret_cast<uint8_t*>(rbx + 0x52);
    void* p20 = *reinterpret_cast<void**>(rbx + 0x20);
    void* p18 = *reinterpret_cast<void**>(rbx + 0x18);
    void* p10 = *reinterpret_cast<void**>(rbx + 0x10);
    hkbBehaviorGraph_generate_hkbContext_hkbGeneratorOutput_bool_float_bool(p10, p18, p20, b, f, 0);

    TlsSlot* tls2 = static_cast<TlsSlot*>(TlsGetValue(hkMonitorStream_m_instance));
    uint8_t* rcx = tls2->cursor;
    if (rcx < tls2->limit) {
        *reinterpret_cast<const char**>(rcx) = "StfinishJobAndGetNextJob";
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(rcx + 8) = static_cast<uint32_t>(tsc);
        tls2->cursor = rcx + 0x10;
    }

    int result = hkJobQueue_finishJobAndGetNextJob(self, job, job, 0);

    TlsSlot* tls3 = static_cast<TlsSlot*>(TlsGetValue(hkMonitorStream_m_instance));
    uint8_t* rcx2 = tls3->cursor;
    if (rcx2 < tls3->limit) {
        *reinterpret_cast<const char**>(rcx2) = string_1374;
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(rcx2 + 8) = static_cast<uint32_t>(tsc);
        tls3->cursor = rcx2 + 0x10;
    }

    return result;
}
}   // namespace ns_hkbCpuBehaviorJob_processGenerateBehaviorGraphJob

// @f4 0x141fae520
namespace ns_hkbCpuBehaviorJob_processGenerateNodesJob {
// Same code as 0x142302720 (matched). Original name unknown.
int hkbCpuBehaviorJob_processGenerateNodesJob(void* self) { return 1; }
}   // namespace ns_hkbCpuBehaviorJob_processGenerateNodesJob

// @f4 0x141fae530
namespace ns_hkbCpuBehaviorJob_processUpdateCharacterJob {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// TLS slot of the thread's timer command stream.
extern unsigned long hkMonitorStream_m_instance;

struct TimerStream {
    char* start;
    char* current;
    char* unk10;
    char* end;
};

struct TimerCommand {
    const char* name;
    uint32_t time;
};

struct TimerListCommand {
    const char* name;
    uint32_t time;
    const char* firstSplit;
};

inline TimerStream* GetTimerStream() { return static_cast<TimerStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

// Opens a named timer list with its first split.
inline void BeginTimerList(const char* name, const char* firstSplit) {
    TimerStream* stream = GetTimerStream();
    TimerListCommand* command = reinterpret_cast<TimerListCommand*>(stream->current);
    if (stream->current < stream->end) {
        command->name = name;
        command->firstSplit = firstSplit;
        command->time = static_cast<uint32_t>(__rdtsc());
        stream->current = reinterpret_cast<char*>(command + 1);
    }
}

// Writes a timer command (a split or the list end).
inline void WriteTimer(const char* name) {
    TimerStream* stream = GetTimerStream();
    TimerCommand* command = reinterpret_cast<TimerCommand*>(stream->current);
    if (stream->current < stream->end) {
        command->name = name;
        command->time = static_cast<uint32_t>(__rdtsc());
        stream->current = reinterpret_cast<char*>(command + 1);
    }
}

struct CharacterWorld {
    uint8_t header[0xa0];
    void* simulation;
};

struct CharacterJob {
    uint8_t header[0x20];
    CharacterWorld* world;
    void* character;
    float timestep;
};

struct CharacterJobQueue;

void hkbWorld_updateCharacter(float timestep, void* character, CharacterWorld* world, void* simulation);
int hkJobQueue_finishJobAndGetNextJob(CharacterJobQueue* queue, const CharacterJob& job, CharacterJob& nextJob, int flags);

// Runs one character update job, then fetches the next job.
int hkbCpuBehaviorJob_processUpdateCharacterJob(CharacterJobQueue* queue, CharacterJob& job) {
    BeginTimerList("LtprocessUpdateCharacterJob", "StupdateCharacter");
    hkbWorld_updateCharacter(job.timestep, job.character, job.world, job.world->simulation);
    WriteTimer("StfinishJobAndGetNextJob");
    int result = hkJobQueue_finishJobAndGetNextJob(queue, job, job, 0);
    WriteTimer("lt");
    return result;
}
}   // namespace ns_hkbCpuBehaviorJob_processUpdateCharacterJob

// @f4 0x141fae630
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace ns_hkbCpuBehaviorJob_initNodeSetup {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[], string_1374[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

template <class T> struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) throw() : m_initialCapacity(capacity) {
    if (capacity) {
      this->m_data = hkAllocateStack<T>(capacity);
    } else {
      this->m_data = 0;
    }
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkbNode;
class hkbModifier {
public:
  char m_pad[0x43];
  unsigned char m_nodeType;
};
struct hkbModifierInfo {
  hkbModifier *m_modifier;
  int m_modifierType;
};
class hkbGenerator {
public:
  char m_pad[0x88];
  hkbNode *m_modifier;
};
struct hkbBehaviorGraphData {
  char m_pad[0x10];
  float *m_attributes;
};
class hkbBehaviorGraph {
public:
  class GenerateWorkingData {
  public:
    char m_nodeToOutputMap[16];
    hkbBehaviorGraph &m_behaviorGraph;
  };
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_pad2[0x168 - 0xd0];
  hkArray<void *> m_modifierInfoBuffers;
};
extern hkbNode *hkbBehaviorGraph_getNodeClone(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph *self) throw();
extern void *hkMemoryRouter_easyAlloc(hkMemoryAllocator &b, int nbytes) throw();
extern void hkArrayUtil_reserveMore(hkMemoryAllocator &mem, void *array, int sizeElem) throw();
static inline void pushBackPtr(hkArray<void *> &array, void *element) throw() {
  if (array.getSize() == (array.getCapacityAndFlags() & 0x3fffffff))
    hkArrayUtil_reserveMore(hkContainerHeapAllocator::s_alloc, &array, 8);
  array.begin()[array.getSize()] = element;
  array.setSizeUnchecked(array.getSize() + 1);
}

struct hkbGenerateNodesJobNodeSetup {
  hkbNode *m_node;
  void *m_data;
  void *m_tracks;
  int m_trackSizeBytes;
  int m_dataSizeBytes;
  int m_firstChildIndex;
  int m_numChildren;
  int m_nodeType;
};
class hkbGenerateNodesJob {
public:
  char m_pad[0x60];
  float *m_attributes;
  char m_pad2[0x76 - 0x68];
  unsigned short m_numAttributes;
};

static __forceinline void initAttributes(hkbGenerateNodesJob &job, hkbBehaviorGraph &graph) {
  int numAttributes = hkbBehaviorGraph_getNumAttributes(&graph);
  if (numAttributes && job.m_attributes == 0) {
    job.m_numAttributes = static_cast<unsigned short>(numAttributes);
    job.m_attributes = graph.m_data->m_attributes;
  }
}

class hkbCpuUtils {
public:
  static void flattenModifiers(hkbModifier *rootModifierClone, hkbBehaviorGraph &rootBehavior,
                               hkArray<hkbModifier *> &modifiersLeafFirst) throw();
};
class hkbCpuBehaviorJob {
public:
  static void initNodeSetup(hkbGenerateNodesJobNodeSetup &nodeSetupInOut, hkbGenerateNodesJob &job,
                            hkbBehaviorGraph::GenerateWorkingData &data);
};

// src: PC_PDB_2019 0x141fae630
void hkbCpuBehaviorJob::initNodeSetup(hkbGenerateNodesJobNodeSetup &nodeSetupInOut, hkbGenerateNodesJob &job,
                                      hkbBehaviorGraph::GenerateWorkingData &data) {
  TIMER_INTERN("TtinitNodeSetup")
  hkbGenerator *node = static_cast<hkbGenerator *>(static_cast<void *>(nodeSetupInOut.m_node));
  nodeSetupInOut.m_data = 0;
  nodeSetupInOut.m_dataSizeBytes = 0;
  switch (nodeSetupInOut.m_nodeType) {
  case 4: {
    TIMER_INTERN("TthkbClipGenerator")
    initAttributes(job, data.m_behaviorGraph);
    TIMER_INTERN(string_92)
    break;
  }
  case 6: {
    TIMER_LIST("LthkbModifierGenerator", "StflattenModifiers")
    hkLocalArray<hkbModifier *> modifiersLeafFirst(16);
    hkbBehaviorGraph &graph = data.m_behaviorGraph;
    hkbCpuUtils::flattenModifiers(static_cast<hkbModifier *>(static_cast<void *>(hkbBehaviorGraph_getNodeClone(&graph, node->m_modifier))),
                                  graph, modifiersLeafFirst);
    TIMER_INTERN("StinitModifierInfos")
    const int numModifiers = modifiersLeafFirst.getSize();
    if (numModifiers > 0) {
      nodeSetupInOut.m_dataSizeBytes = numModifiers * sizeof(hkbModifierInfo);
      hkbModifierInfo *infos = static_cast<hkbModifierInfo *>(hkMemoryRouter_easyAlloc(hkMemoryRouter::getInstance().temp(), nodeSetupInOut.m_dataSizeBytes));
      nodeSetupInOut.m_data = infos;
      pushBackPtr(data.m_behaviorGraph.m_modifierInfoBuffers, infos);
      for (int i = 0; i < numModifiers; i++) {
        hkbModifier *modifier = modifiersLeafFirst[i];
        infos[i].m_modifier = modifier;
        infos[i].m_modifierType = modifier->m_nodeType;
      }
    }
    TIMER_INTERN(string_1374)
    break;
  }
  case 7: {
    TIMER_INTERN("TthkbReferencePoseGenerator")
    initAttributes(job, data.m_behaviorGraph);
    TIMER_INTERN(string_92)
    break;
  }
  }
  TIMER_INTERN(string_92)
}
}   // namespace ns_hkbCpuBehaviorJob_initNodeSetup
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")
