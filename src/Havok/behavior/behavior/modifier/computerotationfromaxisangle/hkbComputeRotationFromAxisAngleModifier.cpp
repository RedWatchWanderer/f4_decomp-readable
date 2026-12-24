// Functions of Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ece440
namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_void {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0xf];
    __m128 m60;
    __m128 m70;
    int m80;
};

extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbComputeRotationFromAxisAngleModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbComputeRotationFromAxisAngleModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x45);
    apArg1->m50 = 1;
    __m128 axis = xmm_0000000000000000000000003f800000;
    apArg1->m0 = hkbComputeRotationFromAxisAngleModifier_vftable;
    apArg1->m60 = g_vectorfConstants_32_m128_f32_0;
    (&apArg1->m70)[0] = axis;
    (&apArg1->m80)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_void

// @f4 0x141ece490
namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_hkbComputeRotationFromAxisAngleModifier {
struct ModifierObject;

void hkbNode_ctor_hkbNode(ModifierObject* self, const ModifierObject* source);

extern char hkbModifier_vftable;
extern char hkbComputeRotationFromAxisAngleModifier_vftable;

struct ModifierObject
{
    void* vtable;
    uint8_t unk08[0x50 - 0x08];
    uint8_t unk50;
    uint8_t unk51[0x60 - 0x51];
    __m128 unk60;
    __m128 unk70;
    uint32_t unk80;
};

ModifierObject* hkbComputeRotationFromAxisAngleModifier_ctor_hkbComputeRotationFromAxisAngleModifier(ModifierObject* self, const ModifierObject* source)
{
    hkbNode_ctor_hkbNode(self, source);
    self->vtable = &hkbModifier_vftable;
    self->unk50 = source->unk50;
    self->vtable = &hkbComputeRotationFromAxisAngleModifier_vftable;
    self->unk60 = source->unk60;
    self->unk70 = source->unk70;
    self->unk80 = source->unk80;
    return self;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_hkbComputeRotationFromAxisAngleModifier

// @f4 0x141ece4f0
namespace ns_hkbComputeRotationFromAxisAngleModifier_activate {
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct Object
{
    uint8_t unk00[0x60];
    __m128 field60;
};

void hkbComputeRotationFromAxisAngleModifier_activate(Object* object)
{
    object->field60 = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_activate

// @f4 0x141ece510
namespace ns_hkbComputeRotationFromAxisAngleModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbComputeRotationFromAxisAngleModifier_ctor_hkbComputeRotationFromAxisAngleModifier(uint64_t, uint64_t);

void hkbComputeRotationFromAxisAngleModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbComputeRotationFromAxisAngleModifier_ctor_hkbComputeRotationFromAxisAngleModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_cloneNode

// @f4 0x141ece560
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbComputeRotationFromAxisAngleModifier_modify {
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
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_modify
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ece5e0
namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag {
  int m_finishing;
};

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
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ece620
namespace ns_hkbComputeRotationFromAxisAngleModifier_operator_new {
// src: PC_PDB_2019 0x141ece620
// Havok's memory router keeps its heap allocator in a thread-local router; allocating an
// object goes straight to the allocator's block allocation entry point.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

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

// @f4 0x141ece650
namespace ns_hkbComputeRotationFromAxisAngleModifier_operator_delete {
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

void hkbComputeRotationFromAxisAngleModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_operator_delete

// @f4 0x141ece6a0
namespace ns_hkbComputeRotationFromAxisAngleModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_scalar_deleting_dtor
