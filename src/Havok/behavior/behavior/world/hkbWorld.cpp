// Functions of Havok/behavior/behavior/world/hkbWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>

// @f4 0x1418c1e10
namespace ns_hkbWorld_getUp {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};


void* hkbWorld_getUp(Object* apArg1)
{
    return &apArg1->me0;
}
}   // namespace ns_hkbWorld_getUp

// @f4 0x1418c1e20
namespace ns_hkbWorld_setUp {
class hkbSceneModifier;
class hkbCharacter;
class hkbWorldListener;

// Havok's growing array: the block, the count and the capacity with its flags.
template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Reference-counted pointer.
template <class T>
class hkRefPtr
{
public:
    T* m_ptr;
};

// The header every Havok reference-counted object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

// Symbol names and their ids, as the behaviour linker keeps them.
class hkbSymbolLinker
{
public:
    ~hkbSymbolLinker();

    void* m_symbols;         // 0x00
    int m_symbolCount;       // 0x08
    int m_symbolCapacity;    // 0x0c
    void* m_mapData;         // 0x10
    int m_mapSize;           // 0x18
    int m_mapCapacity;       // 0x1c
    void* m_cache;           // 0x20
};

// Four-float vector of the SSE build the behaviour world keeps its directions in.
typedef __m128 hkVector4f;

class hkbWorld : public hkReferencedObject
{
public:
    void setUp(const hkVector4f& up);

    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers;  // 0x10
    hkArray<hkbCharacter*> m_characters;                    // 0x20
    hkArray<hkbWorldListener*> m_listeners;                 // 0x30
    hkbSymbolLinker m_eventLinker;                          // 0x40
    hkbSymbolLinker m_variableLinker;                       // 0x68
    hkbSymbolLinker m_attributeLinker;                      // 0x90
    hkbSymbolLinker m_characterPropertyLinker;              // 0xb8
    hkVector4f m_up;                                        // 0xe0
};

// src: PC_PDB_2019 0x1418c1e20
void hkbWorld::setUp(const hkVector4f& up)
{
    m_up = up;
}
}   // namespace ns_hkbWorld_setUp

