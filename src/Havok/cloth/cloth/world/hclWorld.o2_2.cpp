// Functions of Havok/cloth/cloth/world/hclWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141dcf0e0
namespace ns_hclWorld_registerWithJobQueue {
struct MessageObject {
    uint64_t unk00;
    uint64_t unk08;
};

struct HookState {
    void* target;
    uint32_t mode;
    void* handler;
    void* context;
};

union Storage {
    MessageObject object;
    HookState state;
};

extern uint32_t string_1988;
extern void* s_clothProcessFuncs;
extern void* s_clothProcessFuncs_1;
extern uint8_t finishClothJob;

void hkErrStream_ctor(MessageObject* obj, char* buffer, uint32_t size);
void hkOstream_operator_shl_hkOStream_2(MessageObject* obj, uint32_t* data);
void hkError_messageWarning(uint32_t code, char* buffer, const char* file, uint32_t line);
void hkErrStream_dtor(MessageObject* obj);
void popClothJob();
void hclFullClothJobCpu_hkJobQueue_hkJobQueue_JobQueueEntry();
void hclOperatorSequenceJobCpu_hkJobQueue_hkJobQueue_JobQueueEntry();
void hkJobQueue_registerJobHandler(void* arg, uint32_t size, HookState state);

void hclWorld_registerWithJobQueue(void* arg)
{
    Storage storage;

    if (arg == 0) {
        char buffer[512];
        hkErrStream_ctor(&storage.object, buffer, 512);
        hkOstream_operator_shl_hkOStream_2(&storage.object, &string_1988);
        hkError_messageWarning(0x7ffecf64, buffer, "World\\hclWorld.cpp", 0x79);
        hkErrStream_dtor(&storage.object);
    } else {
        storage.state.mode = 2;
        storage.state.context = &finishClothJob;
        storage.state.handler = (void*)popClothJob;
        storage.state.target = &s_clothProcessFuncs;

        s_clothProcessFuncs = (void*)hclFullClothJobCpu_hkJobQueue_hkJobQueue_JobQueueEntry;
        s_clothProcessFuncs_1 = (void*)hclOperatorSequenceJobCpu_hkJobQueue_hkJobQueue_JobQueueEntry;

        hkJobQueue_registerJobHandler(arg, 8, storage.state);
    }
}
}   // namespace ns_hclWorld_registerWithJobQueue

// @f4 0x141dcf1c0
namespace ns_hclWorld_addClothInstance {
class hclCollidable;
class hclAction;
class hclSimClothInstance { public: const hkArray<hclCollidable*>& getCollidables() const { return *reinterpret_cast<const hkArray<hclCollidable*>*>(reinterpret_cast<const char*>(this)+0xd0); } };
class hclClothInstance : public hkReferencedObject { public: const void* m_clothData; unsigned m_currentState; float m_stateTiming; hkArray<hclSimClothInstance*> m_simClothInstances; };
class hclWorldListener { public: virtual ~hclWorldListener(); virtual void clothInstanceAdded(hclClothInstance*)=0; virtual void clothInstanceRemoved(hclClothInstance*)=0; virtual void collidableAdded(hclCollidable*)=0; };
class hclWorld : public hkReferencedObject {
    hkArray<hclClothInstance*> m_clothInstances;
    hkArray<const hclCollidable*> m_worldCollidables;
    hkArray<const hclAction*> m_actions;
    hkArray<hclWorldListener*> m_worldListeners;
public: void addClothInstance(hclClothInstance*);
};
// src: PC_PDB_2019 0x141dcf1c0
void hclWorld::addClothInstance(hclClothInstance* clothInstance) {
    clothInstance->addReference();
    m_clothInstances.pushBack(clothInstance);
    for (int i=0;i<clothInstance->m_simClothInstances.getSize();++i) {
        const hclSimClothInstance* sim=clothInstance->m_simClothInstances[i];
        for (int j=0;j<sim->getCollidables().getSize();++j)
            for (int k=0;k<m_worldListeners.getSize();++k)
                m_worldListeners[k]->collidableAdded(sim->getCollidables()[j]);
    }
    for (int i=0;i<m_worldListeners.getSize();++i)
        m_worldListeners[i]->clothInstanceAdded(clothInstance);
}
}   // namespace ns_hclWorld_addClothInstance

