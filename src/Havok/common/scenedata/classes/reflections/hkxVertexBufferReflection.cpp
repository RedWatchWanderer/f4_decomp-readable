// Functions of Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97930
namespace ns_finishLoadedObjecthkxVertexBufferVertexData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxVertexBufferVertexData() {
}
}   // namespace ns_finishLoadedObjecthkxVertexBufferVertexData

// @f4 0x141a97940
namespace ns_cleanupLoadedObjecthkxVertexBufferVertexData {
void hkxVertexBuffer_VertexData_dtor();

void cleanupLoadedObjecthkxVertexBufferVertexData(void)
{
    hkxVertexBuffer_VertexData_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkxVertexBufferVertexData

// @f4 0x141a97950
namespace ns_finishLoadedObjecthkxVertexBuffer {
void hkxVertexBuffer_ctor(void* object);

void finishLoadedObjecthkxVertexBuffer(void* object)
{
    if (object != 0)
        hkxVertexBuffer_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkxVertexBuffer

// @f4 0x141a97970
namespace ns_cleanupLoadedObjecthkxVertexBuffer {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxVertexBuffer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxVertexBuffer

// @f4 0x141a97980
namespace ns_getVtablehkxVertexBuffer {
void hkxVertexBuffer_ctor(void*, int);

void* getVtablehkxVertexBuffer(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    struct { void* m0; uint8_t pad[0x88]; } tmp_o;
    void*& tmp = tmp_o.m0;
    hkxVertexBuffer_ctor(&tmp, 0);
    return tmp;
}
}   // namespace ns_getVtablehkxVertexBuffer

// @f4 0x141a979d0
namespace ns_hkxVertexBuffer_VertexData_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkxVertexBuffer_VertexData_dtor(Object* apArg1)
{
    int value = apArg1->m4c;
    apArg1->m48 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m40, value & 0x3fffffff);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m30 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    int value3 = apArg1->m2c;
    apArg1->m28 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value3 & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value4 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value4 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    int value5 = apArg1->mc;
    apArg1->m8 = 0;
    if (value5 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value5 & 0x3fffffff) * 4);
    }
    apArg1->mc = 0x80000000;
    (&apArg1->m0)[0] = 0;
}
}   // namespace ns_hkxVertexBuffer_VertexData_dtor

// @f4 0x141a97b20
namespace ns_hkxVertexBuffer_VertexData_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadWorker
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    ThreadWorker* worker;
};

void hkxVertexBuffer_VertexData_operator_delete(void* object)
{
    if (object == 0)
        return;

    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadWorker* worker = context->worker;
    worker->unk10(object, 0x68);
}
}   // namespace ns_hkxVertexBuffer_VertexData_operator_delete

// @f4 0x141a97b60
namespace ns_hkxVertexBuffer_VertexData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexBuffer_VertexData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkxVertexBuffer_VertexData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x68);
    }
    return self;
}
}   // namespace ns_hkxVertexBuffer_VertexData_scalar_deleting_dtor