// @f4 0x1418c1e40
namespace ns_hkbWorld_addCharacter {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbWorld;

class hkbCharacter : public hkReferencedObject
{
public:
    void setWorld(hkbWorld* world);
    void activate();
};

class hkbWorldListener
{
public:
    virtual void Slot0();
    virtual void characterAddedCallback(hkbCharacter* character);
};

template <class T>
struct hkArray
{
    void pushBack(T v)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = v;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbWorld : public hkReferencedObject
{
public:
    void addCharacter(hkbCharacter* character, bool activateCharacter);

    char pad10[0x10];
    hkArray<hkbCharacter*> m_characters;        // 0x20
    hkArray<hkbWorldListener*> m_listeners;     // 0x30
};

// src: PC_PDB_2019 0x1418c1e40
void hkbWorld::addCharacter(hkbCharacter* character, bool activateCharacter)
{
    if (character)
    {
        character->addReference();
        m_characters.pushBack(character);
        character->setWorld(this);
        if (activateCharacter)
            character->activate();
        for (int i = 0; i < m_listeners.m_size; i++)
            m_listeners.m_data[i]->characterAddedCallback(character);
    }
}
}   // namespace ns_hkbWorld_addCharacter

// @f4 0x1418c1f20
namespace ns_hkbWorld_removeCharacter {
class hkbWorld;
class hkbCharacter;

class hkbAttachmentManager {
public:
    void detachCharacter(hkbCharacter* character);
};

class hkbCharacter : public hkReferencedObject {
public:
    void deactivate(bool deactivateBehavior);
    void setWorld(hkbWorld* world);
};

class hkbWorldListener {
public:
    virtual ~hkbWorldListener();
    virtual void characterAdded(hkbCharacter* character);
    virtual void characterRemoved(hkbCharacter* character);
};

class hkbWorld : public hkReferencedObject {
public:
    void removeCharacter(hkbCharacter* character, bool deactivate, bool deactivateBehavior);

private:
    char m_worldStateBeforeCharacters[0x10];
    hkArray<hkbCharacter*> m_characters;
    hkArray<hkbWorldListener*> m_listeners;
    char m_worldStateBeforeAttachmentManager[0xb0];
    hkbAttachmentManager* m_attachmentManager;
};

// src: PC_PDB_2019 0x1418c1f20
void hkbWorld::removeCharacter(hkbCharacter* character, bool deactivate, bool deactivateBehavior)
{
    const int characterIndex = m_characters.indexOf(character);
    if (m_attachmentManager)
        m_attachmentManager->detachCharacter(character);
    m_characters.removeAt(characterIndex);
    if (deactivate)
        character->deactivate(deactivateBehavior);
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->characterRemoved(character);
    character->setWorld(nullptr);
    character->removeReference();
}
}   // namespace ns_hkbWorld_removeCharacter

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

extern const char str_Et[];  // "Et"
extern const char str_TthkbWorld_step[];  // "TthkbWorld::step"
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
        *cur = (unsigned __int64)str_TthkbWorld_step;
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
        *cur = (unsigned __int64)str_Et;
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
extern const char str_Et[];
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
        hkMonitorStream::getInstance().timer(str_Et);
    }
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); i++) {
        for (int j = 0; j < m_characters.getSize(); j++)
            m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    }
    hkMonitorStream::getInstance().timer(str_Et);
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
extern unsigned char str_lt[];
extern unsigned char str_LthkbWorld_stepMultithreaded[];
extern unsigned char str_Stbegin[];
extern unsigned char str_Ststage1[];
extern unsigned char str_Ststage2[];
extern unsigned char str_Ststage3[];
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
        entry->m0 = (void*)str_LthkbWorld_stepMultithreaded;
        entry->m10 = (void*)str_Stbegin;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x18);
    }

    hkbWorld_beginStepMultithreaded(apArg1, apArg2);

    tls = (Object2*)((void* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = (void*)str_Ststage1;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }

    int count = 0;
    more = hkbWorld_getMoreJobsMultithreaded(apArg1, apArg3);
    if (more != 0)
    {
        void* stage2 = (void*)str_Ststage2;
        void* stage3 = (void*)str_Ststage3;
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
        entry->m0 = str_lt;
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
extern const char str_Et[];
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
    hkMonitorStream::getInstance().timer(str_Et);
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

void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(Owner* owner);
void hkbBehaviorLinkingUtils_removeAnnotationTriggers(SubObject* sub);

void hkbWorld_unlink(void* unused, Owner* owner)
{
    SubObject* sub = owner->unk80;
    if (sub != 0 && sub->enabled != 0)
    {
        hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(owner);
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

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, __int64);

void hkbWorld_getEventId(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&apArg1->m50, apArg2, -1);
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
extern void hkMapBase_clearAndDeallocate_uint64(void *self, hkMemoryAllocator &alloc);
extern void hkMapBase_dtor_uint64(void *self);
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
      hkMapBase_clearAndDeallocate_uint64(&data, hkContainerHeapAllocator_s_alloc);
      hkMapBase_dtor_uint64(&data);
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

// @f4 0x1418c42c0
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier {
// hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbSceneModifier

// @f4 0x1418c4350
namespace ns_hkAllocateChunk_hkbWorld_StepWorkingData {
// src: PC_PDB_2019 0x1418c4350

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct StepWorkingData
{
    void* m_contexts;             // 0x00
    void* m_generatorOutputs;     // 0x08
    void* m_generateWorkingData;  // 0x10
    int m_numCharacters;          // 0x18
    float m_deltaTime;            // 0x1c
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::StepWorkingData* hkAllocateChunk<hkbWorld::StepWorkingData>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace ns_hkAllocateChunk_hkbWorld_StepWorkingData

// @f4 0x1418c4380
namespace ns_hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData {
// src: PC_PDB_2019 0x1418c4380
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Manager
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    Manager* manager;
};

void* hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace ns_hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData

// @f4 0x1418c43b0
namespace ns_hkAllocateChunk_hkbContext {
// src: PC_PDB_2019 0x1418c43b0
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Manager
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    Manager* manager;
};

void* hkAllocateChunk_hkbBehaviorGraph_GenerateWorkingData(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace ns_hkAllocateChunk_hkbContext

// @f4 0x1418c43e0
namespace ns_hkAllocateChunk_hkbGeneratorOutput {
// src: PC_PDB_2019 0x1418c43e0

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct GeneratorOutput
{
    void* m_tracks;      // 0x00
    bool m_deleteTracks;  // 0x08
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::GeneratorOutput* hkAllocateChunk<hkbWorld::GeneratorOutput>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace ns_hkAllocateChunk_hkbGeneratorOutput

// @f4 0x1418c4410
namespace ns_hkAllocateStack_hkbCharacter {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbCharacter;

class hkLifoAllocator {
public:
    uint8_t pad00[0x10];
    int m_slabSize;
    uint8_t pad14[0x04];
    void* m_cur;
    void* m_end;

    void* allocate(int numBytes) {
        char* cur = static_cast<char*>(m_cur);
        char* next = cur + numBytes;
        if (numBytes <= m_slabSize && next <= static_cast<char*>(m_end)) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

// src: PC_PDB_2019 0x1418c4410
template <typename T>
T* hkAllocateStack(int n, const char* what) {
    (void)what;
    hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = ((n * static_cast<int>(sizeof(T))) + 127) & ~127;
    return static_cast<T*>(alloc->allocate(numBytes));
}

template hkbCharacter** hkAllocateStack<hkbCharacter*>(int n, const char* what);
}   // namespace ns_hkAllocateStack_hkbCharacter

// @f4 0x1418c4460
namespace ns_hkAllocateStack_hkbSceneModifier {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418c4460)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbSceneModifier(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbSceneModifier

// @f4 0x1418c44b0
namespace ns_hkAllocateStack_hkbSceneCharacters_SceneCharacterInfo {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkbSceneCharacters_SceneCharacterInfo(int count)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 24);
}
}   // namespace ns_hkAllocateStack_hkbSceneCharacters_SceneCharacterInfo

// @f4 0x1418c4500
namespace ns_hkDeallocateChunk_hkbWorld_StepWorkingData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct DispatchObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t offset);
};

struct ThreadData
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
    DispatchObject* dispatcher;
};

void hkDeallocateChunk_hkbWorld_StepWorkingData(void* arg, uint32_t index)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->dispatcher->unk10(arg, index << 5);
}
}   // namespace ns_hkDeallocateChunk_hkbWorld_StepWorkingData

// @f4 0x1418c4540
namespace ns_hkDeallocateChunk_hkbBehaviorGraph_GenerateWorkingData {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Target
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t count);
};

struct TlsBlock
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
    Target* target;
};

void hkDeallocateChunk_hkbBehaviorGraph_GenerateWorkingData(void* arg, uint32_t count)
{
    TlsBlock* tlsBlock = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    tlsBlock->target->unk10(arg, count * 96);
}
}   // namespace ns_hkDeallocateChunk_hkbBehaviorGraph_GenerateWorkingData

// @f4 0x1418c4580
namespace ns_hkDeallocateChunk_hkbContext {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Target
{
    virtual void unk00();
    virtual void unk08();
    virtual void invoke(void* arg, uint32_t count);
};

struct TlsBlock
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
    Target* target;
};

void hkDeallocateChunk_hkbContext(void* arg, uint32_t count)
{
    TlsBlock* tlsBlock = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    tlsBlock->target->invoke(arg, count * 96);
}
}   // namespace ns_hkDeallocateChunk_hkbContext

// @f4 0x1418c45c0
namespace ns_hkDeallocateChunk_hkbGeneratorOutput {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct DispatchInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* arg, uint32_t tableIndex) = 0;
};

