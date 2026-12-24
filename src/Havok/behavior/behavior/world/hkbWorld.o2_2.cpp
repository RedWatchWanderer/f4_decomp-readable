// Functions of Havok/behavior/behavior/world/hkbWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c2060
namespace ns_hkbWorld_activateAllCharacters {
struct ItemArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    int count;
};

void hkbCharacter_activate(void* item);

void hkbWorld_activateAllCharacters(ItemArray* array)
{
    int count = array->count;
    for (int i = 0; i < count; ++i) {
        hkbCharacter_activate(array->items[i]);
    }
}
}   // namespace ns_hkbWorld_activateAllCharacters

// @f4 0x1418c20b0
namespace ns_hkbWorld_deactivateAllCharacters {
void hkbCharacter_deactivate(void* item, int arg);

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    int count;
};

void hkbWorld_deactivateAllCharacters(Container* container)
{
    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        hkbCharacter_deactivate(container->items[i], 0);
    }
}
}   // namespace ns_hkbWorld_deactivateAllCharacters

// @f4 0x1418c2100
namespace ns_hkbWorld_addListener {
struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

struct PtrArrayOwner {
    uint8_t unk00[0x30];
    PtrArray array;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PtrArray* array, uint32_t allocatorTag);

void hkbWorld_addListener(PtrArrayOwner* owner, void* value)
{
    PtrArray* array = &owner->array;

    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace ns_hkbWorld_addListener

// @f4 0x1418c21c0
namespace ns_hkbWorld_getListeners {
struct Obj
{
    char pad[48];
    char f;
    void* hkbWorld_getListeners();
};

void* Obj::hkbWorld_getListeners()
{
    return &f;
}
}   // namespace ns_hkbWorld_getListeners

// @f4 0x1418c21d0
namespace ns_hkbWorld_step {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const char string_92[];  // "Et"
extern const char string_1535[];  // "TthkbWorld::step"
extern unsigned hkMonitorStream_m_instance;

struct hkJobQueue;
struct hkThreadPool;

class hkbWorld  // src: PC_PDB_2019 0x1418c21d0
{
public:
    virtual void step(float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool);  // src: PC_PDB_2019 0x1418c21d0
};

extern "C" {
void hkbWorld_stepSingleThreaded(hkbWorld* world, float deltaTime);                              // hkbWorld::stepSingleThreaded
void hkbWorld_stepMultithreaded(hkbWorld* world, float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool);  // hkbWorld::stepMultithreaded
}

void hkbWorld::step(float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool)  // src: PC_PDB_2019 0x1418c21d0
{
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(hkMonitorStream_m_instance);
    unsigned __int64* cur = (unsigned __int64*)pValue[1];
    if ((unsigned __int64)cur < pValue[3])
    {
        *cur = (unsigned __int64)string_1535;
        unsigned __int64 cycle = __rdtsc();
        unsigned __int64* next = cur + 2;
        *((unsigned int*)next - 2) = (unsigned int)cycle;
        pValue[1] = (unsigned __int64)next;
    }

    if (jobQueue != nullptr && threadPool != nullptr)
        hkbWorld_stepMultithreaded(this, deltaTime, jobQueue, threadPool);
    else
        hkbWorld_stepSingleThreaded(this, deltaTime);

    pValue = (unsigned __int64*)TlsGetValue(hkMonitorStream_m_instance);
    cur = (unsigned __int64*)pValue[1];
    if ((unsigned __int64)cur < pValue[3])
    {
        *cur = (unsigned __int64)string_92;
        unsigned __int64 cycle = __rdtsc();
        unsigned __int64* next = cur + 2;
        *((unsigned int*)next - 2) = (unsigned int)cycle;
        pValue[1] = (unsigned __int64)next;
    }
}
}   // namespace ns_hkbWorld_step

// @f4 0x1418c22b0
namespace ns_hkbWorld_stepSingleThreaded {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) throw() {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() throw() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

class hkbCharacter;
class hkbBehaviorGraph;

class hkbContext {
public:
    char m_data[0x60];
};

class hkbGeneratorOutput {
public:
    char m_data[0x10];
};

class hkbBehaviorGraph {
public:
    void generate(const hkbContext &context, hkbGeneratorOutput &output, bool setCharacterPose, float timeOffset,
                  bool doUpdateActiveNodesFirst);
};

class hkbWorldListener {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void postGenerateCallback(hkbCharacter *character, float deltaTime);
};

class hkbPhysicsInterface {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void postStep();
};

struct hkbGenerateWorkingData {
    char m_pad[0x10];
    hkbBehaviorGraph *m_behavior;
    char m_pad2[0x60 - 0x18];
};

struct hkbStepWorkingData {
    hkbContext *m_contexts;
    hkbGeneratorOutput *m_generatorOutputs;
    hkbGenerateWorkingData *m_generateWorkingData;
    hkInt32 m_numCharacters;
    hkReal m_deltaTime;
};

class hkbWorld : public hkReferencedObject {
public:
    void stepSingleThreaded(hkReal deltaTime);

protected:
    void allocateWorkingData(hkReal deltaTime);
    void deallocateWorkingData();
    void updateAllCharacters(hkReal deltaTime);
    void applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                             int numCharacters);
    void copyPoseToCharacters(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                              int numCharacters);
    void transferSharedEvents();

public:
    hkArray<hkRefPtr<hkReferencedObject> > m_sceneModifiers;
    hkArray<hkbCharacter *> m_characters;
    hkArray<hkbWorldListener *> m_listeners;
    char m_pad[0xf8 - 0x40];
    hkbPhysicsInterface *m_physicsInterface;
    hkbStepWorkingData *m_workingData;
    char m_pad2[0x12c - 0x108];
    hkReal m_deltaTime;
    hkUint8 m_simulationState;
};

// src: PC_PDB_2019 0x1418c22b0
void hkbWorld::stepSingleThreaded(hkReal deltaTime) {
    if (m_simulationState != 1 && m_simulationState != 3) {
        m_deltaTime = deltaTime;
        hkMonitorStream::getInstance().timer("TtstepSt");
        allocateWorkingData(deltaTime);
        updateAllCharacters(deltaTime);
        for (int i = 0; i < m_workingData->m_numCharacters; i++) {
            m_workingData->m_generateWorkingData[i].m_behavior->generate(
                m_workingData->m_contexts[i], m_workingData->m_generatorOutputs[i], false, 0.0f, false);
        }
        applySceneModifiers(m_workingData->m_contexts, m_workingData->m_generatorOutputs,
                            m_workingData->m_deltaTime, m_workingData->m_numCharacters);
        copyPoseToCharacters(m_workingData->m_contexts, m_workingData->m_generatorOutputs, deltaTime,
                             m_workingData->m_numCharacters);
        transferSharedEvents();
        deallocateWorkingData();
        if (m_simulationState == 2)
            m_simulationState = 1;
        if (m_physicsInterface)
            m_physicsInterface->postStep();
        hkMonitorStream::getInstance().timer(string_92);
    }
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); i++) {
        for (int j = 0; j < m_characters.getSize(); j++)
            m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    }
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hkbWorld_stepSingleThreaded

// @f4 0x1418c2540
namespace ns_hkbWorld_stepMultithreaded {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x12c];
    float m12c;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

extern int hkMonitorStream_m_instance;
extern unsigned char string_1374[];
extern unsigned char string_1536[];
extern unsigned char string_1537[];
extern unsigned char string_1538[];
extern unsigned char string_1539[];
extern unsigned char string_1540[];
extern void* imp_TlsGetValue[];

void hkbWorld_beginStepMultithreaded(Object*, float);
unsigned char hkbWorld_getMoreJobsMultithreaded(Object*, void*);
void hkJobQueue_processAllJobs(void*, unsigned char);

void hkbWorld_stepMultithreaded(Object* apArg1, float apArg2, void* apArg3, Object4* apArg4)
{
    Object2* tls;
    Object3* entry;
    uint64_t stamp;
    unsigned char more;

    apArg1->m12c = apArg2;

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = (void*)string_1536;
        entry->m10 = (void*)string_1537;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x18);
    }

    hkbWorld_beginStepMultithreaded(apArg1, apArg2);

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = (void*)string_1538;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }

    int count = 0;
    more = hkbWorld_getMoreJobsMultithreaded(apArg1, apArg3);
    if (more != 0)
    {
        void* stage2 = (void*)string_1539;
        void* stage3 = (void*)string_1540;
        do
        {
            apArg4->vf4(apArg3, 15);
            hkJobQueue_processAllJobs(apArg3, 1);
            apArg4->vf7();
            count = count + 1;
            if (count == 1)
            {
                tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
                entry = tls->m8;
                if ((void*)entry < (void*)tls->m18)
                {
                    entry->m0 = stage2;
                    stamp = __rdtsc();
                    entry->m8 = (int)stamp;
                    tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
                }
            }
            else if (count == 2)
            {
                tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
                entry = tls->m8;
                if ((void*)entry < (void*)tls->m18)
                {
                    entry->m0 = stage3;
                    stamp = __rdtsc();
                    entry->m8 = (int)stamp;
                    tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
                }
            }
            more = hkbWorld_getMoreJobsMultithreaded(apArg1, apArg3);
        } while (more != 0);
    }

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = string_1374;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }
}
}   // namespace ns_hkbWorld_stepMultithreaded

