// Functions of Havok/common/visualize/shape/hkDisplayWireframe in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14192a4a0
namespace ns_hkDisplayWireframe_ctor {
// addr: 0x14192a4a0
// src: reasoned constructor sequence

extern void* hkDisplayGeometry_vftable[];
extern void* hkDisplayWireframe_vftable[];
extern "C" const __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_31_m128_f32_0;

struct DisplayWireframe
{
    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
    char pad64[12];
    void* f70;
    int32_t f78;
    int32_t f7c;
};

DisplayWireframe* hkDisplayWireframe_ctor(DisplayWireframe* self)
{
    self->f08 = 0xffff0001;
    self->f60 = 12;
    self->f10 = 0;
    self->vtbl = hkDisplayGeometry_vftable;
    __m128* p = &self->f20;
    p[0] = g_vectorfConstants_29_m128_f32_0;
    p[1] = g_vectorfConstants_30_m128_f32_0;
    p[2] = g_vectorfConstants_31_m128_f32_0;
    p[3] = _mm_setzero_ps();
    self->vtbl = hkDisplayWireframe_vftable;
    int32_t* a = &self->f78;
    self->f70 = 0;
    a[0] = 0;
    a[1] = 0x80000000;
    self->f10 = 0;
    return self;
}
}   // namespace ns_hkDisplayWireframe_ctor

// @f4 0x14192a510
namespace ns_hkDisplayWireframe_getWireframeGeometry {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    int m78; // +0x78
};

void hkArrayBase_hkVector4f_append(void*, void*, void*, int);

void hkDisplayWireframe_getWireframeGeometry(Object* apArg1, void* apArg2, void* apArg3)
{
    hkArrayBase_hkVector4f_append(apArg2, apArg3, apArg1->m70, apArg1->m78);
}
}   // namespace ns_hkDisplayWireframe_getWireframeGeometry

// @f4 0x14192a530
namespace ns_hkDisplayWireframe_dtor {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkDisplayGeometry_dtor(void* object);

struct BufferOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* data;
    uint32_t unk74;
    int32_t count;
};

void hkDisplayWireframe_dtor(BufferOwner* buffer)
{
    int32_t count = buffer->count;
    buffer->unk74 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    hkDisplayGeometry_dtor(buffer);
}
}   // namespace ns_hkDisplayWireframe_dtor

// @f4 0x14192a590
namespace ns_hkDisplayWireframe_operator_delete {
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

void hkDisplayWireframe_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplayWireframe_operator_delete

// @f4 0x14192a5e0
namespace ns_hkDisplayWireframe_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x64];
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkDisplayGeometry_dtor(Object*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkDisplayWireframe_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->m7c;
    apArg1->m78 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m70, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    hkDisplayGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x80;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace ns_hkDisplayWireframe_scalar_deleting_dtor

// @f4 0x14192a680
namespace ns_hkDisplayWireframe_buildGeometry {
// src: PC_PDB_2019 (hkDisplayWireframe), 128 bytes
class hkDisplayWireframe {
public:
    virtual void buildGeometry();
};

// The base display object draws no geometry.
// src: PC_PDB_2019 0x14192a680
void hkDisplayWireframe::buildGeometry()
{
}
}   // namespace ns_hkDisplayWireframe_buildGeometry
