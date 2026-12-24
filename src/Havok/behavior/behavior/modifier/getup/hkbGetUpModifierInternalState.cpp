// Functions of Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcbe60
namespace ns_hkbGetUpModifier_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return threadMemory->m_allocator->allocate(numBytes);
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbGetUpModifierInternalState : public hkReferencedObject
{
public:
    hkbGetUpModifierInternalState()
    {
    }

    unsigned char m_padding10_20[0x20 - 0x10];
};

class hkbGetUpModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcbe60
hkReferencedObject* hkbGetUpModifier::createInternalState()
{
    hkbGetUpModifierInternalState* state = new hkbGetUpModifierInternalState();
    return state;
}
}   // namespace ns_hkbGetUpModifier_createInternalState

// @f4 0x141fcbeb0
namespace ns_hkbGetUpModifier_getInternalState {
void hkbGetUpModifier_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0x80);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0x84);
  *(uint8_t *)(argument2 + 0x18) = *(uint8_t *)(argument1 + 0x88);
  return;
}
}   // namespace ns_hkbGetUpModifier_getInternalState

// @f4 0x141fcbee0
namespace ns_hkbGetUpModifier_setInternalState {
void hkbGetUpModifier_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x14);
  *(uint8_t *)(argument1 + 0x88) = *(uint8_t *)(argument2 + 0x18);
  return;
}
}   // namespace ns_hkbGetUpModifier_setInternalState

// @f4 0x141fcbf00
namespace ns_hkbGetUpModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbGetUpModifierInternalState_vftable[];

Object* hkbGetUpModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbGetUpModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGetUpModifierInternalState_ctor_void

// @f4 0x141fcbf20
namespace ns_hkbGetUpModifierInternalState_operator_new_u_int64 {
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

void hkbGetUpModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbGetUpModifierInternalState_operator_new_u_int64