struct ThreadContext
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
    DispatchInterface* dispatcher;
};

void hkDeallocateChunk_hkbGeneratorOutput(void* arg, uint32_t index)
{
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    context->dispatcher->unk10(arg, index << 4);
}
}   // namespace ns_hkDeallocateChunk_hkbGeneratorOutput

// @f4 0x1418c4600
namespace ns_hkDeallocateStack_hkbCharacter {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4600)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbCharacter(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbCharacter

// @f4 0x1418c4670
namespace ns_hkDeallocateStack_hkbSceneModifier {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4670)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbSceneModifier(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbSceneModifier

// @f4 0x1418c46e0
namespace ns_hkDeallocateStack_hkbSceneCharacters_SceneCharacterInfo {
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

void hkLifoAllocator_slowBlockFree(void* allocator, void* memory, int size);

namespace hkbSceneCharacters {

struct SceneCharacterInfo
{
    long long m_a;
    long long m_b;
    long long m_c;
};

}

template <class T> void hkDeallocateStack(T* memory, int count);

// src: PC_PDB_2019 0x1418c46e0
template <>
void hkDeallocateStack<hkbSceneCharacters::SceneCharacterInfo>(hkbSceneCharacters::SceneCharacterInfo* memory, int count)
{
    int bytes = (count * (int)sizeof(hkbSceneCharacters::SceneCharacterInfo) + 127) & ~127;
    void* allocator = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & ~15;
    if (bytes <= *(int*)((char*)allocator + 0x10))
    {
        void* newTop = (char*)memory + aligned;
        if (newTop == *(void**)((char*)allocator + 0x18) &&
            *(void**)((char*)allocator + 0x28) != memory)
        {
            *(void**)((char*)allocator + 0x18) = memory;
            return;
        }
    }
    hkLifoAllocator_slowBlockFree(allocator, memory, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbSceneCharacters_SceneCharacterInfo

// @f4 0x1418c4910
namespace ns_hkLocalBuffer_hkbSceneModifier_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }

};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
class hkbSceneModifier;

// src: PC_PDB_2019 0x1418c4910
template <>
hkLocalBuffer<hkbSceneModifier*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbSceneModifier*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbSceneModifier**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbSceneModifier_ctor

// @f4 0x1418c4970
namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_ctor {
// src: PC_PDB_2019 0x1418c4970

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

namespace hkbSceneCharacters
{
struct SceneCharacterInfo
{
    unsigned char m_storage[24];
};
}

class hkLifoAllocator
{
public:
    void* allocate(int byteCount)
    {
        int rounded = (byteCount + 0x7f) & ~0x7f;
        char* block = m_current;
        char* next = block + rounded;
        if (rounded <= m_slabSize && next <= m_slabEnd)
        {
            m_current = next;
            return block;
        }
        return allocateFromNewSlab(rounded);
    }

protected:
    void* allocateFromNewSlab(int byteCount);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
};

template<class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int capacity, const char* what);

    T* m_data;
    int m_size;
};

template<class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_data = (T*)allocator->allocate((int)sizeof(T) * capacity);
    m_size = capacity;
}

template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_ctor

// @f4 0x1418c49e0
namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_ctor

// @f4 0x1418c4a60
namespace ns_hkLocalPointerMap_ctor_hkbCharacter {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_ctor_hkbCharacter

// @f4 0x1418c4ce0
namespace ns_hkbSharedEventQueue_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};

void hkCriticalSection_ctor(void*, int);

void* hkbSharedEventQueue_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    hkCriticalSection_ctor(&apArg1->m10, 0);
    return apArg1;
}
}   // namespace ns_hkbSharedEventQueue_ctor

