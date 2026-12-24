// Functions of Havok/physics/physics/hknpGlobals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141802e10
namespace ns_hknpGlobalscreate {
extern unsigned long hkMemoryRouter_s_memoryRouter;

void* hknpGlobals_ctor(void* object);

struct ThreadContext2e10 {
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
};

struct Allocator2e10 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

void* hknpGlobalscreate()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext2e10* context = (ThreadContext2e10*)tls;
    Allocator2e10* allocator = (Allocator2e10*)context->unk58;
    void* result = allocator->unk08(0x110);
    if (result != 0)
        return hknpGlobals_ctor(result);
    return 0;
}
}   // namespace ns_hknpGlobalscreate

// @f4 0x141802e60
namespace ns_hknpGlobals_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void* hkBaseObject_vftable;

struct PairBuffer {
    const void* const* vtable;
    uint8_t unk08[0xf8];
    void* data;
    uint32_t unk108;
    int32_t count;
};

void hknpGlobals_dtor(PairBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk108 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator* allocator = reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hknpGlobals_dtor

// @f4 0x141802ed0
namespace ns_hknpGlobals_operator_new {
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

void hknpGlobals_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpGlobals_operator_new

// @f4 0x141802f00
namespace ns_hknpGlobals_operator_delete {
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

void hknpGlobals_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpGlobals_operator_delete

// @f4 0x141802f50
namespace ns_hknpGlobals_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpGlobals_dtor(void* self);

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
    hknpGlobals_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x110 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpGlobals_scalar_deleting_dtor

// @f4 0x142ae1f10
namespace ns_init_hkSingletonRegisterhknpGlobals {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhknpGlobals_m_next;
    extern float hkSingletonRegisterhknpGlobals;
}

void init_hkSingletonRegisterhknpGlobals() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhknpGlobals_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhknpGlobals;
}
}   // namespace ns_init_hkSingletonRegisterhknpGlobals
