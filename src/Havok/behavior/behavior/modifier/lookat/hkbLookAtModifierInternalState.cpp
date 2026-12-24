// Functions of Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141fd1ae0
namespace ns_hkbLookAtModifier_createInternalState {
// src: PC_PDB_2019 0x141fd1ae0 hkbLookAtModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbLookAtModifierInternalState {
public:
  virtual ~hkbLookAtModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbLookAtModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbLookAtModifierInternalState* hkbLookAtModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbLookAtModifierInternalState* r = 0;
  if (p) r = new (p) hkbLookAtModifierInternalState();
  return r;
}
}   // namespace ns_hkbLookAtModifier_createInternalState

// @f4 0x141fd1b30
namespace ns_hkbLookAtModifier_getInternalState {
struct Source
{
    uint8_t unk00[0xd6];
    uint8_t unkD6;
    uint8_t unkD7[0xe0 - 0xd7];
    uint8_t unkE0[0x10];
    uint32_t unkF0;
};

struct Dest
{
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint8_t unk24;
};

void hkbLookAtModifier_getInternalState(Source* src, Dest* dest)
{
    __m128 v = _mm_load_ps((const float*)&src->unkE0[0]);
    _mm_store_ps((float*)&dest->unk10[0], v);
    dest->unk20 = src->unkF0;
    dest->unk24 = src->unkD6;
}
}   // namespace ns_hkbLookAtModifier_getInternalState

// @f4 0x141fd1b60
namespace ns_hkbLookAtModifier_setInternalState {
struct Source
{
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint8_t unk24;
};

struct Dest
{
    uint8_t unk00[0xd6];
    uint8_t unkD6;
    uint8_t unkD7[0x09];
    uint8_t unkE0[0x10];
    uint32_t unkF0;
};

void hkbLookAtModifier_setInternalState(Dest* dest, Source* src)
{
    __m128 v = *(__m128*)&src->unk10[0];
    *(__m128*)&dest->unkE0[0] = v;
    dest->unkF0 = src->unk20;
    dest->unkD6 = src->unk24;
}
}   // namespace ns_hkbLookAtModifier_setInternalState

// @f4 0x141fd1b80
namespace ns_hkbLookAtModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbLookAtModifierInternalState_vftable[];

Object* hkbLookAtModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbLookAtModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbLookAtModifierInternalState_ctor_void

// @f4 0x141fd1ba0
namespace ns_hkbLookAtModifierInternalState_operator_new_u_int64 {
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

void hkbLookAtModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbLookAtModifierInternalState_operator_new_u_int64