// @f4 0x1418c4d50
namespace ns_hkArray_dtor_hkbSceneCharacters {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c4d50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_dtor_hkbSceneCharacters

// @f4 0x1418c4db0
namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c4db0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_dtor

// @f4 0x1418c4e10
namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418c4e10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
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
}   // namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_dtor

// @f4 0x1418c4e70
namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbSceneModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418c4e70
template <>
hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_dtor

// @f4 0x1418c5040
namespace ns_hkLocalBuffer_hkbSceneModifier_dtor {
// src: PC_PDB_2019 0x1418c5040

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class Buffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;
    char* m_field28;

protected:
    void slowBlockFree(void* ptr, int size);

    friend void hkLocalBuffer_hkbSceneModifier_dtor(Buffer* self);
};

class Buffer {
public:
    void* m_data;
    int m_size;
};

void hkLocalBuffer_hkbSceneModifier_dtor(Buffer* self) {
    int count = self->m_size;
    char* data = static_cast<char*>(self->m_data);
    int size = (count * static_cast<int>(sizeof(void*)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (size + 0xf) & ~0xf;
    if (size > allocator->m_maxSize || data + aligned != allocator->m_current ||
        allocator->m_field28 == data) {
        allocator->slowBlockFree(data, aligned);
        return;
    }
    allocator->m_current = data;
}
}   // namespace ns_hkLocalBuffer_hkbSceneModifier_dtor

// @f4 0x1418c50b0
namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

namespace hkbSceneCharacters
{
struct SceneCharacterInfo
{
    char data[24];
};
}

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

// src: PC_PDB_2019 0x1418c50b0
template <>
hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::~hkLocalBuffer()
{
    int count = m_size;
    hkbSceneCharacters::SceneCharacterInfo* data = m_data;
    unsigned long tlsIndex = hkMemoryRouter_s_memoryRouter;
    int scaledCount = count + count * 2;
    int numBytes = scaledCount * 8 + 127;
    numBytes &= 0xffffff80;
    hkLifoAllocatorState* allocator = static_cast<hkLifoAllocatorState*>(TlsGetValue(tlsIndex));
    int alignedBytes = (numBytes + 15) & 0xfffffff0;
    if (numBytes <= allocator->m_slabSize &&
        reinterpret_cast<char*>(data) + alignedBytes == allocator->m_cur &&
        allocator->m_firstNonLifoEnd != data) {
        allocator->m_cur = data;
    } else {
        hkLifoAllocator_slowBlockFree(allocator, data, alignedBytes);
    }
}
}   // namespace ns_hkLocalBuffer_hkbSceneCharacters_SceneCharacterInfo_dtor

