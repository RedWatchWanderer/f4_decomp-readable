// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ed55f0
namespace ns_hkbExtrapolatingTransitionEffect_activate {
class hkbContext;

class hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);
    unsigned char m_pad[0x2a0 - 8];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);

    float m_toGeneratorDuration;
    bool m_isFromGeneratorActive;
    bool m_gotPose;
    bool m_gotAdditivePose;
};

// src: PC_PDB_2019 0x141ed55f0
void hkbExtrapolatingTransitionEffect::activate(hkbContext const& context)
{
    hkbBlendingTransitionEffect::activate(context);
    m_toGeneratorDuration = 0.0f;
    m_isFromGeneratorActive = true;
    m_gotPose = false;
    m_gotAdditivePose = false;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_activate

// @f4 0x141ed5630
namespace ns_hkbExtrapolatingTransitionEffect_update {
struct Object
{
    uint8_t unk000[0x130];
    float unk130;
    uint8_t unk134[0x288 - 0x134];
    int unk288;
    uint8_t unk28c[0x2a4 - 0x28c];
    uint8_t unk2a4;
};

struct EventTarget
{
    void* unk00;
    void* unk08;
};

void hkbBlendingTransitionEffect_update_hkbContext_float(Object* source, EventTarget* target);
void hkbBehaviorGraph_requestUpdateActiveNodes(void* context, EventTarget* target, Object* source, bool flag);

static inline void* GetContext(EventTarget* target)
{
    void* context = target->unk08;
    if (context == 0)
        context = *(void**)(*(uintptr_t*)target + 0x80);
    return context;
}

void hkbExtrapolatingTransitionEffect_update(Object* source, EventTarget* target)
{
    hkbBlendingTransitionEffect_update_hkbContext_float(source, target);

    hkbBehaviorGraph_requestUpdateActiveNodes(GetContext(target), target, source,
                  source->unk2a4 != 0 && (source->unk288 > 0 || 0.0f > source->unk130));
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_update

// @f4 0x141ed56a0
namespace ns_hkbExtrapolatingTransitionEffect_deactivate {
struct Elem {
    uint8_t data[0x30];
};

struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkbBlendingTransitionEffect_deactivate(void*, void*);

struct hkArray {
    Elem* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Elem));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    uint8_t pad0[0x270];
    hkArray arr1;
    hkArray arr2;

    void hkbExtrapolatingTransitionEffect_deactivate(void* ctx);
};

void Object::hkbExtrapolatingTransitionEffect_deactivate(void* ctx)
{
    arr1.clear();
    arr2.clear();
    hkbBlendingTransitionEffect_deactivate(this, ctx);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_deactivate

// @f4 0x141ed5950
namespace ns_hkbExtrapolatingTransitionEffect_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtrapolatingTransitionEffect_ctor_hkbExtrapolatingTransitionEffect(uint64_t, uint64_t);

void hkbExtrapolatingTransitionEffect_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x2b0));
  if (value1 == 0) {
    return;
  }
  hkbExtrapolatingTransitionEffect_ctor_hkbExtrapolatingTransitionEffect((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_cloneNode
