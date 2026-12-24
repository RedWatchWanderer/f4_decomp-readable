// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb430
namespace ns_hkbDockingGenerator_createInternalState {
// src: PC_PDB_2019 0x141fcb430 hkbDockingGeneratorInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbDockingGeneratorInternalState {
public:
  virtual ~hkbDockingGeneratorInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbDockingGeneratorInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbDockingGeneratorInternalState* hkbDockingGenerator_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbDockingGeneratorInternalState* r = 0;
  if (p) r = new (p) hkbDockingGeneratorInternalState();
  return r;
}
}   // namespace ns_hkbDockingGenerator_createInternalState

// @f4 0x141fcb480
namespace ns_hkbDockingGenerator_getInternalState {
void hkbDockingGenerator_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 200);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0xcc);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0xd0);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 0xd4);
  return;
}
}   // namespace ns_hkbDockingGenerator_getInternalState

// @f4 0x141fcb4b0
namespace ns_hkbDockingGenerator_setInternalState {
void hkbDockingGenerator_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 0xd4) = *(uint32_t *)(argument2 + 0x1c);
  return;
}
}   // namespace ns_hkbDockingGenerator_setInternalState

// @f4 0x141fcb4e0
namespace ns_hkbDockingGeneratorInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbDockingGeneratorInternalState_vftable[];

Object* hkbDockingGeneratorInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbDockingGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDockingGeneratorInternalState_ctor_void

// @f4 0x141fcb500
namespace ns_hkbDockingGeneratorInternalState_operator_new_u_int64 {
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

void hkbDockingGeneratorInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbDockingGeneratorInternalState_operator_new_u_int64