// @f4 0x1418c5120
namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418c5120
extern "C" void hkMapBase_clearAndDeallocate_uint64(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor_uint64(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(this);
}
}   // namespace ns_hkLocalPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor

// @f4 0x1418c51b0
namespace ns_hkLocalPointerMap_dtor_hkbCharacter {
// src: PC_PDB_2019 0x1418c51b0
extern "C" void hkMapBase_clearAndDeallocate_uint64(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor_uint64(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
class hkbEventQueue;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, hkbEventQueue*, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(this);
}
}   // namespace ns_hkLocalPointerMap_dtor_hkbCharacter

// @f4 0x1418c5240
namespace ns_hkPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkbCharacter_int_hkContainerHeapAllocator_dtor

// @f4 0x1418c5270
namespace ns_hkPointerMap_hkbCharacter_hkbEventQueue_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbCharacter_hkbEventQueue_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkbCharacter_hkbEventQueue_hkContainerHeapAllocator_dtor

// @f4 0x1418c52a0
namespace ns_hkRefPtr_hkbSceneModifier_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbSceneModifier_dtor

// @f4 0x1418c5300
namespace ns_hkRefPtr_hkbUnloadedAnimationListener_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbUnloadedAnimationListener_dtor

// @f4 0x1418c53a0
namespace ns_hkbSceneCharacters_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_uint64(void* object, void* allocator);
void hkMapBase_dtor_uint64(void* object);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkbSceneCharacters_dtor(Object* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    hkMapBase_clearAndDeallocate_uint64(buffer, reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_uint64(buffer);
}
}   // namespace ns_hkbSceneCharacters_dtor

// @f4 0x1418c5420
namespace ns_hkbSharedEventQueue_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

typedef void (*DeleteFn)(void*);

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern "C" {
    extern DeleteFn imp_DeleteCriticalSection;
}

struct LockedBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
    CRITICAL_SECTION criticalSection;
};

void hkbSharedEventQueue_dtor(LockedBuffer* buffer)
{
    imp_DeleteCriticalSection(&buffer->criticalSection);

    int32_t count = buffer->count;
    buffer->field08 = 0;

    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }

    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkbSharedEventQueue_dtor

// @f4 0x1418c5490
namespace ns_hkbAttachmentFixupSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbAttachmentFixupSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_operator_new

// @f4 0x1418c54c0
namespace ns_hkbAttachmentManager_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbAttachmentManager_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkbAttachmentManager_operator_new

// @f4 0x1418c54f0
namespace ns_hkbAttachmentSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbAttachmentSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbAttachmentSceneModifier_operator_new

// @f4 0x1418c5520
namespace ns_hkbCharacterControllerSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCharacterControllerSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbCharacterControllerSceneModifier_operator_new

// @f4 0x1418c5560
namespace ns_hkbDockingSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbDockingSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbDockingSceneModifier_operator_new

// @f4 0x1418c5590
namespace ns_hkbFootIkSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbFootIkSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbFootIkSceneModifier_operator_new

// @f4 0x1418c55c0
namespace ns_hkbHandIkFixupSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbHandIkFixupSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbHandIkFixupSceneModifier_operator_new

// @f4 0x1418c55f0
namespace ns_hkbHandIkSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbHandIkSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbHandIkSceneModifier_operator_new

// @f4 0x1418c5620
namespace ns_hkbRagdollSceneModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbRagdollSceneModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbRagdollSceneModifier_operator_new

// @f4 0x1418c5650
namespace ns_hkbSharedEventQueue_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbSharedEventQueue_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x38));
  return;
}
}   // namespace ns_hkbSharedEventQueue_operator_new

// @f4 0x1418c5690
namespace ns_hkbBehaviorGraph_GenerateWorkingData_operator_delete {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbAttachmentManager
{
public:
	static void operator delete(void* p, size_t);

	uint8_t raw[0x60];
};

// src: PC_PDB_2019 0x1418c5690
void hkbAttachmentManager::operator delete(void* p, size_t)
{
	if (p) {
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
		router->heap->blockFree(p, sizeof(hkbAttachmentManager));
	}
}
}   // namespace ns_hkbBehaviorGraph_GenerateWorkingData_operator_delete

// @f4 0x1418c56d0
namespace ns_hkbAttachmentManager_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbAttachmentManager_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbAttachmentManager_operator_delete

// @f4 0x1418c5710
namespace ns_hkbContext_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbContext_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hkbContext_operator_delete

// @f4 0x1418c5750
namespace ns_hkbDockingSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbDockingSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDockingSceneModifier_operator_delete

// @f4 0x1418c57a0
namespace ns_hkbFootIkSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbFootIkSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbFootIkSceneModifier_operator_delete

// @f4 0x1418c57f0
namespace ns_hkbHandIkFixupSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbHandIkFixupSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbHandIkFixupSceneModifier_operator_delete

// @f4 0x1418c5840
namespace ns_hkbHandIkSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbHandIkSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbHandIkSceneModifier_operator_delete

// @f4 0x1418c5890
namespace ns_hkbSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbSceneModifier_operator_delete

// @f4 0x1418c58e0
namespace ns_hkbSharedEventQueue_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbSharedEventQueue_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace ns_hkbSharedEventQueue_operator_delete

// @f4 0x1418c5920
namespace ns_hkbWorld_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbWorld_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbWorld_operator_delete

// @f4 0x1418c5a70
namespace ns_hkRefPtr_hkbSceneModifier_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1418c5a70

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5ae0
namespace ns_hkbBehaviorGraph_GenerateWorkingData_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkbBehaviorGraph_GenerateWorkingData_scalar_deleting_dtor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return argument1;
}
}   // namespace ns_hkbBehaviorGraph_GenerateWorkingData_scalar_deleting_dtor

// @f4 0x1418c5b40
namespace ns_hkbAttachmentManager_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkbAttachmentManager_dtor(void* object);

struct TlsContext
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock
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
    TlsContext* context;
};

void* hkbAttachmentManager_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkbAttachmentManager_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace ns_hkbAttachmentManager_scalar_deleting_dtor

// @f4 0x1418c5b90
namespace ns_hkbContext_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkbContext_dtor(void* arg, uint32_t flags);

struct WorkerObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t size);
};

struct TlsData {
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
    WorkerObject* unk58;
};

void* hkbContext_scalar_deleting_dtor(void* arg, uint32_t flags)
{
    hkbContext_dtor(arg, flags);
    if ((flags & 1) != 0 && arg != 0) {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->unk58->unk10(arg, 0x60);
    }
    return arg;
}
}   // namespace ns_hkbContext_scalar_deleting_dtor

