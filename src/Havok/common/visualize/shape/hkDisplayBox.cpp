// Functions of Havok/common/visualize/shape/hkDisplayBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141aab250
namespace ns_hkDisplayBox_ctor_hkVector4f {
extern void* hkDisplayGeometry_vftable;
extern void* hkDisplayBox_vftable;
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

union VtableSlot
{
    void* base;
    void* derived;
};

struct DisplayBox
{
    VtableSlot vtbl;
    uint32_t flags;
    uint8_t unk0c[4];
    uint64_t unk10;
    uint64_t unk18;
    __m128 vec20;
    __m128 vec30;
    __m128 vec40;
    __m128 vec50;
    uint32_t kind;
    uint8_t unk64[0xc];
    float extents[4];
};

DisplayBox* hkDisplayBox_ctor(DisplayBox* self, const float* extents)
{
    self->flags = 0xffff0001u;
    self->unk10 = 0;
    self->kind = 2;
    self->vtbl.base = &hkDisplayGeometry_vftable;
    void* derivedVtable = &hkDisplayBox_vftable;
    self->vec20 = g_vectorfConstants_29_m128_f32_0;
    self->vec30 = g_vectorfConstants_30_m128_f32_0;
    (&self->vec40)[0] = g_vectorfConstants_31_m128_f32_0;
    self->vec50 = _mm_setzero_ps();
    self->vtbl.derived = derivedVtable;
    DisplayBox* result = self;
    _mm_storeu_ps(self->extents, _mm_load_ps(extents));
    _mm_store_ps(self->extents, _mm_load_ps(extents));
    return result;
}
}   // namespace ns_hkDisplayBox_ctor_hkVector4f

// @f4 0x141aab2c0
namespace ns_hkDisplayBox_ctor_void {
// src: PC_PDB_2019 0x141aab2c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char hkDisplayGeometry_vftable[];
extern char hkDisplayBox_vftable[];

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

class hkDisplayBox
{
public:
    hkDisplayBox();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_halfExtents;   // 70 hkVector4f
};

hkDisplayBox::hkDisplayBox()
{
    unk08 = (uint32_t)0xffff0001;
    unk10 = 0;
    unk60 = (uint32_t)0x2;
    ((void**)this)[0] = (void*)hkDisplayGeometry_vftable;
    unk20 = g_vectorfConstants_29_m128_f32_0;
    unk30 = g_vectorfConstants_30_m128_f32_0;
    unk40 = g_vectorfConstants_31_m128_f32_0;
    unk50 = _mm_setzero_ps();
    m_halfExtents.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)hkDisplayBox_vftable;
}
}   // namespace ns_hkDisplayBox_ctor_void

// @f4 0x141aab320
namespace ns_hkDisplayBox_setParameters {
struct Matrix4 {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};

struct Target {
    uint8_t unk00[0x20];
    __m128 field20;
    __m128 field30;
    __m128 field40;
    __m128 field50;
    uint8_t unk60[0x10];
    __m128 field70;
};

void hkDisplayBox_setParameters(Target* target, const __m128* value, const Matrix4* matrix)
{
    target->field70 = *value;
    target->field20 = matrix->row0;
    target->field30 = matrix->row1;
    target->field40 = matrix->row2;
    target->field50 = matrix->row3;
}
}   // namespace ns_hkDisplayBox_setParameters

// @f4 0x141aabc50
namespace ns_hkDisplayBox_operator_delete {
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

void hkDisplayBox_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplayBox_operator_delete

// @f4 0x141aabca0
namespace ns_hkDisplayBox_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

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
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayBox_scalar_deleting_dtor
