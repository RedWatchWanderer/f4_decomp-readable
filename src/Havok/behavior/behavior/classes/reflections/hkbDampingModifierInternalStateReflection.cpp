// Functions of Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1720
namespace ns_finishLoadedObjecthkbDampingModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbDampingModifierInternalState_vftable;

void finishLoadedObjecthkbDampingModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbDampingModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbDampingModifierInternalState

// @f4 0x141de1740
namespace ns_cleanupLoadedObjecthkbDampingModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDampingModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDampingModifierInternalState

// @f4 0x141de1750
namespace ns_getVtablehkbDampingModifierInternalState {
extern unsigned char hkbDampingModifierInternalState_vftable[];

void* getVtablehkbDampingModifierInternalState()
{
    return hkbDampingModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbDampingModifierInternalState

// @f4 0x141de1760
namespace ns_hkbDampingModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbDampingModifierInternalState_vftable[];

Object* hkbDampingModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbDampingModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDampingModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1770
namespace ns_hkbDampingModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbDampingModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDampingModifierInternalState_dtor

// @f4 0x141de1780
namespace ns_hkbDampingModifierInternalState_operator_new_hkbDampingModifierInternalStateReflectio {
class hkbDampingModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDampingModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbDampingModifierInternalState_operator_new_hkbDampingModifierInternalStateReflectio

// @f4 0x141de1790
namespace ns_hkbDampingModifierInternalState_operator_delete {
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

void hkbDampingModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDampingModifierInternalState_operator_delete

// @f4 0x141de17e0
namespace ns_hkbDampingModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbDampingModifierInternalState_scalar_deleting_dtor

// @f4 0x142afb0b0
namespace ns_init_hkbDampingModifierInternalStateClass {
extern unsigned char hkbDampingModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbDampingModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDampingModifierInternalStateClass()
{
    hkClass_ctor(hkbDampingModifierInternalStateClass, "hkbDampingModifierInternalState", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbDampingModifierInternalStateClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbDampingModifierInternalStateClass

// @f4 0x142afb120
namespace ns_init_hkbDampingModifierInternalStateTypeInfo {
extern const void* hkbDampingModifierInternalStateTypeInfo;
extern const void* hkbDampingModifierInternalStateTypeInfo_m_scopedName;
extern void (*hkbDampingModifierInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbDampingModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbDampingModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbDampingModifierInternalStateTypeInfo_m_size;
extern char str_hkbDampingModifierInternalState[];
extern char str_hkbDampingModifierInternalState_2[];
void* getVtablehkbDampingModifierInternalState();
void finishLoadedObjecthkbDampingModifierInternalState();
void cleanupLoadedObjecthkbDampingModifierInternalState();

void init_hkbDampingModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbDampingModifierInternalState();
	hkbDampingModifierInternalStateTypeInfo = str_hkbDampingModifierInternalState;
	hkbDampingModifierInternalStateTypeInfo_m_scopedName = str_hkbDampingModifierInternalState_2;
	hkbDampingModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDampingModifierInternalState;
	hkbDampingModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDampingModifierInternalState;
	hkbDampingModifierInternalStateTypeInfo_m_vtable = pResult;
	hkbDampingModifierInternalStateTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbDampingModifierInternalStateTypeInfo
