// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419be8c0
namespace ns_hkbGeneratorTransitionEffect_createInternalState {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkbGeneratorTransitionEffectInternalState_vftable;

struct ThreadContext
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* (*allocate)(void* allocator, uint32_t size);
};

struct State
{
    void* vtable;
    uint32_t flags;
};

void* hkbGeneratorTransitionEffect_createInternalState()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    AllocatorVtable* vtable = *(AllocatorVtable**)context->allocator;
    State* state = (State*)vtable->allocate(context->allocator, 0x28);
    if (state != 0)
    {
        state->flags = 0xffff0001;
        state->vtable = &hkbGeneratorTransitionEffectInternalState_vftable;
        return state;
    }
    return 0;
}
}   // namespace ns_hkbGeneratorTransitionEffect_createInternalState

// @f4 0x1419be910
namespace ns_hkbGeneratorTransitionEffect_getInternalState {
void hkbGeneratorTransitionEffect_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0xbc);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0xc0);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0xc4);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 200);
  *(uint8_t *)(argument2 + 0x20) = *(uint8_t *)(argument1 + 0xcc);
  *(uint8_t *)(argument2 + 0x21) = *(uint8_t *)(argument1 + 0xcd);
  *(uint8_t *)(argument2 + 0x22) = *(uint8_t *)(argument1 + 0xce);
  *(uint8_t *)(argument2 + 0x23) = *(uint8_t *)(argument1 + 0xcf);
  *(uint8_t *)(argument2 + 0x24) = *(uint8_t *)(argument1 + 0xd0);
  *(uint8_t *)(argument2 + 0x25) = *(uint8_t *)(argument1 + 0xd1);
  return;
}
}   // namespace ns_hkbGeneratorTransitionEffect_getInternalState

// @f4 0x1419be980
namespace ns_hkbGeneratorTransitionEffect_setInternalState {
void hkbGeneratorTransitionEffect_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0xbc) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0xc0) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument2 + 0x1c);
  *(uint8_t *)(argument1 + 0xcc) = *(uint8_t *)(argument2 + 0x20);
  *(uint8_t *)(argument1 + 0xcd) = *(uint8_t *)(argument2 + 0x21);
  *(uint8_t *)(argument1 + 0xce) = *(uint8_t *)(argument2 + 0x22);
  *(uint8_t *)(argument1 + 0xcf) = *(uint8_t *)(argument2 + 0x23);
  *(uint8_t *)(argument1 + 0xd0) = *(uint8_t *)(argument2 + 0x24);
  *(uint8_t *)(argument1 + 0xd1) = *(uint8_t *)(argument2 + 0x25);
  return;
}
}   // namespace ns_hkbGeneratorTransitionEffect_setInternalState

// @f4 0x1419be9f0
namespace ns_hkbGeneratorTransitionEffectInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbGeneratorTransitionEffectInternalState_vftable[];

Object* hkbGeneratorTransitionEffectInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbGeneratorTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_ctor_void

// @f4 0x1419bea10
namespace ns_hkbGeneratorTransitionEffectInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbGeneratorTransitionEffectInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_dtor

// @f4 0x1419bea20
namespace ns_hkbGeneratorTransitionEffectInternalState_operator_new_u_int64 {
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

void hkbGeneratorTransitionEffectInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_operator_new_u_int64

// @f4 0x1419bea50
namespace ns_hkbGeneratorTransitionEffectInternalState_operator_delete {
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

void hkbGeneratorTransitionEffectInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_operator_delete

// @f4 0x1419beaa0
namespace ns_hkbGeneratorTransitionEffectInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_scalar_deleting_dtor
