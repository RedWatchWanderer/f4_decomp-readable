// Functions of Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6210
namespace ns_finishLoadedObjecthkbRotateCharacterModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbRotateCharacterModifierInternalState_vftable;

void finishLoadedObjecthkbRotateCharacterModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbRotateCharacterModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbRotateCharacterModifierInternalState

// @f4 0x141de6230
namespace ns_cleanupLoadedObjecthkbRotateCharacterModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRotateCharacterModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRotateCharacterModifierInternalState

// @f4 0x141de6240
namespace ns_getVtablehkbRotateCharacterModifierInternalState {
extern unsigned char hkbRotateCharacterModifierInternalState_vftable[];

void* getVtablehkbRotateCharacterModifierInternalState()
{
    return hkbRotateCharacterModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbRotateCharacterModifierInternalState

// @f4 0x141de6250
namespace ns_hkbRotateCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbRotateCharacterModifierInternalState_vftable[];

Object* hkbRotateCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbRotateCharacterModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de6260
namespace ns_hkbRotateCharacterModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbRotateCharacterModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_dtor

// @f4 0x141de6270
namespace ns_hkbRotateCharacterModifierInternalState_operator_new_hkbRotateCharacterModifierInternalStateR {
class hkbRotateCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRotateCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_operator_new_hkbRotateCharacterModifierInternalStateR

// @f4 0x141de6280
namespace ns_hkbRotateCharacterModifierInternalState_operator_delete {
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

void hkbRotateCharacterModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_operator_delete

// @f4 0x141de62d0
namespace ns_hkbRotateCharacterModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbRotateCharacterModifierInternalState_scalar_deleting_dtor

// @f4 0x142afebf0
namespace ns_init_hkbRotateCharacterModifierInternalStateClass {
extern unsigned char hkbRotateCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbRotateCharacterModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRotateCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbRotateCharacterModifierInternalStateClass, "hkbRotateCharacterModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbRotateCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRotateCharacterModifierInternalStateClass

// @f4 0x142afec60
namespace ns_init_hkbRotateCharacterModifierInternalStateTypeInfo {
extern const char* hkbRotateCharacterModifierInternalStateTypeInfo;
extern const char* hkbRotateCharacterModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbRotateCharacterModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbRotateCharacterModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbRotateCharacterModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbRotateCharacterModifierInternalStateTypeInfo_m_size;
void* getVtablehkbRotateCharacterModifierInternalState();
void finishLoadedObjecthkbRotateCharacterModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbRotateCharacterModifierInternalState(void* apObject);

void init_hkbRotateCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbRotateCharacterModifierInternalState();
	hkbRotateCharacterModifierInternalStateTypeInfo = "hkbRotateCharacterModifierInternalState";
	hkbRotateCharacterModifierInternalStateTypeInfo_m_scopedName = "!hkbRotateCharacterModifierInternalState";
	hkbRotateCharacterModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRotateCharacterModifierInternalState;
	hkbRotateCharacterModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRotateCharacterModifierInternalState;
	hkbRotateCharacterModifierInternalStateTypeInfo_m_vtable = pType;
	hkbRotateCharacterModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbRotateCharacterModifierInternalStateTypeInfo
