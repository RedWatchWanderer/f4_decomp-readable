// Functions of Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1c00
namespace ns_finishLoadedObjecthkbDockingGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbDockingGeneratorInternalState_vftable;

void finishLoadedObjecthkbDockingGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbDockingGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbDockingGeneratorInternalState

// @f4 0x141de1c20
namespace ns_cleanupLoadedObjecthkbDockingGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDockingGeneratorInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDockingGeneratorInternalState

// @f4 0x141de1c30
namespace ns_getVtablehkbDockingGeneratorInternalState {
extern unsigned char hkbDockingGeneratorInternalState_vftable[];

void* getVtablehkbDockingGeneratorInternalState()
{
    return hkbDockingGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbDockingGeneratorInternalState

// @f4 0x141de1c40
namespace ns_hkbDockingGeneratorInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbDockingGeneratorInternalState_vftable[];

Object* hkbDockingGeneratorInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbDockingGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDockingGeneratorInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1c50
namespace ns_hkbDockingGeneratorInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbDockingGeneratorInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDockingGeneratorInternalState_dtor

// @f4 0x141de1c60
namespace ns_hkbDockingGeneratorInternalState_operator_new_hkbDockingGeneratorInternalStateReflecti {
class hkbDockingGeneratorInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDockingGeneratorInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbDockingGeneratorInternalState_operator_new_hkbDockingGeneratorInternalStateReflecti

// @f4 0x141de1c70
namespace ns_hkbDockingGeneratorInternalState_operator_delete {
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

void hkbDockingGeneratorInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDockingGeneratorInternalState_operator_delete

// @f4 0x141de1cc0
namespace ns_hkbDockingGeneratorInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbDockingGeneratorInternalState_scalar_deleting_dtor

// @f4 0x142afb5c0
namespace ns_init_hkbDockingGeneratorInternalStateClass {
extern "C" {
extern char hkbDockingGeneratorInternalStateClass_Members;
extern char hkReferencedObjectClass_2;
extern char hkbDockingGeneratorInternalStateClass;

// Registers a Havok behavior type descriptor in the behavior type table.
void* hkClass_ctor(void* table, const char* name, const void* typeInfo, int size,
                    const void* reserved, int flags, const void* unused1, int unused2,
                    const void* extra, int category, const void* unused3, const void* unused4,
                    int unused5, int unused6);
}

// Registers the hkbDockingGeneratorInternalState type descriptor.
// src: STRING "hkbDockingGeneratorInternalState"
void registerHkbDockingGeneratorInternalState()
{
    hkClass_ctor(&hkbDockingGeneratorInternalStateClass, "hkbDockingGeneratorInternalState", &hkReferencedObjectClass_2, 0x20,
                  nullptr, 0, nullptr, 0, &hkbDockingGeneratorInternalStateClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkbDockingGeneratorInternalStateClass

// @f4 0x142afb630
namespace ns_init_hkbDockingGeneratorInternalStateTypeInfo {
extern const char* hkbDockingGeneratorInternalStateTypeInfo;
extern const char* hkbDockingGeneratorInternalStateTypeInfo_m_scopedName;
extern void* hkbDockingGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbDockingGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbDockingGeneratorInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbDockingGeneratorInternalStateTypeInfo_m_size;
void* getVtablehkbDockingGeneratorInternalState();
void finishLoadedObjecthkbDockingGeneratorInternalState(void* apObject);
void cleanupLoadedObjecthkbDockingGeneratorInternalState(void* apObject);

void init_hkbDockingGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbDockingGeneratorInternalState();
	hkbDockingGeneratorInternalStateTypeInfo = "hkbDockingGeneratorInternalState";
	hkbDockingGeneratorInternalStateTypeInfo_m_scopedName = "!hkbDockingGeneratorInternalState";
	hkbDockingGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDockingGeneratorInternalState;
	hkbDockingGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDockingGeneratorInternalState;
	hkbDockingGeneratorInternalStateTypeInfo_m_vtable = pType;
	hkbDockingGeneratorInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbDockingGeneratorInternalStateTypeInfo
