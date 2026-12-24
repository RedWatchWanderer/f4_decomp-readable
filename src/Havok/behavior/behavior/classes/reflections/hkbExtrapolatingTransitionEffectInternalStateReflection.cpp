// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de38e0
namespace ns_finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkbExtrapolatingTransitionEffectInternalState_vftable[];

void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkbExtrapolatingTransitionEffectInternalState_vftable);
        hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState

// @f4 0x141de3910
namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState

// @f4 0x141de3920
namespace ns_getVtablehkbExtrapolatingTransitionEffectInternalState {
extern "C" void hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(void* self, int flag);
extern "C" char hkbExtrapolatingTransitionEffectInternalState_vftable;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x10];
    char m_rest[0x160];
};

// src: PC_PDB_2019 0x141de3920
void* getVtablehkbExtrapolatingTransitionEffectInternalState()
{
    hkObj obj;
    obj.m_vtable = &hkbExtrapolatingTransitionEffectInternalState_vftable;
    hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag((char*)&obj + 0x10, 0);
    return obj.m_vtable;
}
}   // namespace ns_getVtablehkbExtrapolatingTransitionEffectInternalState

// @f4 0x141de3980
namespace ns_hkbExtrapolatingTransitionEffectInternalState_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    void* m140; // +0x140
    int m148; // +0x148
    int m14c; // +0x14c
    void* m150; // +0x150
    int m158; // +0x158
    int m15c; // +0x15c
    void* m160; // +0x160
    int m168; // +0x168
    int m16c; // +0x16c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbExtrapolatingTransitionEffectInternalState_dtor(Object* apArg1)
{
    int value = apArg1->m16c;
    apArg1->m168 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m160, (value & 0x3fffffff) * 4);
    }
    apArg1->m160 = 0;
    apArg1->m16c = 0x80000000;
    int value3 = (&apArg1->m15c)[0];
    apArg1->m158 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m150, ((value3 & 0x3fffffff) + (value3 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m150 = 0;
    (&apArg1->m15c)[0] = 0x80000000;
    int value5 = apArg1->m14c;
    apArg1->m148 = 0;
    if (value5 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m140, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m140 = 0;
    (&apArg1->m14c)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_dtor

// @f4 0x141de3a90
namespace ns_hkbExtrapolatingTransitionEffectInternalState_operator_delete {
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

void hkbExtrapolatingTransitionEffectInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_operator_delete

// @f4 0x141de3ae0
namespace ns_hkbExtrapolatingTransitionEffectInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbExtrapolatingTransitionEffectInternalState_dtor(void* self);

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
    hkbExtrapolatingTransitionEffectInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_scalar_deleting_dtor

// @f4 0x142afc310
namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateClass {
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbExtrapolatingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectInternalStateClass, "hkbExtrapolatingTransitionEffectInternalState", hkReferencedObjectClass_2, 384, 0, 0, 0, 0, hkbExtrapolatingTransitionEffectInternalStateClass_Members, 11, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateClass

// @f4 0x142afc380
namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo {
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo;
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbExtrapolatingTransitionEffectInternalState();
void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void* apObject);

void init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffectInternalState();
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo = "hkbExtrapolatingTransitionEffectInternalState";
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbExtrapolatingTransitionEffectInternalState";
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_size = 0x180;
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo
