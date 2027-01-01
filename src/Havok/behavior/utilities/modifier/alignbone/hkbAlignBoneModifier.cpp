// Functions of Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbContext.h"
#include "enums/hkbNodeType.h"

// @f4 0x141f42bb0  Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier.cpp:26
namespace ns_hkbAlignBoneModifier_ctor {
extern "C" void hkbNode_ctor_hkbNodeType(void* object, int code);

extern "C" void* hkbAlignBoneModifier_vftable[];
extern "C" __m128 xmm_000000003f8000000000000000000000;
extern "C" __m128 g_vectorfConstants_32_m128_f32_0;

struct hkbAlignBoneModifier
{
    void** vtable;
    uint8_t unk08[0x48];
    uint8_t m_enable;
    uint8_t unk51[7];
    uint8_t m_alignMode;
    uint8_t m_alignTargetMode;
    uint8_t m_alignSingleAxis;
    uint8_t unk5b[5];
    __m128 m_alignAxis;
    __m128 m_alignTargetAxis;
    __m128 m_frameOfReference;
    uint32_t m_duration;
    uint32_t m_alignModeIndex;
    uint32_t m_alignTargetModeIndex;
    uint32_t m_time;
    uint32_t m_timeSinceLastModify;
};

hkbAlignBoneModifier* hkbAlignBoneModifier_ctor(hkbAlignBoneModifier* object)
{
    hkbNode_ctor_hkbNodeType(object, HKB_NODE_TYPE_OTHER_MODIFIER);
    object->m_enable = 1;
    void** vtbl = hkbAlignBoneModifier_vftable;
    __m128 vec = xmm_000000003f8000000000000000000000;
    (&object->vtable)[0] = vtbl;
    object->m_alignMode = 0;
    object->m_alignTargetMode = 3;
    (&object->m_alignSingleAxis)[0] = 1;
    object->m_alignAxis = vec;
    object->m_alignTargetAxis = vec;
    (&object->m_alignModeIndex)[0] = 0xffffffffu;
    (&object->m_alignTargetModeIndex)[0] = 0xffffffff;
    (&object->m_duration)[0] = 0;
    (&object->m_time)[0] = 0;
    (&object->m_timeSinceLastModify)[0] = 0;
    object->m_frameOfReference = g_vectorfConstants_32_m128_f32_0;
    return object;
}
}   // namespace ns_hkbAlignBoneModifier_ctor

// @f4 0x141f42c30  Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier.cpp:40
struct UnkHolder
{
    uint32_t unk00[0x27];
    uint32_t unk9c_lo;
    uint32_t unk9c_hi;
};

void hkbAlignBoneModifier_activate(UnkHolder* self)
{
    self->unk9c_lo = 0;
    self->unk9c_hi = 0;
}

// @f4 0x141f42c40  Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier.cpp:112
// src: PC_PDB_2019 0x141f42c40


class hkbAlignBoneModifier
{
public:
    virtual void update(const hkbContext& context, float deltaTime);

    unsigned char m_reserved00[0x94];
    float         m_time;    // +0x9c
    float         m_timeSinceLastModify;  // +0xa0
};

void hkbAlignBoneModifier::update(const hkbContext& context, float deltaTime)
{
    m_time += deltaTime;
    m_timeSinceLastModify = deltaTime;
}

// @f4 0x141f42d80  Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier.cpp:32
namespace ns_hkbAlignBoneModifier_ctor_hkFinishLoadedObjectFlag {

struct hkbNode  // src: PDB 1.10.155
{
    hkbNode(hkFinishLoadedObjectFlag flag);
};

extern "C" const unsigned char hkbAlignBoneModifier_vftable[];

struct hkType  // src: reasoned
{
    char pad[3];
    unsigned char m_storage;
};

struct hkbAlignBoneModifier : hkbNode
{
    const void* __vftable;
    char pad[0x40 - sizeof(const void*)];
    hkType m_type;
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag);
};

hkbAlignBoneModifier::hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag)  // src: PC_PDB_2019 0x141f42d80
    : hkbNode(flag)
{
    this->__vftable = hkbAlignBoneModifier_vftable;
    if (flag.m_finishing != 0)
        this->m_type.m_storage = 103;
}
}   // namespace ns_hkbAlignBoneModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f42e00  Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAlignBoneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f42e70
namespace ns_hkbAlignBoneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAlignBoneModifier_scalar_deleting_dtor
