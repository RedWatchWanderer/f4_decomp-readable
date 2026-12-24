// Functions of Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd3470
namespace ns_hkbMoveCharacterModifier_createInternalState {
// src: PC_PDB_2019 0x141fd3470 hkbMoveCharacterModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbMoveCharacterModifierInternalState {
public:
  virtual ~hkbMoveCharacterModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbMoveCharacterModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbMoveCharacterModifierInternalState* hkbMoveCharacterModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbMoveCharacterModifierInternalState* r = 0;
  if (p) r = new (p) hkbMoveCharacterModifierInternalState();
  return r;
}
}   // namespace ns_hkbMoveCharacterModifier_createInternalState

// @f4 0x141fd34c0
namespace ns_hkbMoveCharacterModifier_getInternalState {
struct Source { unsigned __int64 prefix[14]; unsigned int value; };
struct Destination { unsigned __int64 prefix[2]; unsigned int value; };
void hkbMoveCharacterModifier_getInternalState(const Source* source, Destination* destination) { destination->value = source->value; }
}   // namespace ns_hkbMoveCharacterModifier_getInternalState

// @f4 0x141fd34d0
namespace ns_hkbMoveCharacterModifier_setInternalState {
class hkReferencedObject { public: unsigned __int64 baseData[2]; };
class hkbMoveCharacterModifierInternalState : public hkReferencedObject { public: unsigned int movementState; };
class hkbMoveCharacterModifier { public: unsigned __int64 prefix[13]; unsigned int movementState; virtual void setInternalState(const hkReferencedObject& internalStateIn); };
// src: PC_PDB_2019 0x141fd34d0
void hkbMoveCharacterModifier::setInternalState(const hkReferencedObject& internalStateIn) {
 movementState = static_cast<const hkbMoveCharacterModifierInternalState&>(internalStateIn).movementState;
}
}   // namespace ns_hkbMoveCharacterModifier_setInternalState

// @f4 0x141fd34e0
namespace ns_hkbMoveCharacterModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbMoveCharacterModifierInternalState_vftable[];

Object* hkbMoveCharacterModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbMoveCharacterModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbMoveCharacterModifierInternalState_ctor_void

// @f4 0x141fd3500
namespace ns_hkbMoveCharacterModifierInternalState_operator_new_u_int64 {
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

void hkbMoveCharacterModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbMoveCharacterModifierInternalState_operator_new_u_int64
