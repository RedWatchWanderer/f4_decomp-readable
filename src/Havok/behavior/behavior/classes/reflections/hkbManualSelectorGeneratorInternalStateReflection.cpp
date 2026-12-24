// Functions of Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5360
namespace ns_finishLoadedObjecthkbManualSelectorGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbManualSelectorGeneratorInternalState_vftable;

void finishLoadedObjecthkbManualSelectorGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbManualSelectorGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbManualSelectorGeneratorInternalState

// @f4 0x141de5380
namespace ns_cleanupLoadedObjecthkbManualSelectorGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbManualSelectorGeneratorInternalState

// @f4 0x141de5390
namespace ns_getVtablehkbManualSelectorGeneratorInternalState {
extern unsigned char hkbManualSelectorGeneratorInternalState_vftable[];

void* getVtablehkbManualSelectorGeneratorInternalState()
{
    return hkbManualSelectorGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbManualSelectorGeneratorInternalState

// @f4 0x141de53a0
namespace ns_hkArray_ctor_hkbManualSelectorGeneratorInternalStateR {
struct Obj
{
    void* hkArray_ctor_hkbManualSelectorGeneratorInternalStateR();
};

void* Obj::hkArray_ctor_hkbManualSelectorGeneratorInternalStateR()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hkbManualSelectorGeneratorInternalStateR

// @f4 0x141de53b0
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor {
struct Obj
{
    void* hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor();
};

void* Obj::hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor

// @f4 0x141de53c0
namespace ns_hkbManualSelectorGeneratorInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbManualSelectorGeneratorInternalState_vftable[];

Object* hkbManualSelectorGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbManualSelectorGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_ctor

// @f4 0x141de53d0
namespace ns_hkbManualSelectorGeneratorInternalState_dtor {
class Object;

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemArray {
    void* vptr;
    uint64_t unk08;
    uint64_t unk10;
    Item* items;
    uint32_t size;
    uint32_t capacity;
};

class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t byteSize);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

void hkbStateMachine_ActiveTransitionInfo_dtor(Item* item);

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkbManualSelectorGeneratorInternalState_dtor(ItemArray* array)
{
    Item* items = array->items;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        hkbStateMachine_ActiveTransitionInfo_dtor(&items[index]);
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->unk20(array->items, (capacity & 0x3fffffff) * 40);
    array->items = 0;
    (&array->capacity)[0] = 0x80000000;
    array->vptr = reinterpret_cast<uint8_t*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_dtor

// @f4 0x141de5470
namespace ns_hkbManualSelectorGeneratorInternalState_operator_delete {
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

void hkbManualSelectorGeneratorInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_operator_delete

// @f4 0x141de54c0
namespace ns_hkbManualSelectorGeneratorInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbManualSelectorGeneratorInternalState_dtor(void* self);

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
    hkbManualSelectorGeneratorInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_scalar_deleting_dtor

// @f4 0x142afdac0
namespace ns_init_hkbManualSelectorGeneratorInternalStateClass {
extern unsigned char hkbManualSelectorGeneratorInternalStateClass_Members[];
extern unsigned char hkbManualSelectorGeneratorInternalStateClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbManualSelectorGeneratorInternalStateClass()
{
    hkClass_ctor(hkbManualSelectorGeneratorInternalStateClass, "hkbManualSelectorGeneratorInternalState", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbManualSelectorGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbManualSelectorGeneratorInternalStateClass

// @f4 0x142afdb30
namespace ns_init_hkbManualSelectorGeneratorInternalStateTypeInfo {
extern uint64_t hkbManualSelectorGeneratorInternalStateTypeInfo_m_size;
extern const char* hkbManualSelectorGeneratorInternalStateTypeInfo;
extern void* hkbManualSelectorGeneratorInternalStateTypeInfo_m_vtable;
extern const char* hkbManualSelectorGeneratorInternalStateTypeInfo_m_scopedName;
extern void (*hkbManualSelectorGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbManualSelectorGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbManualSelectorGeneratorInternalState();
void finishLoadedObjecthkbManualSelectorGeneratorInternalState();
void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState();

// Fills a global class descriptor record.
void init_hkbManualSelectorGeneratorInternalStateTypeInfo()
{
    void* parent = getVtablehkbManualSelectorGeneratorInternalState();
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_size = 0x28;
    hkbManualSelectorGeneratorInternalStateTypeInfo = "hkbManualSelectorGeneratorInternalState";
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_scopedName = "!hkbManualSelectorGeneratorInternalState";
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbManualSelectorGeneratorInternalState;
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbManualSelectorGeneratorInternalState;
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbManualSelectorGeneratorInternalStateTypeInfo
