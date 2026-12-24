// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3230
namespace ns_finishLoadedObjecthkbEventsFromRangeModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEventsFromRangeModifierInternalState_vftable;

void finishLoadedObjecthkbEventsFromRangeModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventsFromRangeModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventsFromRangeModifierInternalState

// @f4 0x141de3250
namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifierInternalState

// @f4 0x141de3260
namespace ns_getVtablehkbEventsFromRangeModifierInternalState {
extern unsigned char hkbEventsFromRangeModifierInternalState_vftable[];

void* getVtablehkbEventsFromRangeModifierInternalState()
{
    return hkbEventsFromRangeModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbEventsFromRangeModifierInternalState

// @f4 0x141de3270
namespace ns_hkbEventsFromRangeModifierInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbEventsFromRangeModifierInternalState_vftable[];

Object* hkbEventsFromRangeModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbEventsFromRangeModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_ctor

// @f4 0x141de3280
namespace ns_hkbEventsFromRangeModifierInternalState_dtor {
class Object_141de0800;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct Object_141de3280 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkbEventsFromRangeModifierInternalState_dtor(Object_141de3280* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count) & 0x3fffffffu;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_dtor

// @f4 0x141de32f0
namespace ns_hkbEventsFromRangeModifierInternalState_operator_delete {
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

void hkbEventsFromRangeModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_operator_delete
