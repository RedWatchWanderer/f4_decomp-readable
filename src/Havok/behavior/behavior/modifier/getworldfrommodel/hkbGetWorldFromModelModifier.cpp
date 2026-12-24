// Functions of Havok/behavior/behavior/modifier/getworldfrommodel/hkbGetWorldFromModelModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141edee70
namespace ns_hkbGetWorldFromModelModifier_ctor {
// src: PC_PDB_2019 0x141edee70 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char hkbGetWorldFromModelModifier_vftable[];

extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
void* hkbNode_ctor_hkbNodeType(void* self, hkbNodeType);

class hkbGetWorldFromModelModifier
{
public:
    hkbGetWorldFromModelModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0xf];
    struct { __m128 unk00; } m_translationOut;   // 60 hkVector4f
    struct { __m128 unk00; } m_rotationOut;   // 70 hkQuaternionf
};

hkbGetWorldFromModelModifier::hkbGetWorldFromModelModifier()
{
    hkbNode_ctor_hkbNodeType(this, (hkbNodeType)0x4d);
    unk50 = (uint8_t)0x1;
    ((void**)this)[0] = (void*)hkbGetWorldFromModelModifier_vftable;
    m_translationOut.unk00 = g_vectorfConstants_2_m128_f32_0;
    m_rotationOut.unk00 = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkbGetWorldFromModelModifier_ctor

// @f4 0x141edeec0
namespace ns_hkbGetWorldFromModelModifier_ctor_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbGetWorldFromModelModifier_vftable[];
void hkbNode_ctor(void*, void*);

void* hkbGetWorldFromModelModifier_ctor(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor(apArg1, apArg2);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = hkbGetWorldFromModelModifier_vftable;
    apArg1->m60 = g_vectorfConstants_2_m128_f32_0;
    apArg1->m70 = g_vectorfConstants_32_m128_f32_0;
    return apArg1;
}
}   // namespace ns_hkbGetWorldFromModelModifier_ctor_2

// @f4 0x141edef20
namespace ns_hkbGetWorldFromModelModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbGetWorldFromModelModifier_ctor(uint64_t, uint64_t);

void hkbGetWorldFromModelModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  hkbGetWorldFromModelModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbGetWorldFromModelModifier_cloneNode

// @f4 0x141edef70
namespace ns_hkbGetWorldFromModelModifier_modify {
// src: PC_PDB_2019 0x141edef70

class hkbContext;

// A block of four floats the pose carries.
__declspec(align(16)) struct PoseBlock
{
    float m_values[4]; // 0x00
};

// The pose header: the byte offset of the block this modifier reads.
struct PoseHeader
{
    unsigned char unknown_00[0x14]; // 0x00
    short m_blockOffset;            // 0x14
};

class hkbGeneratorOutput
{
public:
    PoseHeader* m_pPose; // 0x00
};

class hkbGetWorldFromModelModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

private:
    unsigned char unknown_08[0x58]; // 0x00: state after the vfptr
    PoseBlock m_world;              // 0x60
    PoseBlock m_model;              // 0x70
};

// Takes the world and model blocks the pose points at.
void hkbGetWorldFromModelModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    _mm_store_ps(m_world.m_values,
                 _mm_load_ps(reinterpret_cast<float const*>(reinterpret_cast<char const*>(output.m_pPose) + output.m_pPose->m_blockOffset)));
    _mm_store_ps(m_model.m_values,
                 _mm_load_ps(reinterpret_cast<float const*>(reinterpret_cast<char const*>(output.m_pPose) + output.m_pPose->m_blockOffset + 0x10)));
}
}   // namespace ns_hkbGetWorldFromModelModifier_modify

// @f4 0x141edefa0
namespace ns_hkbGetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 141edefa0 hkbGetWorldFromModelModifier::hkbGetWorldFromModelModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbGetWorldFromModelModifier : public hkbModifier {
public:
  virtual ~hkbGetWorldFromModelModifier();
  hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag f);
};
hkbGetWorldFromModelModifier::hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x4d;
}
}   // namespace ns_hkbGetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141edefe0
namespace ns_hkbGetWorldFromModelModifier_operator_new {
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

void hkbGetWorldFromModelModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbGetWorldFromModelModifier_operator_new

// @f4 0x141edf010
namespace ns_hkbGetWorldFromModelModifier_operator_delete {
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

void hkbGetWorldFromModelModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbGetWorldFromModelModifier_operator_delete

// @f4 0x141edf060
namespace ns_hkbGetWorldFromModelModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGetWorldFromModelModifier_scalar_deleting_dtor