// @f4 0x1418c5be0
namespace ns_hkbDockingSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbDockingSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5c40
namespace ns_hkbFootIkSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkbFootIkSceneModifier : public hkReferencedObject {
public:
    virtual ~hkbFootIkSceneModifier() {}
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkbFootIkSceneModifier_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed scalar deleting destructor of hkbFootIkSceneModifier
void* hkbFootIkSceneModifier::hkbFootIkSceneModifier_scalar_deleting_dtor(unsigned int flags) {
    this->hkbFootIkSceneModifier::~hkbFootIkSceneModifier();
    if (flags & 1)
        hkbFootIkSceneModifier::operator delete(this, sizeof(hkbFootIkSceneModifier));
    return this;
}
}   // namespace ns_hkbFootIkSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5ca0
namespace ns_hkbHandIkFixupSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkFixupSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5d00
namespace ns_hkbHandIkSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5d60
namespace ns_hkbSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSceneModifier_scalar_deleting_dtor

// @f4 0x1418c5dc0
namespace ns_hkbSharedEventQueue_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkbSharedEventQueue_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    DeleteCriticalSection(&apArg1->m10, apArg2);
    int value2 = apArg1->mc;
    apArg1->m8 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 4) * 8);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, 0x38);
    }
    return apArg1;
}
}   // namespace ns_hkbSharedEventQueue_scalar_deleting_dtor

// @f4 0x1418c5e50
namespace ns_hkbWorld_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbWorld_dtor(void* self);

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
    hkbWorld_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbWorld_scalar_deleting_dtor

// @f4 0x1418c5ed0
namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_clearAndDeallocate

// @f4 0x1418c5f30
namespace ns_hkArrayBase_hkbWorldListener_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbWorldListener_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbWorldListener_clearAndDeallocate

// @f4 0x1418c5f90
namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_clearAndDeallocate {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkbSharedEventQueue_QueueEntry_clearAndDeallocate(Buffer* buffer, Allocator* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_clearAndDeallocate

// @f4 0x1418c5fe0
namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418c5fe0
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clearAndDeallocate

// @f4 0x1418c60b0
namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkbSceneCharacters { struct SceneCharacterInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c60b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbSceneCharacters::SceneCharacterInfo*>::_pushBack(hkMemoryAllocator& alloc, hkbSceneCharacters::SceneCharacterInfo* const& t);
}   // namespace ns_hkArrayBase_hkbSceneCharacters_SceneCharacterInfo_pushBack

// @f4 0x1418c6100
namespace ns_hkArrayBase_hkbWorldListener_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbWorldListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c6100
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbWorldListener*>::_pushBack(hkMemoryAllocator& alloc, hkbWorldListener* const& t);
}   // namespace ns_hkArrayBase_hkbWorldListener_pushBack

// @f4 0x1418c6150
namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_pushBack {
// src: PC_PDB_2019 0x1418c6150
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkbSceneModifier : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkbSceneModifier>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_pushBack

// @f4 0x1418c6220
namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418c6220
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbSceneModifier_clear

// @f4 0x1418c62d0
namespace ns_hkArray_clearAndDeallocate_hkbSceneCharacters {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c62d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbSceneCharacters

// @f4 0x1418c6330
namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c6330)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418c6390
namespace ns_hkArray_clearAndDeallocate_hkbSharedEventQueue {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418c6390)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbSharedEventQueue

// @f4 0x1418c63f0
namespace ns_hkArray_clearAndDeallocate_hkbSceneModifier {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbSceneModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418c63f0
template <>
void hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbSceneModifier>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbSceneModifier

// @f4 0x1418c6620
namespace ns_hkArray_pushBack_hkbSceneCharacters {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hkbSceneCharacters

// @f4 0x1418c6680
namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbWorldListener_hkContainerHeapAllocator_pushBack

// @f4 0x1418c66e0
namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_pushBack {
// src: PC_PDB_2019 0x1418c66e0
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

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkbSceneModifier : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1418c66e0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRefPtr_hkbSceneModifier_hkContainerHeapAllocator_pushBack
