// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab9510
namespace ns_hkxAnimatedVector_staticClass {
extern unsigned char hkxAnimatedVectorClass[];

void* hkxAnimatedVector_staticClass()
{
    return hkxAnimatedVectorClass;
}
}   // namespace ns_hkxAnimatedVector_staticClass

// @f4 0x141ab9520
namespace ns_finishLoadedObjecthkxAnimatedVector {
extern uint8_t hkxAnimatedVector_vftable;

void finishLoadedObjecthkxAnimatedVector(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAnimatedVector_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAnimatedVector

// @f4 0x141ab9540
namespace ns_cleanupLoadedObjecthkxAnimatedVector {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxAnimatedVector(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAnimatedVector

// @f4 0x141ab9550
namespace ns_getVtablehkxAnimatedVector {
extern unsigned char hkxAnimatedVector_vftable[];

void* getVtablehkxAnimatedVector()
{
    return hkxAnimatedVector_vftable;
}
}   // namespace ns_getVtablehkxAnimatedVector

// @f4 0x141ab9560
namespace ns_hkxAnimatedVector_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkxAnimatedVector_vftable[];

Object* hkxAnimatedVector_ctor(Object* apArg1)
{
    apArg1->m0 = hkxAnimatedVector_vftable;
    return apArg1;
}
}   // namespace ns_hkxAnimatedVector_ctor

// @f4 0x141ab9570
namespace ns_hkxAnimatedVector_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct IntBuffer {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkxAnimatedVector_dtor(IntBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkxAnimatedVector_dtor

// @f4 0x141ab95e0
namespace ns_hkxAnimatedVector_operator_delete {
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

void hkxAnimatedVector_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkxAnimatedVector_operator_delete

// @f4 0x141ab9630
namespace ns_hkxAnimatedVector_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

Object* hkxAnimatedVector_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = (Object3*)((Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace ns_hkxAnimatedVector_scalar_deleting_dtor