// @f4 0x141dcf340
namespace ns_hclWorld_removeClothInstance {
class hclClothData;
class hclCollidable;
class hclAction;
class hclBuffer;
class hclTransformSet;

class hclSimClothInstance : public hkReferencedObject
{
public:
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
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_collidables;  // +0xd0
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

class hclWorldListener
{
public:
    virtual ~hclWorldListener();
    virtual void clothInstanceAddedCallback(hclClothInstance* clothInstance);
    virtual void clothInstanceRemovedCallback(hclClothInstance* clothInstance);
    virtual void collidableAddedCallback(const hclCollidable* collidable);
    virtual void collidableRemovedCallback(const hclCollidable* collidable);
};

class hclWorld : public hkReferencedObject
{
public:
    void removeClothInstance(hclClothInstance* clothInstance);

    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
};

// src: PC_PDB_2019 0x141dcf340
void hclWorld::removeClothInstance(hclClothInstance* clothInstance)
{
    const int index = m_clothInstances.indexOf(clothInstance);
    m_clothInstances.removeAt(index);

    for (int i = 0; i < m_worldListeners.getSize(); i++)
    {
        m_worldListeners[i]->clothInstanceRemovedCallback(clothInstance);
    }

    for (int s = 0; s < clothInstance->m_simClothInstances.getSize(); s++)
    {
        hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[s];
        for (int c = 0; c < simClothInstance->m_collidables.getSize(); c++)
        {
            for (int i = 0; i < m_worldListeners.getSize(); i++)
            {
                m_worldListeners[i]->collidableRemovedCallback(simClothInstance->m_collidables[c]);
            }
        }
    }

    clothInstance->removeReference();
}
}   // namespace ns_hclWorld_removeClothInstance

// @f4 0x141dcf4f0
namespace ns_hclWorld_registerWorldCollidable {
// Havok's reference-counted base: the reference count in the low 16 bits, the memory size in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		if (getMemorySizeAndFlags() != 0) {
			long oldValue;
			long newValue;
			do {
				oldValue = m_memSizeAndRefCount;
				newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
			} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
		}
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, void* a_array, int a_elementSize);

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum { CAPACITY_MASK = 0x3FFFFFFF };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	int indexOf(const T& a_value) const
	{
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == a_value) {
				return i;
			}
		}
		return -1;
	}

	void pushBack(const T& a_value)
	{
		if (m_size == getCapacity()) {
			hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(T));
		}
		m_data[m_size] = a_value;
		m_size++;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

class hkObjectListener
{
public:
	virtual ~hkObjectListener();
	virtual void unk08();
	virtual void unk10();
	virtual void objectAdded(hkReferencedObject* a_object);
};

class hkObjectSet
{
public:
	virtual ~hkObjectSet();

	void hclWorld_registerWorldCollidable(hkReferencedObject* a_object);

	uint64_t unk08;                         // 08
	uint64_t unk10;                         // 10
	uint64_t unk18;                         // 18
	hkArray<hkReferencedObject*> m_objects;  // 20
	uint64_t unk30;                         // 30
	uint64_t unk38;                         // 38
	hkArray<hkObjectListener*> m_listeners;  // 40
};

void hkObjectSet::hclWorld_registerWorldCollidable(hkReferencedObject* a_object)
{
	if (m_objects.indexOf(a_object) >= 0) {
		return;
	}
	a_object->addReference();
	m_objects.pushBack(a_object);
	for (int i = 0; i < m_listeners.m_size; ++i) {
		m_listeners.m_data[i]->objectAdded(a_object);
	}
}
}   // namespace ns_hclWorld_registerWorldCollidable

// @f4 0x141dcf5e0
namespace ns_hclWorld_unregisterWorldCollidable {
// A reference-counted object: the word at 08 holds the reference count (low half) and the memory size (high half);
// objects with no memory size are not counted.
struct CountedEntry {
    virtual ~CountedEntry();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();  // 18

