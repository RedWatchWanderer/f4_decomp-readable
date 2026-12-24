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
class Object;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct LocalObject {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkbEventsFromRangeModifierInternalState_dtor(LocalObject* buffer)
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

// @f4 0x142afbf60
namespace ns_init_hkbEventsFromRangeModifierInternalStateClass {
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventsFromRangeModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierInternalStateClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierInternalStateClass, "hkbEventsFromRangeModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEventsFromRangeModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventsFromRangeModifierInternalStateClass

// @f4 0x142afbfd0
namespace ns_init_hkbEventsFromRangeModifierInternalStateTypeInfo {
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo;
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEventsFromRangeModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEventsFromRangeModifierInternalState();
void finishLoadedObjecthkbEventsFromRangeModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState(void* apObject);

void init_hkbEventsFromRangeModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifierInternalState();
	hkbEventsFromRangeModifierInternalStateTypeInfo = "hkbEventsFromRangeModifierInternalState";
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_scopedName = "!hkbEventsFromRangeModifierInternalState";
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventsFromRangeModifierInternalState;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventsFromRangeModifierInternalState;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEventsFromRangeModifierInternalStateTypeInfo
