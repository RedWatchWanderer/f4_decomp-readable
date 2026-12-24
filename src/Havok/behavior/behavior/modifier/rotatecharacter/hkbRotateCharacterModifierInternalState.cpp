// Functions of Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd35a0
namespace ns_hkbRotateCharacterModifier_createInternalState {
// src: PC_PDB_2019 0x141fd35a0 hkbRotateCharacterModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbRotateCharacterModifierInternalState {
public:
  virtual ~hkbRotateCharacterModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbRotateCharacterModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbRotateCharacterModifierInternalState* hkbRotateCharacterModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbRotateCharacterModifierInternalState* r = 0;
  if (p) r = new (p) hkbRotateCharacterModifierInternalState();
  return r;
}
}   // namespace ns_hkbRotateCharacterModifier_createInternalState

// @f4 0x141fd35f0
namespace ns_hkbRotateCharacterModifier_getInternalState {
struct hkbRotateCharacterModifier {
    uint8_t pad_00[0x70];
    uint32_t field_70;
};

struct RotateCharacterState {
    uint8_t pad_00[0x10];
    uint32_t field_10;
};

void hkbRotateCharacterModifier_getInternalState(const hkbRotateCharacterModifier* self, RotateCharacterState* out) {
    out->field_10 = self->field_70;
}
}   // namespace ns_hkbRotateCharacterModifier_getInternalState

// @f4 0x141fd3600
namespace ns_hkbRotateCharacterModifier_setInternalState {
// src: PC_PDB_2019 0x141fd3600

class hkReferencedObject
{
public:
    void* vfptr;
    unsigned int m_memSizeAndRefCount;
    unsigned int unk0C;
};

class hkbRotateCharacterModifierInternalState : public hkReferencedObject
{
public:
    float m_angle;
};

class hkbRotateCharacterModifier
{
public:
    virtual void setInternalState(hkReferencedObject const& internalStateIn);

    unsigned __int64 unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68;
    float m_angle;
};

void hkbRotateCharacterModifier::setInternalState(hkReferencedObject const& internalStateIn)
{
    hkbRotateCharacterModifierInternalState const& state =
        static_cast<hkbRotateCharacterModifierInternalState const&>(internalStateIn);
    m_angle = state.m_angle;
}
}   // namespace ns_hkbRotateCharacterModifier_setInternalState

// @f4 0x141fd3610
namespace ns_hkbRotateCharacterModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbRotateCharacterModifierInternalState_vftable[];

Object* hkbRotateCharacterModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbRotateCharacterModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_ctor_void

// @f4 0x141fd3630
namespace ns_hkbRotateCharacterModifierInternalState_operator_new_u_int64 {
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

void hkbRotateCharacterModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_operator_new_u_int64
