// Functions of Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7920
namespace ns_finishLoadedObjecthkbTimerModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbTimerModifierInternalState_vftable;

void finishLoadedObjecthkbTimerModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbTimerModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbTimerModifierInternalState

// @f4 0x141de7940
namespace ns_cleanupLoadedObjecthkbTimerModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTimerModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbTimerModifierInternalState

// @f4 0x141de7950
namespace ns_getVtablehkbTimerModifierInternalState {
extern unsigned char hkbTimerModifierInternalState_vftable[];

void* getVtablehkbTimerModifierInternalState()
{
    return hkbTimerModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbTimerModifierInternalState

// @f4 0x141de7960
namespace ns_hkbTimerModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbTimerModifierInternalState_vftable[];

Object* hkbTimerModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbTimerModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbTimerModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de7970
namespace ns_hkbTimerModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbTimerModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbTimerModifierInternalState_dtor

// @f4 0x141de7980
namespace ns_hkbTimerModifierInternalState_operator_new_hkbTimerModifierInternalStateReflection {
class hkbTimerModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTimerModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbTimerModifierInternalState_operator_new_hkbTimerModifierInternalStateReflection

// @f4 0x141de7990
namespace ns_hkbTimerModifierInternalState_operator_delete {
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

void hkbTimerModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbTimerModifierInternalState_operator_delete

// @f4 0x141de79e0
namespace ns_hkbTimerModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbTimerModifierInternalState_scalar_deleting_dtor

// @f4 0x142afff40
namespace ns_init_hkbTimerModifierInternalStateClass {
extern unsigned char hkbTimerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbTimerModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTimerModifierInternalStateClass()
{
    hkClass_ctor(hkbTimerModifierInternalStateClass, "hkbTimerModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbTimerModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbTimerModifierInternalStateClass

// @f4 0x142afffb0
namespace ns_init_hkbTimerModifierInternalStateTypeInfo {
void finishLoadedObjecthkbTimerModifierInternalState(void* object);
void cleanupLoadedObjecthkbTimerModifierInternalState(void* object);
void* getVtablehkbTimerModifierInternalState();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbTimerModifierInternalStateTypeInfo;

// Registers the Havok type info for hkbTimerModifierInternalState (src: STRING "hkbTimerModifierInternalState").
void init_hkbTimerModifierInternalStateTypeInfo()
{
    void* classInfo = getVtablehkbTimerModifierInternalState();
    hkbTimerModifierInternalStateTypeInfo.name = "hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo.scopedName = "!hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo.finishLoaded = finishLoadedObjecthkbTimerModifierInternalState;
    hkbTimerModifierInternalStateTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbTimerModifierInternalState;
    hkbTimerModifierInternalStateTypeInfo.classInfo = classInfo;
    hkbTimerModifierInternalStateTypeInfo.size = 0x18;
}
}   // namespace ns_init_hkbTimerModifierInternalStateTypeInfo
