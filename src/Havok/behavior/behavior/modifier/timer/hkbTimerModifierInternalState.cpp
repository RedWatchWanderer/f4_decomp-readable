// Functions of Havok/behavior/behavior/modifier/timer/hkbTimerModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd43d0
namespace ns_hkbTimerModifier_createInternalState {
// src: PC_PDB_2019 0x141fd43d0 hkbTimerModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbTimerModifierInternalState {
public:
  virtual ~hkbTimerModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbTimerModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbTimerModifierInternalState* hkbTimerModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbTimerModifierInternalState* r = 0;
  if (p) r = new (p) hkbTimerModifierInternalState();
  return r;
}
}   // namespace ns_hkbTimerModifier_createInternalState

// @f4 0x141fd4420
namespace ns_hkbTimerModifier_getInternalState {
// hkbTimerModifier virtual function slot 17. Copies a 32-bit field to the event output.
struct OutputEvent {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int value;
};

struct TimerModifier {
    int unk00[28];
    int unk70;
};

void hkbTimerModifier_getInternalState(TimerModifier* self, OutputEvent* out) {
    out->value = self->unk70;
}
}   // namespace ns_hkbTimerModifier_getInternalState

// @f4 0x141fd4430
namespace ns_hkbTimerModifier_setInternalState {
// hkbTimerModifier::setInternalState(hkReferencedObject const& internalStateIn)
// Copies the elapsed-time field from the internal state object into the modifier.
// src: PC_PDB_2019 0x141fd4430
void hkbTimerModifier_setInternalState(void* this_ptr, const void* internalStateIn)
{
    *(int32_t*)((char*)this_ptr + 0x70) = *(const int32_t*)((const char*)internalStateIn + 0x10);
}
}   // namespace ns_hkbTimerModifier_setInternalState

// @f4 0x141fd4440
namespace ns_hkbTimerModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbTimerModifierInternalState_vftable[];

Object* hkbTimerModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbTimerModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbTimerModifierInternalState_ctor_void

// @f4 0x141fd4460
namespace ns_hkbTimerModifierInternalState_operator_new_u_int64 {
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

void hkbTimerModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbTimerModifierInternalState_operator_new_u_int64
