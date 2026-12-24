// Functions of Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fca370
namespace ns_hkbComputeDirectionModifier_createInternalState {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    unsigned int m_memSizeAndRefCount;
};

class hkbComputeDirectionModifierInternalState : public hkReferencedObject
{
public:
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    char pad[0x30 - 0x1c];
};

class hkbModifier : public hkReferencedObject
{
public:
    virtual hkReferencedObject* createInternalState();
    char pad[0x60 - 0x10];
};

class hkbComputeDirectionModifier : public hkbModifier
{
public:
    virtual hkReferencedObject* createInternalState();
    char data[0xa0 - 0x60];
};

// src: PC_PDB_2019 0x141fca370
hkReferencedObject* hkbComputeDirectionModifier::createInternalState()
{
    return new hkbComputeDirectionModifierInternalState();
}
}   // namespace ns_hkbComputeDirectionModifier_createInternalState

// @f4 0x141fca3c0
namespace ns_hkbComputeDirectionModifier_getInternalState {
struct Source
{
    uint8_t unknown000[0x70];
    __m128 unknown070;
    uint32_t unknown080;
    uint32_t unknown084;
    uint8_t unknown088[0x9];
    uint8_t unknown091;
};

struct Destination
{
    uint8_t unknown000[0x10];
    __m128 unknown010;
    uint32_t unknown020;
    uint32_t unknown024;
    uint8_t unknown028;
};

void hkbComputeDirectionModifier_getInternalState(const Source* source, Destination* destination)
{
    destination->unknown010 = source->unknown070;
    destination->unknown020 = source->unknown080;
    destination->unknown024 = source->unknown084;
    destination->unknown028 = source->unknown091;
}
}   // namespace ns_hkbComputeDirectionModifier_getInternalState

// @f4 0x141fca3f0
namespace ns_hkbComputeDirectionModifier_setInternalState {
struct Source
{
    uint8_t unk00[0x10];
    uint8_t vec10[0x10];
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;
};

struct Dest
{
    uint8_t unk00[0x70];
    uint8_t vec70[0x10];
    uint32_t unk80;
    uint32_t unk84;
    uint8_t unk88[9];
    uint8_t unk91;
};

void hkbComputeDirectionModifier_setInternalState(Dest* dest, Source* src)
{
    __m128 vec = _mm_load_ps((const float*)&src->vec10[0]);
    _mm_store_ps((float*)&dest->vec70[0], vec);
    dest->unk80 = src->unk20;
    dest->unk84 = src->unk24;
    dest->unk91 = src->unk28;
}
}   // namespace ns_hkbComputeDirectionModifier_setInternalState

// @f4 0x141fca420
namespace ns_hkbComputeDirectionModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbComputeDirectionModifierInternalState_vftable[];

Object* hkbComputeDirectionModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbComputeDirectionModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbComputeDirectionModifierInternalState_ctor_void

// @f4 0x141fca440
namespace ns_hkbComputeDirectionModifierInternalState_operator_new_u_int64 {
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

void hkbComputeDirectionModifierInternalState_operator_new_u_int64(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbComputeDirectionModifierInternalState_operator_new_u_int64