    union RefWord {
        uint32_t raw;
        struct {
            uint32_t referenceCount : 16;
            uint32_t memSize : 16;
        } bits;
    };

    void RemoveReference()
    {
        if (refWord.bits.memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = static_cast<long>(refWord.raw);
                RefWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.referenceCount = word.bits.referenceCount - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&refWord.raw), newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                DeleteThis();
            }
        }
    }

    RefWord refWord;  // 08
};

// Told about every entry its owner drops.
struct EntryListener {
    virtual ~EntryListener();
    virtual void unk08();
    virtual void unk10();
    virtual void OnEntryAdded(CountedEntry* entry);    // 18
    virtual void OnEntryRemoved(CountedEntry* entry);  // 20
};

// A growable array: data, size, and the capacity with two flag bits on top.
template <typename T>
struct PointerArray {
    T* data;                   // 00
    int32_t size;              // 08
    int32_t capacityAndFlags;  // 0C

    int32_t IndexOf(const T& item, int32_t start = 0, int32_t end = -1) const
    {
        if (end < 0) {
            end = size;
        }
        for (int32_t i = start; i < end; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return -1;
    }

    // Removes the element at index; the last element takes its place.
    void RemoveAt(int32_t index)
    {
        --size;
        if (size != index) {
            CopyOne(data + index, data + size);
        }
    }

    static void CopyOne(void* dst, const void* src)
    {
        const uint64_t* from = static_cast<const uint64_t*>(src);
        uint64_t* to = static_cast<uint64_t*>(dst);
        for (int32_t i = 0; i < 1; ++i) {
            to[i] = from[i];
        }
    }
};

struct EntryOwner {
    void* unk00;                            // 00
    void* unk08;                            // 08
    void* unk10;                            // 10
    void* unk18;                            // 18
    PointerArray<CountedEntry*> entries;    // 20
    void* unk30;                            // 30
    void* unk38;                            // 38
    PointerArray<EntryListener*> listeners; // 40

    void hclWorld_unregisterWorldCollidable(CountedEntry* entry);
};

// Drops the entry (the last one takes its slot), tells every listener, then releases the owner's reference.
void EntryOwner::hclWorld_unregisterWorldCollidable(CountedEntry* entry)
{
    int32_t index = entries.IndexOf(entry);
    if (index >= 0) {
        entries.RemoveAt(index);
        for (int32_t i = 0; i < listeners.size; ++i) {
            listeners.data[i]->OnEntryRemoved(entry);
        }
        entry->RemoveReference();
    }
}
}   // namespace ns_hclWorld_unregisterWorldCollidable

// @f4 0x141dcf6e0
namespace ns_hclWorld_addClothJobs {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*, float);
};

extern int hkMonitorStream_m_instance;
extern unsigned char string_92[];
extern unsigned char string_1992[];
extern unsigned char string_1993[];
extern unsigned char string_1994[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hclWorld_allocateBuffers(Object3*, void*, int);
void hclWorld_fullClothInitStep(Object3*, void*, float, bool, void*, void*);

void hclWorld_addClothJobs(Object3* apArg1, void* apArg2, int apArg3, float apArg4, void* apArg5, void* apArg6)
{
    Object* result = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        (&value2->m0)[0] = (const char*)string_1992;
        (&value2->m8)[0] = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hclWorld_allocateBuffers(apArg1, apArg5, apArg3);
    Object* result3 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result3->m8 < (void*)result3->m18)
    {
        Object2* value5 = result3->m8;
        (&value5->m0)[0] = (const char*)string_1993;
        (&value5->m8)[0] = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
    int i = 0;
    if (apArg1->m48 > i)
    {
        uint8_t* offset = 0;
        do
        {
            Object4* sub = (Object4*)(*(void**)((uint8_t*)apArg1->m40 + (uint64_t)(intptr_t)offset));
            sub->vf5(apArg1, apArg4);
            offset = offset + 8;
            i = i + 1;
        } while (i < apArg1->m48);
    }
    Object* result5 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    const char* et = (const char*)string_92;
    if ((void*)result5->m8 < (void*)result5->m18)
    {
        Object2* value12 = result5->m8;
        (&value12->m0)[0] = et;
        (&value12->m8)[0] = (int)__rdtsc();
        result5->m8 = (Object2*)&value12->m10;
    }
    Object* result6 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result6->m8 < (void*)result6->m18)
    {
        Object2* value14 = result6->m8;
        (&value14->m0)[0] = (const char*)string_1994;
        (&value14->m8)[0] = (int)__rdtsc();
        result6->m8 = (Object2*)&value14->m10;
    }
    hclWorld_fullClothInitStep(apArg1, apArg2, apArg4, false, apArg5, apArg6);
    Object* result7 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result7->m8 < (void*)result7->m18)
    {
        Object2* value16 = result7->m8;
        (&value16->m0)[0] = et;
        (&value16->m8)[0] = (int)__rdtsc();
        result7->m8 = (Object2*)&value16->m10;
    }
    Object* result8 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if ((void*)result8->m8 < (void*)result8->m18)
    {
        Object2* value18 = result8->m8;
        (&value18->m0)[0] = et;
        (&value18->m8)[0] = (int)__rdtsc();
        result8->m8 = (Object2*)&value18->m10;
    }
}
}   // namespace ns_hclWorld_addClothJobs

