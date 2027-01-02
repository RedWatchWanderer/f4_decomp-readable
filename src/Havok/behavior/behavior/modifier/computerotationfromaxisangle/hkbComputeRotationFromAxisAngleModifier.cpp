// Functions of Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ece440  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.cpp:15
namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor {
struct hkbComputeRotationFromAxisAngleModifier;

struct hkbComputeRotationFromAxisAngleModifier
{
    void* m0;
    uint8_t pad8[0x48];
    unsigned char m_enable;
    uint8_t pad51[0xf];
    __m128 m_rotationOut;
    __m128 m_axis;
    float m_angleDegrees;
};

extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbComputeRotationFromAxisAngleModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbComputeRotationFromAxisAngleModifier_ctor(hkbComputeRotationFromAxisAngleModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_COMPUTE_ROTATION_FROM_AXIS_ANGLE_MODIFIER);
    apArg1->m_enable = 1;
    __m128 axis = xmm_0000000000000000000000003f800000;
    apArg1->m0 = hkbComputeRotationFromAxisAngleModifier_vftable;
    apArg1->m_rotationOut = g_vectorfConstants_32_m128_f32_0;
    (&apArg1->m_axis)[0] = axis;
    (&apArg1->m_angleDegrees)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor

// @f4 0x141ece490  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.cpp:25
namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_2 {
struct hkbComputeRotationFromAxisAngleModifier;

void hkbNode_ctor(hkbComputeRotationFromAxisAngleModifier* self, const hkbComputeRotationFromAxisAngleModifier* source);

extern char hkbModifier_vftable;
extern char hkbComputeRotationFromAxisAngleModifier_vftable;

struct hkbComputeRotationFromAxisAngleModifier
{
    void* vtable;
    uint8_t unk08[0x50 - 0x08];
    uint8_t m_enable;
    uint8_t unk51[0x60 - 0x51];
    __m128 m_rotationOut;
    __m128 m_axis;
    float m_angleDegrees;
};

hkbComputeRotationFromAxisAngleModifier* hkbComputeRotationFromAxisAngleModifier_ctor_2(hkbComputeRotationFromAxisAngleModifier* self, const hkbComputeRotationFromAxisAngleModifier& mod)
{
    hkbNode_ctor(self, &mod);
    self->vtable = &hkbModifier_vftable;
    self->m_enable = mod.m_enable;
    self->vtable = &hkbComputeRotationFromAxisAngleModifier_vftable;
    self->m_rotationOut = mod.m_rotationOut;
    self->m_axis = mod.m_axis;
    self->m_angleDegrees = mod.m_angleDegrees;
    return self;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_2

// @f4 0x141ece4f0  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.cpp:37
namespace ns_hkbComputeRotationFromAxisAngleModifier_activate {
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct hkbComputeRotationFromAxisAngleModifier
{
    uint8_t unk00[0x60];
    __m128 m_rotationOut;
};

void hkbComputeRotationFromAxisAngleModifier_activate(hkbComputeRotationFromAxisAngleModifier* object)
{
    object->m_rotationOut = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_activate

// @f4 0x141ece510  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.cpp:43
namespace ns_hkbComputeRotationFromAxisAngleModifier_cloneNode {
struct hkMemoryRouter
{
    char pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbComputeRotationFromAxisAngleModifier_ctor_2(uint64_t, uint64_t);

void hkbComputeRotationFromAxisAngleModifier_cloneNode(uint64_t self)
{
  int64_t value1 = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  value1 = (uint64_t)(reinterpret_cast<hkMemoryRouter*>(value1)->m_heap)->blockAlloc(0x90);
  if (value1 == 0) {
    return;
  }
  hkbComputeRotationFromAxisAngleModifier_ctor_2((uint64_t)(value1), self);
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_cloneNode

// @f4 0x141ece560  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.cpp:48
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


struct AxisAngleModifier {
    void modify_impl();
    char pad[0x60];
    hkQuaternionf m_rotationOut;
    hkVector4f m_axis;
    float m_angleDegrees;
};

// src: PC_PDB_2019 0x141ece560
void AxisAngleModifier::modify_impl()
{
    m_axis.normalize<3>();
    m_rotationOut.setAxisAngle(m_axis, m_angleDegrees * 0.017453292f);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ece5e0  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.cpp:29

struct hkbNode {
  void* __ptr64 __pvtbl;
};

struct hkbModifier : hkbNode {
  char pad_0x08[0x38];
  struct {
    char pad_0x00[3];
    uint8_t m_storage;
  } m_type;
};

struct __declspec(align(16)) hkbComputeRotationFromAxisAngleModifier : hkbModifier {
  char pad_0x48[0x50];
  hkbComputeRotationFromAxisAngleModifier(hkFinishLoadedObjectFlag flag);
};

extern void __fastcall hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char hkbComputeRotationFromAxisAngleModifier_vftable[];

__fastcall hkbComputeRotationFromAxisAngleModifier::hkbComputeRotationFromAxisAngleModifier(
    hkFinishLoadedObjectFlag flag)  // src: PC_PDB_2019 0x141ece5e0
{
  hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
  __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(hkbComputeRotationFromAxisAngleModifier_vftable));
  if (flag.m_finishing != 0) {
    m_type.m_storage = 69;
  }
}

// @f4 0x141ece620  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.h:23
namespace ns_hkbComputeRotationFromAxisAngleModifier_operator_new {
// src: PC_PDB_2019 0x141ece620
// Havok's memory router keeps its heap allocator in a thread-local router; allocating an
// object goes straight to the allocator's block allocation entry point.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);


struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkbComputeRotationFromAxisAngleModifier::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().m_heap->blockAlloc((unsigned int)nbytes);
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_operator_new

// @f4 0x141ece650  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbComputeRotationFromAxisAngleModifier_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141ece6a0
namespace ns_hkbComputeRotationFromAxisAngleModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_scalar_deleting_dtor
