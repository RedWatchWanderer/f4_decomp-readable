// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1580
namespace ns_finishLoadedObjecthkbComputeRotationToTargetModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbComputeRotationToTargetModifierInternalState_vftable;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbComputeRotationToTargetModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbComputeRotationToTargetModifierInternalState

// @f4 0x141de15a0
namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState

// @f4 0x141de15b0
namespace ns_getVtablehkbComputeRotationToTargetModifierInternalState {
extern unsigned char hkbComputeRotationToTargetModifierInternalState_vftable[];

void* getVtablehkbComputeRotationToTargetModifierInternalState()
{
    return hkbComputeRotationToTargetModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbComputeRotationToTargetModifierInternalState

// @f4 0x141de15c0
namespace ns_hkbComputeRotationToTargetModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbComputeRotationToTargetModifierInternalState_vftable[];

Object* hkbComputeRotationToTargetModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbComputeRotationToTargetModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de15d0
namespace ns_hkbComputeRotationToTargetModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbComputeRotationToTargetModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_dtor

// @f4 0x141de15e0
namespace ns_hkbComputeRotationToTargetModifierInternalState_operator_new_u_int64_void {
// src: PC_PDB_2019 0x141de15e0  static void* hkbComputeRotationToTargetModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeRotationToTargetModifierInternalState_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_operator_new_u_int64_void

// @f4 0x141de15f0
namespace ns_hkbComputeRotationToTargetModifierInternalState_operator_delete {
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

void hkbComputeRotationToTargetModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_operator_delete

// @f4 0x141de1640
namespace ns_hkbComputeRotationToTargetModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_scalar_deleting_dtor

// @f4 0x142afaf10
namespace ns_init_hkbComputeRotationToTargetModifierInternalStateClass {
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierInternalStateClass, "hkbComputeRotationToTargetModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbComputeRotationToTargetModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbComputeRotationToTargetModifierInternalStateClass

// @f4 0x142afaf80
namespace ns_init_hkbComputeRotationToTargetModifierInternalStateTypeInfo {
struct ReflectionType
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupObject)(void* object);
    const void* vtable;
    size_t size;
};

extern ReflectionType hkbComputeRotationToTargetModifierInternalStateTypeInfo;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState(void* object, int32_t finishing);
void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState(void* object);
const void* getVtablehkbComputeRotationToTargetModifierInternalState();

void init_hkbComputeRotationToTargetModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbComputeRotationToTargetModifierInternalState();
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.name = "hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.scopedName = "!hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbComputeRotationToTargetModifierInternalState;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.cleanupObject = cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.vtable = vtable;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.size = 32;
}
}   // namespace ns_init_hkbComputeRotationToTargetModifierInternalStateTypeInfo
