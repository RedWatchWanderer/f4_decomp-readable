// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4a50
namespace ns_finishLoadedObjecthkbJigglerModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbJigglerModifierInternalState_vftable;

void finishLoadedObjecthkbJigglerModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbJigglerModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbJigglerModifierInternalState

// @f4 0x141de4a70
namespace ns_cleanupLoadedObjecthkbJigglerModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbJigglerModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbJigglerModifierInternalState

// @f4 0x141de4a80
namespace ns_getVtablehkbJigglerModifierInternalState {
extern unsigned char hkbJigglerModifierInternalState_vftable[];

void* getVtablehkbJigglerModifierInternalState()
{
    return hkbJigglerModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbJigglerModifierInternalState

// @f4 0x141de4a90
namespace ns_hkbJigglerModifierInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbJigglerModifierInternalState_vftable[];

Object* hkbJigglerModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbJigglerModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbJigglerModifierInternalState_ctor

// @f4 0x141de4aa0
namespace ns_hkbJigglerModifierInternalState_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbJigglerModifierInternalState_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value2 & 0x3fffffff) * 0x10);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbJigglerModifierInternalState_dtor

// @f4 0x141de4b50
namespace ns_hkbJigglerModifierInternalState_operator_delete {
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

void hkbJigglerModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbJigglerModifierInternalState_operator_delete

// @f4 0x141de4ba0
namespace ns_hkbJigglerModifierInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbJigglerModifierInternalState_dtor(void* self);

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
    hkbJigglerModifierInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbJigglerModifierInternalState_scalar_deleting_dtor

// @f4 0x142afd330
namespace ns_init_hkbJigglerModifierInternalStateClass {
extern unsigned char hkbJigglerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbJigglerModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbJigglerModifierInternalStateClass()
{
    hkClass_ctor(hkbJigglerModifierInternalStateClass, "hkbJigglerModifierInternalState", hkReferencedObjectClass_2, 56, 0, 0, 0, 0, hkbJigglerModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbJigglerModifierInternalStateClass

// @f4 0x142afd3a0
namespace ns_init_hkbJigglerModifierInternalStateTypeInfo {
extern const void* hkbJigglerModifierInternalStateTypeInfo;
extern const void* hkbJigglerModifierInternalStateTypeInfo_m_scopedName;
extern void (*hkbJigglerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbJigglerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbJigglerModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbJigglerModifierInternalStateTypeInfo_m_size;
extern char str_hkbJigglerModifierInternalState[];
extern char str_hkbJigglerModifierInternalState_2[];
void* getVtablehkbJigglerModifierInternalState();
void finishLoadedObjecthkbJigglerModifierInternalState();
void cleanupLoadedObjecthkbJigglerModifierInternalState();

void init_hkbJigglerModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbJigglerModifierInternalState();
	hkbJigglerModifierInternalStateTypeInfo = str_hkbJigglerModifierInternalState;
	hkbJigglerModifierInternalStateTypeInfo_m_scopedName = str_hkbJigglerModifierInternalState_2;
	hkbJigglerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbJigglerModifierInternalState;
	hkbJigglerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbJigglerModifierInternalState;
	hkbJigglerModifierInternalStateTypeInfo_m_vtable = pResult;
	hkbJigglerModifierInternalStateTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hkbJigglerModifierInternalStateTypeInfo
