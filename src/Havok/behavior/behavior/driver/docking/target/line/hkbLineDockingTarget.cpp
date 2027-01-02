// Functions of Havok/behavior/behavior/driver/docking/target/line/hkbLineDockingTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141a7f0b0  Havok/behavior/behavior/driver/docking/target/line/hkbLineDockingTarget.cpp:18
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    uint8_t m_active;
    uint8_t m_constrainRotation; // +0x10
    uint8_t pad12[0x2];
    float m_lineParam; // +0x14
    uint8_t pad18[0x8];
    __m128 m_endPointA_m_translation; // +0x20
    __m128 m_endPointA_m_rotation; // +0x30
    __m128 m_endPointA_m_scale; // +0x40
    __m128 m_endPointB_m_translation; // +0x50
    __m128 m_endPointB_m_rotation; // +0x60
    __m128 m_endPointB_m_scale; // +0x70
};


extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbLineDockingTarget_vftable[];

Object* hkbLineDockingTarget_ctor(Object* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    (&apArg1->m0)[0] = hkbLineDockingTarget_vftable;
    apArg1->m_active = 0x1; apArg1->m_constrainRotation = 0x1;
    apArg1->m_lineParam = 0;
    apArg1->m_endPointA_m_translation = _mm_setzero_ps();
    apArg1->m_endPointA_m_rotation = g_vectorfConstants_32_m128_f32_0;
    apArg1->m_endPointA_m_scale = g_vectorfConstants_3_m128_f32_0;
    (&apArg1->m_endPointB_m_translation)[0] = _mm_setzero_ps();
    apArg1->m_endPointB_m_rotation = g_vectorfConstants_32_m128_f32_0;
    apArg1->m_endPointB_m_scale = g_vectorfConstants_3_m128_f32_0;
    return apArg1;
}

// @f4 0x141a7f110  Havok/behavior/behavior/driver/docking/target/line/hkbLineDockingTarget.cpp:24
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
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
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141a7f310  Havok/behavior/behavior/driver/docking/target/hkbDockingTarget.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDockingTarget_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141a7f360  Havok/behavior/behavior/driver/docking/target/line/hkbLineDockingTarget.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLineDockingTarget_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141a7f3b0
namespace ns_hkbDockingTarget_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbDockingTarget_scalar_deleting_dtor

// @f4 0x141a7f410
namespace ns_hkbLineDockingTarget_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbLineDockingTarget_scalar_deleting_dtor
