// Functions of Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de05d0
namespace ns_finishLoadedObjecthkbBlendingTransitionEffectInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBlendingTransitionEffectInternalState_vftable;

void finishLoadedObjecthkbBlendingTransitionEffectInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBlendingTransitionEffectInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBlendingTransitionEffectInternalState

// @f4 0x141de05f0
namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffectInternalState

// @f4 0x141de0600
namespace ns_getVtablehkbBlendingTransitionEffectInternalState {
extern unsigned char hkbBlendingTransitionEffectInternalState_vftable[];

void* getVtablehkbBlendingTransitionEffectInternalState()
{
    return hkbBlendingTransitionEffectInternalState_vftable;
}
}   // namespace ns_getVtablehkbBlendingTransitionEffectInternalState

// @f4 0x141de0610
namespace ns_hkbBlendingTransitionEffectInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbBlendingTransitionEffectInternalState_vftable[];

Object* hkbBlendingTransitionEffectInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbBlendingTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbBlendingTransitionEffectInternalState_ctor

// @f4 0x141de0620
namespace ns_hkbBlendingTransitionEffectInternalState_dtor {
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

struct Object_141de0620 {
    const void* const* vtable;
    uint8_t unk08[0x68];
    void* data;
    uint32_t unk78;
    int32_t count;
};

void hkbBlendingTransitionEffectInternalState_dtor(Object_141de0620* object)
{
    object->unk78 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbBlendingTransitionEffectInternalState_dtor

// @f4 0x141de0690
namespace ns_hkbBlendingTransitionEffectInternalState_operator_delete {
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

void hkbBlendingTransitionEffectInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbBlendingTransitionEffectInternalState_operator_delete

// @f4 0x142af9f70
namespace ns_init_hkbBlendingTransitionEffectInternalStateClass {
extern unsigned char hkbBlendingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBlendingTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectInternalStateClass, "hkbBlendingTransitionEffectInternalState", hkReferencedObjectClass_2, 144, 0, 0, 0, 0, hkbBlendingTransitionEffectInternalStateClass_Members, 13, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbBlendingTransitionEffectInternalStateClass

// @f4 0x142af9fe0
namespace ns_init_hkbBlendingTransitionEffectInternalStateClass_Members {
extern uint64_t hkbTransitionEffectSelfTransitionModeEnum;
extern uint64_t hkbBlendingTransitionEffectInternalStateClass_Members_9_m_enum;

void init_hkbBlendingTransitionEffectInternalStateClass_Members()
{
    hkbBlendingTransitionEffectInternalStateClass_Members_9_m_enum = hkbTransitionEffectSelfTransitionModeEnum;
}
}   // namespace ns_init_hkbBlendingTransitionEffectInternalStateClass_Members

// @f4 0x142af9ff0
namespace ns_init_hkbBlendingTransitionEffectInternalStateTypeInfo {
extern const char* hkbBlendingTransitionEffectInternalStateTypeInfo;
extern const char* hkbBlendingTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbBlendingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbBlendingTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbBlendingTransitionEffectInternalState();
void finishLoadedObjecthkbBlendingTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState(void* apObject);

void init_hkbBlendingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffectInternalState();
	hkbBlendingTransitionEffectInternalStateTypeInfo = "hkbBlendingTransitionEffectInternalState";
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbBlendingTransitionEffectInternalState";
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlendingTransitionEffectInternalState;
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlendingTransitionEffectInternalState;
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbBlendingTransitionEffectInternalStateTypeInfo
