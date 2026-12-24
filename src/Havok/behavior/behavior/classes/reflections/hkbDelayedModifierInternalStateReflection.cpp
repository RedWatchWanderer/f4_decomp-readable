// Functions of Havok/behavior/behavior/classes/reflections/hkbDelayedModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de18c0
namespace ns_finishLoadedObjecthkbDelayedModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbDelayedModifierInternalState_vftable;

void finishLoadedObjecthkbDelayedModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbDelayedModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbDelayedModifierInternalState

// @f4 0x141de18e0
namespace ns_cleanupLoadedObjecthkbDelayedModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDelayedModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDelayedModifierInternalState

// @f4 0x141de18f0
namespace ns_getVtablehkbDelayedModifierInternalState {
extern unsigned char hkbDelayedModifierInternalState_vftable[];

void* getVtablehkbDelayedModifierInternalState()
{
    return hkbDelayedModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbDelayedModifierInternalState

// @f4 0x141de1900
namespace ns_hkbDelayedModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbDelayedModifierInternalState_vftable[];

Object* hkbDelayedModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbDelayedModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDelayedModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1910
namespace ns_hkbDelayedModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbDelayedModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDelayedModifierInternalState_dtor

// @f4 0x141de1920
namespace ns_hkbDelayedModifierInternalState_operator_new_hkbDelayedModifierInternalStateReflectio {
class hkbDelayedModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDelayedModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbDelayedModifierInternalState_operator_new_hkbDelayedModifierInternalStateReflectio

// @f4 0x141de1930
namespace ns_hkbDelayedModifierInternalState_operator_delete {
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

void hkbDelayedModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDelayedModifierInternalState_operator_delete

// @f4 0x141de1980
namespace ns_hkbDelayedModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbDelayedModifierInternalState_scalar_deleting_dtor

// @f4 0x142afb250
namespace ns_init_hkbDelayedModifierInternalStateClass {
extern unsigned char hkbDelayedModifierInternalStateClass_Members[];
extern unsigned char hkbDelayedModifierInternalStateClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDelayedModifierInternalStateClass()
{
    hkClass_ctor(hkbDelayedModifierInternalStateClass, "hkbDelayedModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbDelayedModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbDelayedModifierInternalStateClass

// @f4 0x142afb2c0
namespace ns_init_hkbDelayedModifierInternalStateTypeInfo {
extern const char* hkbDelayedModifierInternalStateTypeInfo;
extern const char* hkbDelayedModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbDelayedModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbDelayedModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbDelayedModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbDelayedModifierInternalStateTypeInfo_m_size;
void* getVtablehkbDelayedModifierInternalState();
void finishLoadedObjecthkbDelayedModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbDelayedModifierInternalState(void* apObject);

void init_hkbDelayedModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDelayedModifierInternalState();
	hkbDelayedModifierInternalStateTypeInfo = "hkbDelayedModifierInternalState";
	hkbDelayedModifierInternalStateTypeInfo_m_scopedName = "!hkbDelayedModifierInternalState";
	hkbDelayedModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDelayedModifierInternalState;
	hkbDelayedModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDelayedModifierInternalState;
	hkbDelayedModifierInternalStateTypeInfo_m_vtable = pType;
	hkbDelayedModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbDelayedModifierInternalStateTypeInfo
