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
#include "fields/hkbDockingGenerator.h"

// @f4 0x141fcb430
namespace ns_hkbDockingGenerator_createInternalState {
// src: PC_PDB_2019 0x141fcb430 hkbDockingGeneratorInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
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
void hkbDockingGenerator_getInternalState(int64_t self,int64_t internalStateOut)
{
  *(uint32_t *)(internalStateOut + 0x10) = *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_localTime;
  *(uint32_t *)(internalStateOut + 0x14) = *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_previousLocalTime;
  *(uint32_t *)(internalStateOut + 0x18) = *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_intervalStartLocalTime;
  *(uint32_t *)(internalStateOut + 0x1c) = *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_intervalEndLocalTime;
  return;
}
}   // namespace ns_hkbDockingGenerator_getInternalState

// @f4 0x141fcb4b0
namespace ns_hkbDockingGenerator_setInternalState {
void hkbDockingGenerator_setInternalState(int64_t self,int64_t internalStateIn)
{
  *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_localTime = *(uint32_t *)(internalStateIn + 0x10);
  *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_previousLocalTime = *(uint32_t *)(internalStateIn + 0x14);
  *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_intervalStartLocalTime = *(uint32_t *)(internalStateIn + 0x18);
  *(uint32_t *)&((fields::hkbDockingGenerator *)self)->m_intervalEndLocalTime = *(uint32_t *)(internalStateIn + 0x1c);
  return;
}
}   // namespace ns_hkbDockingGenerator_setInternalState

// @f4 0x141fcb4e0
namespace ns_hkbDockingGeneratorInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbDockingGeneratorInternalState_vftable[];

Object* hkbDockingGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbDockingGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDockingGeneratorInternalState_ctor

// @f4 0x141fcb500
namespace ns_hkbDockingGeneratorInternalState_operator_new {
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
}   // namespace ns_hkbDockingGeneratorInternalState_operator_new
