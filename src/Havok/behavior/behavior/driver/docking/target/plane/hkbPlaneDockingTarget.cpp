// Functions of Havok/behavior/behavior/driver/docking/target/plane/hkbPlaneDockingTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7f470
namespace ns_hkbPlaneDockingTarget_ctor {
// src: PC_PDB_2019 0x141a7f470 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbDockingTarget
{
public:
    hkbDockingTarget() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkbDockingTarget();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xf];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    hkbPlaneDockingTarget(hkVector4f const&);

    hkBool m_active;   // 10 hkBool
    hkVector4f m_plane;   // 20 hkVector4f
};

hkbPlaneDockingTarget::hkbPlaneDockingTarget(hkVector4f const& plane)
    : m_active(), m_plane(*(const __m128*)((const uint8_t*)&plane + 0x0))
{
}
}   // namespace ns_hkbPlaneDockingTarget_ctor

// @f4 0x141a7f4a0
namespace ns_hkbPlaneDockingTarget_getDockedTransform {
class hkbDockingTarget : public hkReferencedObject
{
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    virtual void getDockedTransform(const hkQsTransformf& undockedTransform, float blendParam,
                                    float timeOffset, hkQsTransformf& dockedTransform);

private:
    hkBool m_active;
    hkVector4f m_plane;
};

// src: PC_PDB_2019 0x141a7f4a0
void hkbPlaneDockingTarget::getDockedTransform(const hkQsTransformf& undockedTransform,
                                              float, float, hkQsTransformf& dockedTransform)
{
    dockedTransform = undockedTransform;
    if (m_active)
    {
        hkVector4f& translation = dockedTransform.m_translation;
        hkVector4f projectedComponents;
        projectedComponents.setMul(translation, m_plane);
        hkVector4f normalSquares;
        normalSquares.setMul(m_plane, m_plane);
        const float normalLengthSquared = normalSquares.horizontalAdd<3>().getReal();
        const float projection = projectedComponents.horizontalAdd<3>().getReal();
        const float offset = (m_plane(3) - projection) / normalLengthSquared;
        const hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_set1_ps(offset));
        translation.addMul(distance, m_plane);
        translation(3) = 1.0f;
    }
}
}   // namespace ns_hkbPlaneDockingTarget_getDockedTransform

// @f4 0x141a7f530
namespace ns_hkbPlaneDockingTarget_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbPlaneDockingTarget_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbPlaneDockingTarget_dtor

// @f4 0x141a7f540
namespace ns_hkbPlaneDockingTarget_operator_delete {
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

void hkbPlaneDockingTarget_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbPlaneDockingTarget_operator_delete

// @f4 0x141a7f590
namespace ns_hkbPlaneDockingTarget_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPlaneDockingTarget_scalar_deleting_dtor
