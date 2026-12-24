// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141ee9be0
namespace ns_hkbLayer_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    unsigned short m28; // +0x28
    uint8_t pad2a[0x6];
    void* __restrict m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    void* m48; // +0x48
    __int64 m50; // +0x50
    uint8_t m58;
    uint8_t m58_hi; // +0x58
    unsigned char m5a; // +0x5a
};

extern unsigned char hkbLayer_vftable[];

Object* hkbLayer_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m28 = 0;
    (&apArg1->m0)[0] = hkbLayer_vftable;
    apArg1->m30 = 0;
    apArg1->m38 = 0x3f800000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = -0x1;
    apArg1->m58 = 0x0; apArg1->m58_hi = 0x1;
    (&apArg1->m5a)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbLayer_ctor_void

// @f4 0x141ee9e60
namespace ns_hkbLayer_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};


extern unsigned char hkbLayer_vftable[];
void hkbBindable_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbLayer_dtor(Object* apArg1)
{
    apArg1->m0 = hkbLayer_vftable;
    if (apArg1->m40 != 0)
    {
        HkRemoveReference(apArg1->m40);
    }
    apArg1->m40 = 0;
    hkbBindable_dtor(apArg1);
}
}   // namespace ns_hkbLayer_dtor

// @f4 0x141ee9ed0
namespace ns_hkbLayer_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char hkbLayer_vftable[];

Object* hkbLayer_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = hkbLayer_vftable;
    return apArg1;
}
}   // namespace ns_hkbLayer_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee9ef0
namespace ns_hkbLayer_operator_delete {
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

void hkbLayer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbLayer_operator_delete

// @f4 0x141ee9f40
namespace ns_hkbLayer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkbLayer {
public:
    uint16_t m_pad8;
    uint16_t m_memSizeAndFlags;
    uint8_t m_pad[0x60 - 0x0C];

    virtual ~hkbLayer();
};

// src: PC_PDB_2019 0x141ee9f40
void* hkbLayer_scalar_deleting_dtor(hkbLayer* self, unsigned int flags)
{
    self->hkbLayer::~hkbLayer();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xFFFF) ? static_cast<int>(sizeof(hkbLayer)) : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkbLayer_scalar_deleting_dtor