// @f4 0x141dcf8e0
namespace ns_hclWorld_addValidClothJobs {
extern "C" {
extern uint32_t hkMonitorStream_m_instance;
extern const char string_92[];
extern const char string_1992[];
extern const char string_1993[];
extern const char string_1994[];
extern void* (*imp_TlsGetValue)(uint32_t index);
}

struct TraceEntry
{
    const char* name;
    uint32_t stamp;
};

struct TraceBuffer
{
    void* unk00;
    TraceEntry* cursor;
    void* unk10;
    TraceEntry* limit;
};

static inline void AddTrace(const char* name)
{
    TraceBuffer* buffer = (TraceBuffer*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        entry->stamp = (uint32_t)__rdtsc();
        buffer->cursor = entry + 1;
    }
}

static inline void AddTraceMid(const char* name)
{
    TraceBuffer* buffer = (TraceBuffer*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        uint32_t stamp = (uint32_t)__rdtsc();
        entry->stamp = stamp;
        buffer->cursor = entry + 1;
    }
}

struct HclWorld;

struct Job
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(HclWorld* world, float value);
};

struct HclWorld
{
    uint8_t unk00[0x40];
    Job** jobs;
    int32_t jobCount;
};

extern "C" void hclWorld_allocateBuffers(HclWorld* world, void* context, int32_t count);
extern "C" void hclWorld_fullClothInitStep(HclWorld* world, void* queue, float value, bool flag, void* context, void* array);

void hclWorld_addValidClothJobs(HclWorld* world, void* queue, int32_t count, float value, void* context)
{
    AddTrace(string_1992);
    hclWorld_allocateBuffers(world, context, count);
    AddTrace(string_1993);

    for (int32_t i = 0; i < world->jobCount; ++i)
        world->jobs[i]->unk28(world, value);

    const char* repeatedName = string_92;
    AddTraceMid(repeatedName);
    AddTrace(string_1994);
    hclWorld_fullClothInitStep(world, queue, value, true, context, 0);
    AddTrace(repeatedName);
    AddTrace(repeatedName);
}
}   // namespace ns_hclWorld_addValidClothJobs

// @f4 0x141dcfae0
namespace ns_hclWorld_stepSingleThreaded {
// Steps every cloth instance of the world on the calling thread: pre-simulate callbacks, then for each instance
// whose current state has operators, run the pre-execute step, every operator and the post-execute step, with
// Havok timer marks around each phase; finishes with the post-simulate callback.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;     // thread slot of the monitor stream
extern const char string_1970[];      // timer label of the per-instance begin mark
extern const char string_92[];      // timer end label

struct TimerEvent
{
    const char* label;
    uint32_t cycle;

    void SetTime() { cycle = static_cast<uint32_t>(__rdtsc()); }
};

struct ObjectTimerEvent : TimerEvent
{
    uintptr_t object;
};

struct MonitorStream
{
    char* start;
    char* next;
    char* end;
    char* limit;

