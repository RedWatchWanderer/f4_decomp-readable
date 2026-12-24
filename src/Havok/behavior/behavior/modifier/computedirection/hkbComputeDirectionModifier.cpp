// Functions of Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ece160
namespace ns_hkbComputeDirectionModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    void* m80; // +0x80
    void* m88; // +0x88
    unsigned short m90; // +0x90
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern unsigned char hkbComputeDirectionModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbComputeDirectionModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x44);
    apArg1->m50 = 1;
    apArg1->m0 = hkbComputeDirectionModifier_vftable;
    apArg1->m60 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m70)[0] = g_vectorfConstants_2_m128_f32_0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace ns_hkbComputeDirectionModifier_ctor_void

// @f4 0x141ece1c0
namespace ns_hkbComputeDirectionModifier_ctor_hkbComputeDirectionModifier {
// Stand-in for the Havok object layout (src: PC_PDB_2019 0x141ece1c0).
// Offsets match hkbComputeDirectionModifier: base data, one modifier byte at
// +0x50, then the copy-constructed fields from +0x60 onward.
struct __declspec(align(16)) Ctx {
    char m_base[0x50];
    unsigned char m_modifierFlag;
    char m_pad[0x0f];
    __m128 m_pointIn;
    __m128 m_pointOut;
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    unsigned char m_reverseGroundAngle;
    unsigned char m_reverseUpAngle;
    unsigned char m_projectPoint;
    unsigned char m_normalizePoint;
    unsigned char m_computeOnlyOnce;
    unsigned char m_computedOutput;
};

extern "C" {
    extern char hkbModifier_vftable[];
    extern char hkbComputeDirectionModifier_vftable[];
    extern const __m128 g_vectorfConstants_2_m128_f32_0;
    void hkbNode_ctor_hkbNode(void* self, const void* that);
    void hkString_memCpy(void* dst, const void* src, int count);
}

extern "C" Ctx* hkbComputeDirectionModifier_ctor_hkbComputeDirectionModifier(Ctx* self, const Ctx* that)
{
    hkbNode_ctor_hkbNode(self, that);
    *(char**)self = hkbModifier_vftable;
    self->m_modifierFlag = that->m_modifierFlag;
    *(char**)self = hkbComputeDirectionModifier_vftable;

    self->m_pointIn = that->m_pointIn;
    _mm_store_ps((float*)&self->m_pointOut, _mm_load_ps((const float*)&g_vectorfConstants_2_m128_f32_0));
    self->m_groundAngleOut = 0.0f;
    self->m_upAngleOut = 0.0f;
    self->m_computedOutput = 0;
    hkString_memCpy(&self->m_verticalOffset, &that->m_verticalOffset, 9);
    return self;
}
}   // namespace ns_hkbComputeDirectionModifier_ctor_hkbComputeDirectionModifier

// @f4 0x141ece240
namespace ns_hkbComputeDirectionModifier_activate {
struct hkbContext;

struct hkVector4f
{
    __m128 v;
};

typedef uint8_t hkBool;

struct hkbModifier
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
    uint64_t g;
    uint64_t h;
    uint64_t i;
    uint64_t j;
    uint64_t k;
    uint64_t l;
};

struct hkbComputeDirectionModifier : hkbModifier
{
    hkVector4f m_pointIn;
    hkVector4f m_pointOut;
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    hkBool m_reverseGroundAngle;
    hkBool m_reverseUpAngle;
    hkBool m_projectPoint;
    hkBool m_normalizePoint;
    hkBool m_computeOnlyOnce;
    hkBool m_computedOutput;

    void activate(const hkbContext& context);
};

void hkbComputeDirectionModifier::activate(const hkbContext& context)
{
    m_groundAngleOut = 0.0f;
    m_upAngleOut = 0.0f;
    m_pointOut.v = _mm_setzero_ps();
    (&m_computedOutput)[0] = false;
}
}   // namespace ns_hkbComputeDirectionModifier_activate

// @f4 0x141ece260
namespace ns_hkbComputeDirectionModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbComputeDirectionModifier_ctor_hkbComputeDirectionModifier(uint64_t, uint64_t);

void hkbComputeDirectionModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  hkbComputeDirectionModifier_ctor_hkbComputeDirectionModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbComputeDirectionModifier_cloneNode

// @f4 0x141ece2b0
namespace ns_hkbComputeDirectionModifier_modify {
struct Core
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Core* core;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    Inner* inner;
};

void hkbComputeDirectionModifierUtils_modifyInternal(void* self, void* first, void* second, void* third, void* fourth);

void hkbComputeDirectionModifier_modify(void* firstArg, Outer** holder, void* thirdArg)
{
    Outer* outer = *holder;
    Inner* inner = outer->inner;
    Core* core = inner->core;
    hkbComputeDirectionModifierUtils_modifyInternal((uint8_t*)core + 0x40, (uint8_t*)core + 0x50, (uint8_t*)core + 0x60, thirdArg, firstArg);
}
}   // namespace ns_hkbComputeDirectionModifier_modify

// @f4 0x141ece2f0
namespace ns_hkbComputeDirectionModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 141ece2f0 hkbComputeDirectionModifier::hkbComputeDirectionModifier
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
class hkbComputeDirectionModifier : public hkbModifier {
public:
  virtual ~hkbComputeDirectionModifier();
  hkbComputeDirectionModifier(hkFinishLoadedObjectFlag f);
};
hkbComputeDirectionModifier::hkbComputeDirectionModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x44;
}
}   // namespace ns_hkbComputeDirectionModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ece330
namespace ns_hkbComputeDirectionModifier_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbComputeDirectionModifier : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ece330 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbComputeDirectionModifier::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbComputeDirectionModifier_operator_new

// @f4 0x141ece360
namespace ns_hkbComputeDirectionModifier_operator_delete {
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

void hkbComputeDirectionModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbComputeDirectionModifier_operator_delete

// @f4 0x141ece3b0
namespace ns_hkbComputeDirectionModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeDirectionModifier_scalar_deleting_dtor
