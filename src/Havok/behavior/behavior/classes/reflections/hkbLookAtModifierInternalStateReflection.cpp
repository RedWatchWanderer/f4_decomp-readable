// Functions of Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de51c0
namespace ns_finishLoadedObjecthkbLookAtModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbLookAtModifierInternalState_vftable;

void finishLoadedObjecthkbLookAtModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbLookAtModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbLookAtModifierInternalState

// @f4 0x141de51e0
namespace ns_cleanupLoadedObjecthkbLookAtModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLookAtModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLookAtModifierInternalState

// @f4 0x141de51f0
namespace ns_getVtablehkbLookAtModifierInternalState {
extern unsigned char hkbLookAtModifierInternalState_vftable[];

void* getVtablehkbLookAtModifierInternalState()
{
    return hkbLookAtModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbLookAtModifierInternalState

// @f4 0x141de5200
namespace ns_hkbLookAtModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbLookAtModifierInternalState_vftable[];

Object* hkbLookAtModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbLookAtModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbLookAtModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de5210
namespace ns_hkbLookAtModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbLookAtModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbLookAtModifierInternalState_dtor

// @f4 0x141de5220
namespace ns_hkbLookAtModifierInternalState_operator_new_hkbLookAtModifierInternalStateReflection {
class hkbLookAtModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbLookAtModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbLookAtModifierInternalState_operator_new_hkbLookAtModifierInternalStateReflection

// @f4 0x141de5230
namespace ns_hkbLookAtModifierInternalState_operator_delete {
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

void hkbLookAtModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbLookAtModifierInternalState_operator_delete

// @f4 0x141de5280
namespace ns_hkbLookAtModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbLookAtModifierInternalState_scalar_deleting_dtor

// @f4 0x142afd920
namespace ns_init_hkbLookAtModifierInternalStateClass {
extern unsigned char hkbLookAtModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbLookAtModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLookAtModifierInternalStateClass()
{
    hkClass_ctor(hkbLookAtModifierInternalStateClass, "hkbLookAtModifierInternalState", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbLookAtModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbLookAtModifierInternalStateClass

// @f4 0x142afd990
namespace ns_init_hkbLookAtModifierInternalStateTypeInfo {
// src: modding community (Havok hkTypeInfo)
struct LocalHkTypeInfo
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern LocalHkTypeInfo hkbLookAtModifierInternalStateTypeInfo;

const void* getVtablehkbLookAtModifierInternalState(); // the class's vtable
void        finishLoadedObjecthkbLookAtModifierInternalState(); // finishes a loaded object
void        cleanupLoadedObjecthkbLookAtModifierInternalState(); // cleans up a loaded object

// Static initialiser: the type info of hkbLookAtModifierInternalState.
void init_hkbLookAtModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbLookAtModifierInternalState();
    hkbLookAtModifierInternalStateTypeInfo.typeName = "hkbLookAtModifierInternalState";
    hkbLookAtModifierInternalStateTypeInfo.scopedName = "!hkbLookAtModifierInternalState";
    hkbLookAtModifierInternalStateTypeInfo.finishLoaded = finishLoadedObjecthkbLookAtModifierInternalState;
    hkbLookAtModifierInternalStateTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbLookAtModifierInternalState;
    hkbLookAtModifierInternalStateTypeInfo.vtable = vtable;
    hkbLookAtModifierInternalStateTypeInfo.size = 0x30;
}
}   // namespace ns_init_hkbLookAtModifierInternalStateTypeInfo