// @f4 0x1418c2730
namespace ns_hkbWorld_beginStepMultithreaded {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
    unsigned char m119; // +0x119
};

void hkbWorld_allocateWorkingData(void*);
void hkbWorld_updateAllCharacters(void*, float);

void hkbWorld_beginStepMultithreaded(Object* apArg1, float apArg2)
{
    hkbWorld_allocateWorkingData(apArg1);
    if (apArg1->m118 != 0)
    {
        apArg1->m119 = 1;
        return;
    }
    hkbWorld_updateAllCharacters(apArg1, apArg2);
    apArg1->m119 = 2;
}
}   // namespace ns_hkbWorld_beginStepMultithreaded

// @f4 0x1418c2790
namespace ns_hkbWorld_getMoreJobsMultithreaded {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};
class hkbCharacter;
class hkbGeneratorOutput;
class hkbContext {
public:
  hkbCharacter *m_character;
  char state[88];
};
struct hkbGenerateWorkingData {
  char state[96];
};
class hkbBehaviorGraph;
class hkbEvent;
class hkbWorldListener {
public:
  virtual ~hkbWorldListener();
  virtual void characterAddedCallback(hkbCharacter *);
  virtual void characterRemovedCallback(hkbCharacter *);
  virtual void characterBehaviorChangedCallback(hkbCharacter *,
                                                hkbBehaviorGraph *);
  virtual void activeNodesChangedCallback(hkbCharacter *);
  virtual void characterActivatedCallback(hkbCharacter *);
  virtual void characterDeactivatedCallback(hkbCharacter *);
  virtual void eventRaisedCallback(hkbCharacter *, const hkbEvent &, bool);
  virtual void postGenerateCallback(hkbCharacter *, float);
};
class hkbPhysicsInterface : public hkReferencedObject {
public:
  virtual class hkbRagdollInterface *
  createRagdollInterface(const class hkbCharacterSetup *,
                         const class hkRootLevelContainer &) const = 0;
  virtual class hkbCharacterController *createCharacterController(
      const struct hkbCharacterControllerSetup &,
      const struct hkbCharacterControllerInstanceSetup &) const = 0;
  virtual class hkbRagdollController *createRagdollController(
      const struct hkbRagdollControllerSetup &,
      const struct hkbRagdollControllerInstanceSetup &) const = 0;
  virtual hkBool isRigidBodyInWorld(void *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned, unsigned) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame();
};
struct __declspec(align(16)) hkbBehaviorJob {
  unsigned char subType, type, spu;
  unsigned short size;
  short threadAffinity;
  void *internal;
  hkbGenerateWorkingData *m_behaviorGenerateData;
  hkbBehaviorJob(unsigned char sub, unsigned short bytes)
      : subType(sub), type(7), spu(2), size(bytes), threadAffinity(-1),
        m_behaviorGenerateData(0) {}
};
struct hkbUpdateCharacterJob : hkbBehaviorJob {
  __declspec(align(16)) hkbCharacter &m_character;
  hkbContext &m_context;
  float m_deltaTime;
  hkbUpdateCharacterJob(hkbCharacter &character, hkbContext &context,
                        float deltaTime)
      : hkbBehaviorJob(2, sizeof(*this)), m_character(character),
        m_context(context), m_deltaTime(deltaTime) {}
};
class hkJobQueue {
public:
  struct JobQueueEntry {};
  enum JobPriority { HIGH, LOW };
  void addJob(JobQueueEntry &, JobPriority);
  void add(hkbBehaviorJob &job) {
    addJob(reinterpret_cast<JobQueueEntry &>(job), LOW);
  }
};
class hkbWorld {
  struct StepWorkingData {
    hkbContext *m_contexts;
    hkbGeneratorOutput *m_generatorOutputs;
    hkbGenerateWorkingData *m_generateWorkingData;
    int m_numCharacters;
    float m_deltaTime;
  };
  char sceneState[32];
  hkArray<hkbCharacter *> m_characters;
  hkArray<hkbWorldListener *> m_listeners;
  char linkersAndAttachments[184];
  hkbPhysicsInterface *m_physicsInterface;
  StepWorkingData *m_workingData;
  char eventState[16];
  hkBool m_enableMultithreadedUpdate;
  signed char m_multithreadingStage;
  hkBool m_isMultithreading;
  char stateAndTiming[21];
  unsigned char m_simulationState;

protected:
  void applySceneModifiers(hkbContext *, hkbGeneratorOutput *, float, int);
  void copyPoseToCharacters(hkbContext *, hkbGeneratorOutput *, float, int);
  void transferSharedEvents();
  void deallocateWorkingData();

public:
  bool getMoreJobsMultithreaded(hkJobQueue &);
};

// src: PC_PDB_2019 0x1418c2790
bool hkbWorld::getMoreJobsMultithreaded(hkJobQueue &jobQueue) {
  switch (m_multithreadingStage) {
  case 0:
    m_isMultithreading = false;
    return false;
  case 1:
    m_isMultithreading = true;
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbCharacter &character = *m_workingData->m_contexts[i].m_character;
      hkbUpdateCharacterJob job(character, m_workingData->m_contexts[i],
                                m_workingData->m_deltaTime);
      jobQueue.add(job);
    }
    break;
  case 2:
    m_isMultithreading = true;
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbBehaviorJob job(0, sizeof(hkbBehaviorJob));
      job.m_behaviorGenerateData = &m_workingData->m_generateWorkingData[i];
      jobQueue.add(job);
    }
    break;
  case 3: {
    m_isMultithreading = false;
    float deltaTime = m_workingData->m_deltaTime;
    applySceneModifiers(m_workingData->m_contexts,
                        m_workingData->m_generatorOutputs, deltaTime,
                        m_workingData->m_numCharacters);
    copyPoseToCharacters(m_workingData->m_contexts,
                         m_workingData->m_generatorOutputs, deltaTime,
                         m_workingData->m_numCharacters);
    transferSharedEvents();
    deallocateWorkingData();
    if (m_simulationState == 2)
      m_simulationState = 1;
    if (m_physicsInterface)
      m_physicsInterface->endFrame();
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); ++i)
      for (int j = 0; j < m_characters.getSize(); ++j)
        m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    hkMonitorStream::getInstance().timer(string_92);
    m_multithreadingStage = 0;
    return false;
  }
  }
  ++m_multithreadingStage;
  return true;
}
}   // namespace ns_hkbWorld_getMoreJobsMultithreaded

// @f4 0x1418c2ad0
namespace ns_hkbWorld_setPhysicsInterface {
// src: PC_PDB_2019 0x1418c2ad0
class __declspec(novtable) hkReferencedObject
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void deleteThisReferencedObject() const throw(); // slot 3

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            do
            {
                old = m_countAndSize;
            } while (_InterlockedCompareExchange(&m_countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&m_countAndSize, updated, old) != old);
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize; // +0x08
        struct
        {
            unsigned short m_referenceCount;  // +0x08
            unsigned short m_memSize;         // +0x0a
        };
    };
};

template <class TYPE> class hkRefPtr
{
public:
    __forceinline void operator=(TYPE* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    operator TYPE*() const { return m_pntr; }
    TYPE* operator->() const { return m_pntr; }
    TYPE* m_pntr;
};

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

class hkbPhysicsInterface : public hkReferencedObject {};

class hkbSceneModifier : public hkReferencedObject
{
public:
    enum { FOOT_IK = 2, HAND_IK = 5 };
};
class hkbFootIkSceneModifier : public hkbSceneModifier
{
public:
    hkbPhysicsInterface* m_physicsInterface; // +0x10
};
class hkbHandIkSceneModifier : public hkbSceneModifier
{
public:
    hkbPhysicsInterface* m_physicsInterface; // +0x10
};

class hkbAttachmentManager
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);
};

class hkbWorld : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);
    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers; // +0x10
    char pad20[0xf0 - 0x20];
    hkbAttachmentManager* m_attachmentManager;             // +0xf0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;      // +0xf8
};

void hkbWorld::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
    if (m_attachmentManager)
        m_attachmentManager->setPhysicsInterface(physicsInterface);
    if (m_sceneModifiers.getSize() > 0)
    {
        static_cast<hkbFootIkSceneModifier*>((hkbSceneModifier*)m_sceneModifiers[hkbSceneModifier::FOOT_IK])->m_physicsInterface = m_physicsInterface;
        static_cast<hkbHandIkSceneModifier*>((hkbSceneModifier*)m_sceneModifiers[hkbSceneModifier::HAND_IK])->m_physicsInterface = m_physicsInterface;
    }
}
}   // namespace ns_hkbWorld_setPhysicsInterface

// @f4 0x1418c2d20
namespace ns_hkbWorld_unlink {
struct SubObject;

struct Owner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    SubObject* unk80;
};

struct SubObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint8_t unk1a8;
    uint8_t unk1a9;
    uint8_t unk1aa;
    uint8_t enabled;
};

void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter(Owner* owner);
void hkbBehaviorLinkingUtils_removeAnnotationTriggers(SubObject* sub);

void hkbWorld_unlink(void* unused, Owner* owner)
{
    SubObject* sub = owner->unk80;
    if (sub != 0 && sub->enabled != 0)
    {
        hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter(owner);
        hkbBehaviorLinkingUtils_removeAnnotationTriggers(sub);
    }
}
}   // namespace ns_hkbWorld_unlink

// @f4 0x1418c2d60
namespace ns_hkbWorld_getEventId {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, __int64);

void hkbWorld_getEventId(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkStringMap(&apArg1->m50, apArg2, -1);
}
}   // namespace ns_hkbWorld_getEventId

// @f4 0x1418c2d80
namespace ns_hkbWorld_getEventName {
struct HandleArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t* items;
    int32_t count;
};

uint64_t hkbWorld_getEventName(const HandleArray* array, int32_t index)
{
    if (index < 0 || index >= array->count)
        return 0;
    return array->items[index] & 0xfffffffffffffffe;
}
}   // namespace ns_hkbWorld_getEventName

// @f4 0x1418c2db0
namespace ns_hkbWorld_getVariableId {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};
template <class OPS, class A>
class hkCachedHashMap {
public:
    uintptr_t getWithDefault(uintptr_t key, uintptr_t def) const;
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};
class hkbSymbolLinker : public hkReferencedObject {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;   // 10
    uint64_t unk20;
};
class hkbWorld : public hkReferencedObject {
public:
    int getVariableId(const char* name) const;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hkbSymbolLinker m_variableLinker;   // 68
};

// src: PC_PDB_2019 0x1418c2db0
int hkbWorld::getVariableId(const char* name) const {
    return static_cast<int>(m_variableLinker.m_nameToIdMap.getWithDefault(reinterpret_cast<uintptr_t>(name), static_cast<uintptr_t>(-1)));
}
}   // namespace ns_hkbWorld_getVariableId

// @f4 0x1418c2dd0
namespace ns_hkbWorld_getVariableName {
struct HandleArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t* items;
    int32_t count;
};

uint64_t hkbWorld_getVariableName(HandleArray* array, int32_t index)
{
    if (index < 0 || index >= array->count)
        return 0;
    return array->items[index] & 0xfffffffffffffffe;
}
}   // namespace ns_hkbWorld_getVariableName

// @f4 0x1418c3300
namespace ns_hkbWorld_deallocateWorkingData {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern void hkMapBase_clearAndDeallocate_hkMap(void *self, hkMemoryAllocator &alloc);
extern void hkMapBase_dtor_hkMap(void *self);
extern void hkbContext_dtor(void *self);

struct hkbContext {
  char state[0x60];
};
struct GenerateWorkingData {
  char state[0x60];
};
struct OutputEntry {
  void *m_data;
  hkBool m_owned;
  char pad[7];
};
class hkbWorld {
  struct StepWorkingData {
    hkbContext *m_contexts;
    OutputEntry *m_outputs;
    GenerateWorkingData *m_generateWorkingData;
    int m_numCharacters;
    float m_deltaTime;
  };
  char pad[0x100];
  StepWorkingData *m_workingData;

protected:
  void deallocateWorkingData();
};

// src: PC_PDB_2019 0x1418c3300
void hkbWorld::deallocateWorkingData() {
  if (m_workingData->m_numCharacters > 0) {
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      GenerateWorkingData &data = m_workingData->m_generateWorkingData[i];
      hkMapBase_clearAndDeallocate_hkMap(&data, hkContainerHeapAllocator_s_alloc);
      hkMapBase_dtor_hkMap(&data);
    }
    const int numData = m_workingData->m_numCharacters;
    GenerateWorkingData *dataArray = m_workingData->m_generateWorkingData;
    hkMemoryRouter::getInstance().heap().blockFree(dataArray, numData * (int)sizeof(GenerateWorkingData));
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      const OutputEntry &entry = m_workingData->m_outputs[i];
      if (entry.m_owned) {
        void *p = entry.m_data;
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
      }
    }
    const int numOut = m_workingData->m_numCharacters;
    OutputEntry *outArray = m_workingData->m_outputs;
    hkMemoryRouter::getInstance().heap().blockFree(outArray, numOut * (int)sizeof(OutputEntry));
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbContext_dtor(&m_workingData->m_contexts[i]);
    }
    const int numCtx = m_workingData->m_numCharacters;
    hkbContext *ctxArray = m_workingData->m_contexts;
    hkMemoryRouter::getInstance().heap().blockFree(ctxArray, numCtx * (int)sizeof(hkbContext));
  }
  StepWorkingData *workingData = m_workingData;
  hkMemoryRouter::getInstance().heap().blockFree(workingData, sizeof(StepWorkingData));
  m_workingData = 0;
}
}   // namespace ns_hkbWorld_deallocateWorkingData

// @f4 0x1418c34d0
namespace ns_hkbWorld_updateAllCharacters {
class hkbCharacter;
class hkbWorld;
struct hkbContext;
extern void hkbWorld_updateCharacter(float deltaTime, const hkbContext& context, hkbCharacter& character, hkbWorld* world);
struct hkbContext { hkbCharacter* m_character; char pad[0x58]; };
struct StepWorkingData { hkbContext* m_contexts; void* a; void* b; int m_numCharacters; float m_deltaTime; };
class hkbWorld {
public:
    void updateAllCharacters(float deltaTime);
    char pad[0x100];
    StepWorkingData* m_workingData;
};

// src: PC_PDB_2019 0x1418c34d0
void hkbWorld::updateAllCharacters(float deltaTime)
{
    for (int i = 0; i < m_workingData->m_numCharacters; i++) {
        hkbWorld_updateCharacter(deltaTime, m_workingData->m_contexts[i], *m_workingData->m_contexts[i].m_character, this);
    }
}
}   // namespace ns_hkbWorld_updateAllCharacters

// @f4 0x1418c3560
namespace ns_hkbWorld_updateCharacter {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x38];
    Object4* m80; // +0x80
    uint8_t pad88[0x30];
    void* mb8; // +0xb8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, float);
};


extern int hkMonitorStream_m_instance;
void* hkbRagdollDriver_preGenerate(void*, void*, float);
void* hkbBehaviorGraph_handleEvents(void*, void*, void*);
void* hkbWorld_notifyListenersOfEvents(void*, void*, void*, unsigned char);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbWorld_updateCharacter(float apArg1, void* apArg2, Object3* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TthkbWorld::updateCharacter";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object4* value6 = apArg3->m80;
    void* value7 = apArg3->mb8;
    if (apArg4 != 0)
    {
        void* value3 = value6;
        void* value4 = value7;
        hkbWorld_notifyListenersOfEvents(apArg4, apArg3, value7, 0);
        value6 = (Object4*)value3;
        value7 = value4;
    }
    hkbBehaviorGraph_handleEvents(value6, apArg2, value7);
    value6->vf8(apArg2, apArg1);
    if (apArg4 != 0)
    {
        hkbWorld_notifyListenersOfEvents(apArg4, apArg3, value7, 1);
    }
    hkbBehaviorGraph_handleEvents(value6, apArg2, value7);
    if (apArg3->m40 != 0)
    {
        hkbRagdollDriver_preGenerate(apArg3->m40, apArg2, 0.0f);
    }
    Object* result8 = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result8->m8 < (void*)result8->m18)
    {
        Object2* value14 = result8->m8;
        result8->m8->m0 = "Et";
        value14->m8 = (int)__rdtsc();
        result8->m8 = (Object2*)&value14->m10;
    }
}
}   // namespace ns_hkbWorld_updateCharacter