    bool MemoryAvailable() const { return next < limit; }
    char* GetEnd() const { return next; }
    void SetEnd(char* position) { next = position; }

    static MonitorStream* Get() { return static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void Mark(const char* label)
    {
        if (MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(GetEnd());
            event->label = label;
            event->SetTime();
            SetEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclOperator;
struct hclWorld;
struct hclClothInstance;

struct hclClothState
{
    char data00[0x18];
    int32_t* operatorIndices;   // 0x18
    int32_t operatorCount;      // 0x20
};

struct hclClothData
{
    char data00[0x10];
    uintptr_t name;             // 0x10 string pointer, low bit flags ownership
    char data18[0x30];
    hclOperator** operators;    // 0x48
    int32_t operatorCount;      // 0x50
    hclClothState** states;     // 0x58
};

struct hclOperatorExecutionData
{
    float timestep;                 // 0x00
    hclWorld* world;                // 0x08
    hclClothInstance* instance;     // 0x10
    void* buffer;                   // 0x18
    bool simulateOnly;              // 0x20
    int32_t operatorOffset;         // 0x24
};

struct hclOperatorDispatcher
{
    static void _dispatchCpu(const hclOperator* op, const hclOperatorExecutionData& data);
};

struct hclClothInstance
{
    void* vtable;                   // 0x00
    uint64_t data08;                // 0x08
    hclClothData* clothData;        // 0x10
    int32_t currentState;           // 0x18

    void _preExecuteCloth(hclOperatorExecutionData& data);   // pre-execute
    void _postExecuteCloth(hclOperatorExecutionData& data);   // post-execute
};

struct hclWorldStepListener
{
    virtual ~hclWorldStepListener();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void PreSimulate(hclWorld* world, float timestep);
};

struct hclWorld
{
    void* vtable;                           // 0x00
    uint64_t data08;                        // 0x08
    hclClothInstance** instances;           // 0x10
    int32_t instanceCount;                  // 0x18
    char data1c[0x24];
    hclWorldStepListener** listeners;       // 0x40
    int32_t listenerCount;                  // 0x48
    char data4c[0x4d];
    bool simulateOnly;                      // 0x99

    void hclWorld_allocateBuffers(void* buffer, int32_t threadCount);   // allocate buffers
    void* _getNextAvailableBuffer();                                  // next available buffer
    void hclWorld_firePostSimulateCallback(float timestep);                     // fire post-simulate callback
    void stepSingleThreaded(float timestep, void* buffer);
};

void hclWorld::stepSingleThreaded(float timestep, void* buffer)
{
    hclWorld_allocateBuffers(buffer, 1);
    for (int32_t i = 0; i < listenerCount; ++i)
        listeners[i]->PreSimulate(this, timestep);

    const int32_t count = instanceCount;
    for (int64_t index = 0; index < count; ++index) {
        hclClothInstance* instance = instances[index];
        if (instance->clothData->states[instance->currentState]->operatorCount == 0)
            continue;

        hclOperatorExecutionData data;
        data.timestep = timestep;
        data.operatorOffset = 0;
        data.instance = instance;
        data.world = this;
        data.buffer = _getNextAvailableBuffer();
        data.simulateOnly = simulateOnly;

        hclClothData* cloth = instance->clothData;
        const hclClothState* state = cloth->states[instance->currentState];
        if (MonitorStream::Get()->MemoryAvailable()) {
            ObjectTimerEvent* event = reinterpret_cast<ObjectTimerEvent*>(MonitorStream::Get()->GetEnd());
            event->label = string_1970;
            event->object = instance->clothData->name & ~static_cast<uintptr_t>(1);
            const uint64_t ticks = __rdtsc();
            const unsigned long slot = hkMonitorStream_m_instance;
            event->cycle = static_cast<uint32_t>(ticks);
            static_cast<MonitorStream*>(TlsGetValue(slot))->SetEnd(reinterpret_cast<char*>(event + 1));
        }
        instance->_preExecuteCloth(data);

        MonitorStream::Get()->Mark("TtExecute Operators");
        for (int32_t op = 0; op < state->operatorCount; ++op)
            hclOperatorDispatcher::_dispatchCpu(cloth->operators[state->operatorIndices[op]], data);
        MonitorStream* stream = MonitorStream::Get();
        if (stream->MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(stream->GetEnd());
            event->label = string_92;
            const uint32_t cycle = static_cast<uint32_t>(__rdtsc());
            stream->SetEnd(reinterpret_cast<char*>(event + 1));
            event->cycle = cycle;
        }

        instance->_postExecuteCloth(data);
        MonitorStream::Get()->Mark(string_92);
    }
    return hclWorld_firePostSimulateCallback(timestep);
}
}   // namespace ns_hclWorld_stepSingleThreaded

// @f4 0x141dcfd70
namespace ns_hclWorld_startStepMultiThreaded {
void hclWorld_addClothJobs();

void hclWorld_startStepMultiThreaded(void)
{
    hclWorld_addClothJobs();
    return;
}
}   // namespace ns_hclWorld_startStepMultiThreaded

// @f4 0x141dcfd80
namespace ns_hclWorld_finishStepMultiThreaded {
void hclWorld_firePostSimulateCallback();

void hclWorld_finishStepMultiThreaded(void)
{
    hclWorld_firePostSimulateCallback();
    return;
}
}   // namespace ns_hclWorld_finishStepMultiThreaded

// @f4 0x141dcfd90
namespace ns_hclWorld_calcStepBufferSize {
// The cloth world.  src: Havok (hclWorld)
class hclWorld {
public:
    int calcStepBufferSize(int numThreads);

    // hclWorld::_calcBufferStrategy  // src: modding community (Buffout 4 PDB)
    void _calcBufferStrategy(int numThreads, bool& singleBuffer, uint32_t& bufferSize);
};

// The buffer size a step needs.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int hclWorld::calcStepBufferSize(int numThreads)
{
    bool singleBuffer;
    uint32_t bufferSize;
    _calcBufferStrategy(numThreads, singleBuffer, bufferSize);
    return bufferSize;
}
}   // namespace ns_hclWorld_calcStepBufferSize

// @f4 0x141dcfdc0
namespace ns_hclWorld_addWorldListener {
struct PushArray {
    void** data;
    int32_t count;
    uint32_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    PushArray arr;
};

extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

void hclWorld_addWorldListener(Owner* self, void* value) {
    PushArray* arr = &self->arr;
    if (arr->count == (int32_t)(arr->capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 8);
    }
    arr->data[arr->count] = value;
    ++arr->count;
}
}   // namespace ns_hclWorld_addWorldListener

// @f4 0x141dcfec0
namespace ns_hclWorld_addAction {
extern "C" void hkArrayUtil_reserveMore(void* aTable, void* aSelf, unsigned int aStride);
extern "C" char hkContainerHeapAllocator_s_alloc[];

// A key object with a 16-bit reference count beside a flag word.
// src: reasoned name
struct Entry
{
    char pad0[8];
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// A counted array of entries.  src: reasoned name
struct EntryArray
{
    Entry** m_pData;            // +0x00
    int m_iCount;               // +0x08
    unsigned int m_uiCapacity;  // +0x0C (low 30 bits are the capacity)
};

// The owner of the array.  src: reasoned name
struct ArrayOwner
{
    char pad0[0x30];
    EntryArray m_array;  // +0x30
};

// Raises the low 16-bit count without touching the flag half.
// src: reasoned name
static __forceinline void AddRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue + 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
}

// Keeps the entry alive and appends it to the owner's array.
// src: reasoned name
void hclWorld_addAction(ArrayOwner* self, Entry* aEntry)
{
    if (*(unsigned short*)((char*)aEntry + 0x0A) != 0)
        AddRef16(&aEntry->m_uiRefAndFlags);

    EntryArray* array = &self->m_array;
    if (array->m_iCount == (int)(array->m_uiCapacity & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);
    array->m_pData[array->m_iCount] = aEntry;
    ++array->m_iCount;
}
}   // namespace ns_hclWorld_addAction
