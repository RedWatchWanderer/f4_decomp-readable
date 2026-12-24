// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ed6af0
namespace ns_hkbExtrapolatingTransitionEffect_computePartitionInfo {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x47];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x140];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x9f];
    int m288; // +0x288
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x78];
    Object4* m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkbGeneratorPartitionInfo_mergePartitionInfos(void*, void*, void*);
void hkbGenerator_computePartitionInfo(void*, void*, void*);

void hkbExtrapolatingTransitionEffect_computePartitionInfo(Object* apArg1, void* apArg2, Object2* apArg3)
{
    hkbGenerator_computePartitionInfo(apArg1, apArg2, apArg3);
    if (apArg1->m98 != apArg1->ma0)
    {
        if (apArg1->m288 > 0)
        {
            hkbGeneratorPartitionInfo_mergePartitionInfos(&apArg1->m50, apArg3->m0->m78->m20, &apArg1->m1e8);
        }
    }
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_computePartitionInfo

// @f4 0x141ed6b50
namespace ns_hkbExtrapolatingTransitionEffect_canRecycleOutput {
struct Object;

struct Object
{
    uint8_t pad0[0x2a4];
    unsigned char m2a4; // +0x2a4
};


bool hkbExtrapolatingTransitionEffect_canRecycleOutput(Object* apArg1)
{
    return (apArg1->m2a4 != 0);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_canRecycleOutput

// @f4 0x141ed6b70
namespace ns_hkbExtrapolatingTransitionEffect_isDone {
// addr: 0x141ed6b70
// src: reasoned

struct Effect
{
    uint8_t unk000[0x98];
    void* boundObject98;
    void* boundObjectA0;
    uint8_t unkA8[0x130 - 0xA8];
    float unk130;
    float unk134;
    uint8_t unk138[0x2A4 - 0x138];
    uint8_t flag2A4;
};

bool hkbExtrapolatingTransitionEffect_isDone(Effect* effect)
{
    if (effect->unk134 <= 0.0f)
        goto LABEL_FALSE;
    if (effect->boundObject98 != effect->boundObjectA0)
    {
        if (!(effect->unk130 <= 0.0f))
            goto LABEL_FALSE;
        if (effect->flag2A4 != 0)
            goto LABEL_FALSE;
    }
    return true;

LABEL_FALSE:
    return false;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_isDone

// @f4 0x141ed6cc0
namespace ns_hkbExtrapolatingTransitionEffect_getFromGeneratorSyncInfo {
// src: PC_PDB_2019 0x141ed6cc0

namespace hkString {
void memCpy(void* dst, const void* value, int count);
}

struct hkbGeneratorSyncInfo {
    char m_storage[168];
};

class hkbNode;

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbNode {
    char m_pad[0x43];
public:
    char m_tag;
    char m_pad2[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbExtrapolatingTransitionEffect {
    char m_padBeforeFromGenerator[0x98 - 8];
    hkbNode* m_fromGenerator;
    char m_padBeforeSyncInfo[0x140 - 0xa0];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    char m_padBeforeActive[0x2a4 - 0x1e8];
    char m_isFromGeneratorActive;
    char m_padAfterActive[688 - 0x2a5];
protected:
    virtual hkbGeneratorSyncInfo const& getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph);
};

// src: PC_PDB_2019 0x141ed6cc0
hkbGeneratorSyncInfo const& hkbExtrapolatingTransitionEffect::getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph)
{
    if (m_isFromGeneratorActive != 0) {
        hkbNode* node = m_fromGenerator;
        unsigned char tag = static_cast<unsigned char>(node->m_tag - '0');
        hkbGeneratorSyncInfo* syncInfo;
        if (tag <= 15)
            syncInfo = node->m_syncInfo;
        else
            syncInfo = behaviorGraph.getNodeClone(node)->m_syncInfo;

        typedef void (*MemSetFn)(void*, const void*, int);
        ((MemSetFn)&hkString::memCpy)(&m_fromGeneratorSyncInfo, syncInfo, sizeof(m_fromGeneratorSyncInfo));
    }
    return m_fromGeneratorSyncInfo;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_getFromGeneratorSyncInfo

// @f4 0x141ed6d30
namespace ns_hkbExtrapolatingTransitionEffect_getTransitionDuration {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
    uint8_t padac[0x1f4];
    float m2a0; // +0x2a0
    unsigned char m2a4; // +0x2a4
};


float hkbExtrapolatingTransitionEffect_getTransitionDuration(Object* apArg1)
{
    if (apArg1->m2a4 != 0)
    {
        return apArg1->ma8;
    }
    return apArg1->m2a0;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_getTransitionDuration

// @f4 0x141ed6d50
namespace ns_hkQsTransformf_ctor {
// src: PC_PDB_2019 0x141ed6d50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkVector4f
{
    hkVector4f() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

struct hkQuaternionf
{
    hkQuaternionf() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

struct hkVector4f_20
{
    hkVector4f_20() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

class hkQsTransformf
{
public:
    enum ZeroInitializer {};
    hkQsTransformf(hkQsTransformf::ZeroInitializer);

    hkVector4f m_translation;   // 00 hkVector4f
    hkQuaternionf m_rotation;   // 10 hkQuaternionf
    hkVector4f_20 m_scale;   // 20 hkVector4f
};

hkQsTransformf::hkQsTransformf(hkQsTransformf::ZeroInitializer __formal)
    : m_translation(), m_rotation(), m_scale()
{
}
}   // namespace ns_hkQsTransformf_ctor

// @f4 0x141ed6d70
namespace ns_hkbExtrapolatingTransitionEffect_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbExtrapolatingTransitionEffect_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_operator_new
