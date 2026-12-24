// Functions of Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141de2750
namespace ns_finishLoadedObjecthkbEventDrivenModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEventDrivenModifierInternalState_vftable;

void finishLoadedObjecthkbEventDrivenModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventDrivenModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventDrivenModifierInternalState

// @f4 0x141de2770
namespace ns_cleanupLoadedObjecthkbEventDrivenModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventDrivenModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventDrivenModifierInternalState

// @f4 0x141de2780
namespace ns_getVtablehkbEventDrivenModifierInternalState {
extern unsigned char hkbEventDrivenModifierInternalState_vftable[];

void* getVtablehkbEventDrivenModifierInternalState()
{
    return hkbEventDrivenModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbEventDrivenModifierInternalState

// @f4 0x141de2790
namespace ns_hkbEventDrivenModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbEventDrivenModifierInternalState_vftable[];

Object* hkbEventDrivenModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbEventDrivenModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de27a0
namespace ns_hkbEventDrivenModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbEventDrivenModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_dtor

// @f4 0x141de27b0
namespace ns_hkbEventDrivenModifierInternalState_operator_new_u_int64_void {
class hkbEventDrivenModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbEventDrivenModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_operator_new_u_int64_void

// @f4 0x141de27c0
namespace ns_hkbEventDrivenModifierInternalState_operator_delete {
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

void hkbEventDrivenModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEventDrivenModifierInternalState_operator_delete

// @f4 0x141de2810
namespace ns_hkbEventDrivenModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_scalar_deleting_dtor
