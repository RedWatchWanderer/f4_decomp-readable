// Functions of Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ecd830
namespace ns_hkbBlendingTransitionEffect_useFromGeneratorToSyncOnly {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hkbBlendingTransitionEffect_useFromGeneratorToSyncOnly()
{
    return false;
}
}   // namespace ns_hkbBlendingTransitionEffect_useFromGeneratorToSyncOnly

// @f4 0x141ecd840
namespace ns_hkbBlendingTransitionEffect_getFromGeneratorSyncInfo {
// addr: 0x141ecd840
// src: reasoned

struct Item
{
    uint8_t pad00[0x43];
    uint8_t kind;
    uint8_t pad44[0x34];
    void* result;
};

struct Context
{
    uint8_t pad00[0x98];
    Item* item;
};

extern "C" void* hkbBehaviorGraph_getNodeClone(void* graph, void* node);

void* hkbBlendingTransitionEffect_getFromGeneratorSyncInfo(Context* context, void* graph)
{
    Item* item = context->item;
    uint8_t d = item->kind - 0x30;
    return d <= 0xf ? item->result : ((Item*)hkbBehaviorGraph_getNodeClone(graph, item))->result;
}
}   // namespace ns_hkbBlendingTransitionEffect_getFromGeneratorSyncInfo

// @f4 0x141ecd880
namespace ns_hkbBlendingTransitionEffect_getTransitionDuration {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float hkbBlendingTransitionEffect_getTransitionDuration(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace ns_hkbBlendingTransitionEffect_getTransitionDuration

// @f4 0x141ecd890
namespace ns_hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag {
struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t flagByte;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t partitionInfo;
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
    uint64_t arrayData;
    uint32_t arraySize;
    uint32_t arrayCapacity;
    uint64_t unk130;
    uint64_t unk138;
};

struct FinishLoadedFlag
{
    uint32_t value;
};

extern uint8_t hkbGenerator_vftable[];
extern uint8_t hkbBlendingTransitionEffect_vftable[];

extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flag);
extern "C" void hkbGeneratorPartitionInfo_ctor_void(void* partitionInfo);

// src: PC_PDB_2019 0x141ecd890
Object* hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(Object* self, FinishLoadedFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag.value);

    self->vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&self->partitionInfo);

    self->unk90 = 0;
    (&self->vtable)[0] = hkbBlendingTransitionEffect_vftable;
    self->arrayData = 0;
    self->arraySize = 0;
    self->arrayCapacity = 0x80000000;

    if (flag.value != 0)
        self->flagByte = 0x30;

    return self;
}
}   // namespace ns_hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecd950
namespace ns_hkbBlendingTransitionEffect_operator_new {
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

void hkbBlendingTransitionEffect_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbBlendingTransitionEffect_operator_new

// @f4 0x141ecd980
namespace ns_hkbBlendingTransitionEffect_operator_delete {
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

void hkbBlendingTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbBlendingTransitionEffect_operator_delete

// @f4 0x141ecd9e0
namespace ns_hkbBlendingTransitionEffect_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlendingTransitionEffect_dtor(void* self);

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
    hkbBlendingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBlendingTransitionEffect_scalar_deleting_dtor
