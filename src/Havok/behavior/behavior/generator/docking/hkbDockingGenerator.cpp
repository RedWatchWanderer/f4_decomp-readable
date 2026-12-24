// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ed00b0
namespace ns_hkbDockingGenerator_updateSync {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0x8e];
    bool m_isSyncing;       // 0x8e
    char pad8f[0x19];
};

void hkString_memCpy(void* dst, const void* src, int size) throw();

class hkbNode
{
public:
    virtual ~hkbNode();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();

    char pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();
};

struct hkbCharacter
{
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

struct hkbContext
{
    hkbCharacter* m_character;              // 0x00
    hkbBehaviorGraph* m_rootBehavior;       // 0x08
};

struct ActiveTransitionInfo
{
    hkbNode* m_transitionEffect;            // 0x00
    char pad08[0x20];
};

template <class T>
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return ((T*)m_data)[i]; }
};

class hkbDockingGenerator : public hkbNode
{
public:
    virtual void updateSync(const hkbContext& context);

    char pad80[0x38];
    hkbNode* m_child;               // 0xb8
};

// src: PC_PDB_2019 0x141ed00b0
void hkbDockingGenerator::updateSync(const hkbContext& context)
{
    hkbBehaviorGraph* graph = context.m_rootBehavior;
    if (!graph)
        graph = context.m_character->m_behaviorGraph;
    hkbNode* node = graph->getNodeClone(m_child);
    hkbGeneratorSyncInfo* source = node->m_syncInfo;
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    hkbGeneratorSyncInfo* dest = m_syncInfo;
    hkString_memCpy(dest, source, 0xa8);
    dest->m_isSyncing = false;
}
}   // namespace ns_hkbDockingGenerator_updateSync

// @f4 0x141ed0140
namespace ns_hkbDockingGenerator_canRecycleOutput {
// Constant affirmative answer for the interior-cell world location query.
bool hkbDockingGenerator_canRecycleOutput()
{
    return true;
}
}   // namespace ns_hkbDockingGenerator_canRecycleOutput

// @f4 0x141ed0540
namespace ns_hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbNode_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

class hkbGeneratorPartitionInfo_ctor_void_
{
public:
    hkbGeneratorPartitionInfo_ctor_void_() throw();
    unsigned char info[0x38];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_ctor_hkFinishLoadedObjectFlag_(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo_ctor_void_ m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbDockingGenerator : public hkbGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    char pad88[0xe0 - 0x88];
};

// src: PC_PDB_2019 0x141ed0540
hkbDockingGenerator::hkbDockingGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xb;
}
}   // namespace ns_hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed0600
namespace ns_hkbDockingGenerator_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void hkbGenerator_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbDockingGenerator_dtor(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        HkRemoveReference(apArg1->mb8);
    }
    apArg1->mb8 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbDockingGenerator_dtor

// @f4 0x141ed0660
namespace ns_hkbDockingGenerator_operator_new {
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

void hkbDockingGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbDockingGenerator_operator_new

// @f4 0x141ed0690
namespace ns_hkbDockingGenerator_operator_delete {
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

void hkbDockingGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDockingGenerator_operator_delete
