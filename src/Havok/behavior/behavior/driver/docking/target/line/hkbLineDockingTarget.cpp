// Functions of Havok/behavior/behavior/driver/docking/target/line/hkbLineDockingTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7f0b0
namespace ns_hkbLineDockingTarget_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    uint8_t m10;
    uint8_t m10_hi; // +0x10
    uint8_t pad12[0x2];
    int m14; // +0x14
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};


extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbLineDockingTarget_vftable[];

Object* hkbLineDockingTarget_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = hkbLineDockingTarget_vftable;
    apArg1->m10 = 0x1; apArg1->m10_hi = 0x1;
    apArg1->m14 = 0;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = g_vectorfConstants_32_m128_f32_0;
    apArg1->m40 = g_vectorfConstants_3_m128_f32_0;
    (&apArg1->m50)[0] = _mm_setzero_ps();
    apArg1->m60 = g_vectorfConstants_32_m128_f32_0;
    apArg1->m70 = g_vectorfConstants_3_m128_f32_0;
    return apArg1;
}
}   // namespace ns_hkbLineDockingTarget_ctor

// @f4 0x141a7f110
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbLineDockingTarget_getDockedTransform {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkbLineDockingTarget {
public:
    virtual void getDockedTransform(const hkQsTransformf &undockedTransform, float blendParam, float timeOffset,
                                    hkQsTransformf &dockedTransform);
    char m_pad[8];
    bool m_active;
    bool m_constrainRotation;
    float m_lineParam;
    hkQsTransformf m_endPointA;
    hkQsTransformf m_endPointB;
};

// src: PC_PDB_2019 0x141a7f110
void hkbLineDockingTarget::getDockedTransform(const hkQsTransformf &undockedTransform, float blendParam,
                                                      float timeOffset, hkQsTransformf &dockedTransform) {
    if (m_active) {
        hkVector4f line;
        line.setSub(m_endPointB.m_translation, m_endPointA.m_translation);
        if (line.dot<3>(line).getReal() > 0.0f) {
            hkVector4f d;
            d.setSub(undockedTransform.m_translation, m_endPointA.m_translation);
            hkSimdFloat32 t = d.dot<3>(line) / line.dot<3>(line);
            float zero = 0.0f;
            float one = 1.0f;
            float tt = t.getReal();
            m_lineParam = hkMath::clamp(tt, zero, one);
        } else {
            m_lineParam = 0.0f;
        }
        hkSimdFloat32 t;
        t.setFromFloat(m_lineParam);
        dockedTransform.setInterpolate4(m_endPointA, m_endPointB, t);
        if (!m_constrainRotation) {
            dockedTransform.m_rotation = undockedTransform.m_rotation;
        }
    } else {
        dockedTransform = undockedTransform;
    }
}
}   // namespace ns_hkbLineDockingTarget_getDockedTransform
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141a7f310
namespace ns_hkbDockingTarget_operator_delete {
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

void hkbDockingTarget_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbDockingTarget_operator_delete

// @f4 0x141a7f360
namespace ns_hkbLineDockingTarget_operator_delete {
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

void hkbLineDockingTarget_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbLineDockingTarget_operator_delete

// @f4 0x141a7f3b0
namespace ns_hkbDockingTarget_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbDockingTarget_scalar_deleting_dtor

// @f4 0x141a7f410
namespace ns_hkbLineDockingTarget_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbLineDockingTarget_scalar_deleting_dtor
