// Functions of Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb370
namespace ns_hkbDetectCloseToGroundModifier_createInternalState {
// src: PC_PDB_2019 0x141fcb370

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
};

class hkbDetectCloseToGroundModifierInternalState : public hkReferencedObject {
public:
    unsigned char m_pad[0x08];

    static void* operator new(std::size_t size) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(size));
    }

    hkbDetectCloseToGroundModifierInternalState() : hkReferencedObject() {}
    virtual ~hkbDetectCloseToGroundModifierInternalState();
};

class hkbDetectCloseToGroundModifier {
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbDetectCloseToGroundModifier::createInternalState() {
    return new hkbDetectCloseToGroundModifierInternalState();
}
}   // namespace ns_hkbDetectCloseToGroundModifier_createInternalState

// @f4 0x141fcb3c0
namespace ns_hkbDetectCloseToGroundModifier_getInternalState {
// hkbDetectCloseToGroundModifier, virtual slot 17: copies the modifier's
// one-byte setting at +0x78 into the output record's byte at +0x10.
struct hkbDetectCloseToGroundModifierOutput
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void getInternalState(hkbDetectCloseToGroundModifierOutput* out) const;
};

void hkbDetectCloseToGroundModifier::getInternalState(hkbDetectCloseToGroundModifierOutput* out) const
{
    out->value = value;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_getInternalState

// @f4 0x141fcb3d0
namespace ns_hkbDetectCloseToGroundModifier_setInternalState {
// hkbDetectCloseToGroundModifier: loads the modifier's one-byte setting at 0x78 from the record's byte at +0x10.
struct hkbDetectCloseToGroundModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void setInternalState(const hkbDetectCloseToGroundModifierRecord* in);
};

void hkbDetectCloseToGroundModifier::setInternalState(const hkbDetectCloseToGroundModifierRecord* in)
{
    value = in->value;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_setInternalState

// @f4 0x141fcb3e0
namespace ns_hkbDetectCloseToGroundModifierInternalState_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbDetectCloseToGroundModifierInternalState_vftable[];

Object* hkbDetectCloseToGroundModifierInternalState_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbDetectCloseToGroundModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_ctor_void

// @f4 0x141fcb400
namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_new_u_int64 {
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

void hkbDetectCloseToGroundModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_new_u_int64
