// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de13e0
namespace ns_finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbComputeRotationFromAxisAngleModifierInternalState_vftable;

void finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbComputeRotationFromAxisAngleModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState

// @f4 0x141de1400
namespace ns_cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState

// @f4 0x141de1410
namespace ns_getVtablehkbComputeRotationFromAxisAngleModifierInternalState {
extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalState_vftable[];

void* getVtablehkbComputeRotationFromAxisAngleModifierInternalState()
{
    return hkbComputeRotationFromAxisAngleModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbComputeRotationFromAxisAngleModifierInternalState

// @f4 0x141de1420
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalState_vftable[];

Object* hkbComputeRotationFromAxisAngleModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbComputeRotationFromAxisAngleModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1430
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbComputeRotationFromAxisAngleModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_dtor

// @f4 0x141de1440
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_operator_new_u_int64_void {
// src: PC_PDB_2019 0x141de1440  static void* hkbComputeRotationFromAxisAngleModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeRotationFromAxisAngleModifierInternalState_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_operator_new_u_int64_void

// @f4 0x141de1450
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_operator_delete {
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

void hkbComputeRotationFromAxisAngleModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_operator_delete

// @f4 0x141de14a0
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_scalar_deleting_dtor

// @f4 0x142afad70
namespace ns_init_hkbComputeRotationFromAxisAngleModifierInternalStateClass {
extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeRotationFromAxisAngleModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeRotationFromAxisAngleModifierInternalStateClass, "hkbComputeRotationFromAxisAngleModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbComputeRotationFromAxisAngleModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbComputeRotationFromAxisAngleModifierInternalStateClass

// @f4 0x142afade0
namespace ns_init_hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo {
extern const char* hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo;
extern const char* hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_size;
void* getVtablehkbComputeRotationFromAxisAngleModifierInternalState();
void finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState(void* apObject);

void init_hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbComputeRotationFromAxisAngleModifierInternalState();
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo = "hkbComputeRotationFromAxisAngleModifierInternalState";
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_scopedName = "!hkbComputeRotationFromAxisAngleModifierInternalState";
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState;
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState;
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_vtable = pType;
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo
