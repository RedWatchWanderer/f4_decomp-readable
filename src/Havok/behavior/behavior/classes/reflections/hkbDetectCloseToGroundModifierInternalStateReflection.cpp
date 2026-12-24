// Functions of Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1a60
namespace ns_finishLoadedObjecthkbDetectCloseToGroundModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbDetectCloseToGroundModifierInternalState_vftable;

void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbDetectCloseToGroundModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbDetectCloseToGroundModifierInternalState

// @f4 0x141de1a80
namespace ns_cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState

// @f4 0x141de1a90
namespace ns_getVtablehkbDetectCloseToGroundModifierInternalState {
extern unsigned char hkbDetectCloseToGroundModifierInternalState_vftable[];

void* getVtablehkbDetectCloseToGroundModifierInternalState()
{
    return hkbDetectCloseToGroundModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbDetectCloseToGroundModifierInternalState

// @f4 0x141de1aa0
namespace ns_hkbDetectCloseToGroundModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbDetectCloseToGroundModifierInternalState_vftable[];

Object* hkbDetectCloseToGroundModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbDetectCloseToGroundModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1ab0
namespace ns_hkbDetectCloseToGroundModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbDetectCloseToGroundModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_dtor

// @f4 0x141de1ac0
namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_new_u_int64_void {
class hkbDetectCloseToGroundModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDetectCloseToGroundModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_new_u_int64_void

// @f4 0x141de1ad0
namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_delete {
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

void hkbDetectCloseToGroundModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_delete

// @f4 0x141de1b20
namespace ns_hkbDetectCloseToGroundModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_scalar_deleting_dtor

// @f4 0x142afb3f0
namespace ns_init_hkbDetectCloseToGroundModifierInternalStateClass {
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDetectCloseToGroundModifierInternalStateClass()
{
    hkClass_ctor(hkbDetectCloseToGroundModifierInternalStateClass, "hkbDetectCloseToGroundModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbDetectCloseToGroundModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbDetectCloseToGroundModifierInternalStateClass

// @f4 0x142afb460
namespace ns_init_hkbDetectCloseToGroundModifierInternalStateTypeInfo {
extern const char* hkbDetectCloseToGroundModifierInternalStateTypeInfo;
extern const char* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_size;
void* getVtablehkbDetectCloseToGroundModifierInternalState();
void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState(void* apObject);

void init_hkbDetectCloseToGroundModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDetectCloseToGroundModifierInternalState();
	hkbDetectCloseToGroundModifierInternalStateTypeInfo = "hkbDetectCloseToGroundModifierInternalState";
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_scopedName = "!hkbDetectCloseToGroundModifierInternalState";
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDetectCloseToGroundModifierInternalState;
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState;
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_vtable = pType;
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbDetectCloseToGroundModifierInternalStateTypeInfo
