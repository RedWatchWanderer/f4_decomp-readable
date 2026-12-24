// Functions of Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4430
namespace ns_finishLoadedObjecthkbGetWorldFromModelModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbGetWorldFromModelModifierInternalState_vftable;

void finishLoadedObjecthkbGetWorldFromModelModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbGetWorldFromModelModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbGetWorldFromModelModifierInternalState

// @f4 0x141de4450
namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState

// @f4 0x141de4460
namespace ns_getVtablehkbGetWorldFromModelModifierInternalState {
extern unsigned char hkbGetWorldFromModelModifierInternalState_vftable[];

void* getVtablehkbGetWorldFromModelModifierInternalState()
{
    return hkbGetWorldFromModelModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbGetWorldFromModelModifierInternalState

// @f4 0x141de4470
namespace ns_hkbGetWorldFromModelModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbGetWorldFromModelModifierInternalState_vftable[];

Object* hkbGetWorldFromModelModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbGetWorldFromModelModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de4480
namespace ns_hkbGetWorldFromModelModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbGetWorldFromModelModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_dtor

// @f4 0x141de4490
namespace ns_hkbGetWorldFromModelModifierInternalState_operator_new {
class hkbGetWorldFromModelModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetWorldFromModelModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_operator_new

// @f4 0x141de44a0
namespace ns_hkbGetWorldFromModelModifierInternalState_operator_delete {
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

void hkbGetWorldFromModelModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_operator_delete

// @f4 0x141de44f0
namespace ns_hkbGetWorldFromModelModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_scalar_deleting_dtor

// @f4 0x142afcd40
namespace ns_init_hkbGetWorldFromModelModifierInternalStateClass {
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGetWorldFromModelModifierInternalStateClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierInternalStateClass, "hkbGetWorldFromModelModifierInternalState", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbGetWorldFromModelModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGetWorldFromModelModifierInternalStateClass

// @f4 0x142afcdb0
namespace ns_init_hkbGetWorldFromModelModifierInternalStateTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo;
void finishLoadedObjecthkbGetWorldFromModelModifierInternalState(void* object, int32_t finishing);
void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState(void* object);
const void* getVtablehkbGetWorldFromModelModifierInternalState();

void init_hkbGetWorldFromModelModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbGetWorldFromModelModifierInternalState();
    hkbGetWorldFromModelModifierInternalStateTypeInfo.name = "hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo.signature = "!hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbGetWorldFromModelModifierInternalState;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.vtable = vtable;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.objectSize = 0x30;
}
}   // namespace ns_init_hkbGetWorldFromModelModifierInternalStateTypeInfo
