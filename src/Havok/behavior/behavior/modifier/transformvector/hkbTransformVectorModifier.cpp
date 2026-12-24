// Functions of Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef63f0
namespace ns_hkbTransformVectorModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    int ma0; // +0xa0
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbTransformVectorModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbTransformVectorModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x5a);
    apArg1->m50 = 1;
    apArg1->m0 = hkbTransformVectorModifier_vftable;
    apArg1->m60 = g_vectorfConstants_32_m128_f32_0;
    apArg1->m70 = g_vectorfConstants_2_m128_f32_0;
    apArg1->m80 = g_vectorfConstants_2_m128_f32_0;
    apArg1->m90 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->ma0)[0] = 0x10000;
    return apArg1;
}
}   // namespace ns_hkbTransformVectorModifier_ctor_void

// @f4 0x141ef6460
namespace ns_hkbTransformVectorModifier_ctor_hkbTransformVectorModifier {
extern "C" uint8_t hkbModifier_vftable;
extern "C" uint8_t hkbTransformVectorModifier_vftable;

void hkbNode_ctor_hkbNode(void* dest, const void* source);
void hkString_memCpy(void* dest, const void* source, size_t count);

struct Data {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    __m128 vec;
    uint32_t unk40;
};

struct Object {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t flag;
    uint8_t unk51;
    uint16_t unk52;
    uint32_t unk54;
    uint64_t unk58;
    Data data;
};

void* hkbTransformVectorModifier_ctor_hkbTransformVectorModifier(Object* dest, const Object* source)
{
    hkbNode_ctor_hkbNode(dest, source);
    dest->vtable = &hkbModifier_vftable;
    dest->flag = source->flag;
    dest->vtable = &hkbTransformVectorModifier_vftable;
    hkString_memCpy(&dest->data, &source->data, 0x44);
    dest->data.vec = _mm_setzero_ps();
    return dest;
}
}   // namespace ns_hkbTransformVectorModifier_ctor_hkbTransformVectorModifier

// @f4 0x141ef64d0
namespace ns_hkbTransformVectorModifier_activate {
struct Object_141ef6540;

struct Object_141ef64d0
{
    uint8_t unk00[0x90];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    uint8_t unkA0[2];
    uint8_t flagA2;
};
void hkbTransformVectorModifierUtils_modifyInternal(Object_141ef6540*);

void hkbTransformVectorModifier_activate(Object_141ef64d0* object)
{
    if (object->flagA2 != 0)
    {
        hkbTransformVectorModifierUtils_modifyInternal((Object_141ef6540*)object);
        return;
    }
    __m128 zero = _mm_setzero_ps();
    *(__m128*)&object->unk90 = zero;
}
}   // namespace ns_hkbTransformVectorModifier_activate

// @f4 0x141ef64f0
namespace ns_hkbTransformVectorModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbTransformVectorModifier_ctor_hkbTransformVectorModifier(uint64_t, uint64_t);

void hkbTransformVectorModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  hkbTransformVectorModifier_ctor_hkbTransformVectorModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbTransformVectorModifier_cloneNode

// @f4 0x141ef6540
namespace ns_hkbTransformVectorModifier_modify {
struct Object_141ef6540 {
    char pad00[0xa3];
    uint8_t flag;
};

void hkbTransformVectorModifierUtils_modifyInternal(Object_141ef6540* object);

void hkbTransformVectorModifier_modify(Object_141ef6540* object)
{
    if (object->flag != 0)
        hkbTransformVectorModifierUtils_modifyInternal(object);
}
}   // namespace ns_hkbTransformVectorModifier_modify

// @f4 0x141ef6560
namespace ns_hkbTransformVectorModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef6560

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkVector4f
{
public:
    float m_quad[4];
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    void* m_unk10;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_nodeType;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    unsigned char m_unk44[0x1C];
};

class hkbTransformVectorModifier : public hkbModifier
{
public:
    hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag);

    hkQuaternionf m_rotation;
    hkVector4f m_translation;
    hkVector4f m_vectorIn;
    hkVector4f m_vectorOut;
    bool m_rotateOnly;
    bool m_inverse;
    bool m_computeOnActivate;
    bool m_computeOnModify;
};

hkbTransformVectorModifier::hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x5A;
}
}   // namespace ns_hkbTransformVectorModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef65a0
namespace ns_hkbTransformVectorModifier_operator_new {
// src: PC_PDB_2019 0x141ef65a0
// Allocates the modifier from the heap allocator of the calling thread's
// memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);   // +0x08
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// src: PC_PDB_2019, Havok Behavior (hkbTransformVectorModifier.obj)
class hkbTransformVectorModifier
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkbTransformVectorModifier::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
}
}   // namespace ns_hkbTransformVectorModifier_operator_new

// @f4 0x141ef65d0
namespace ns_hkbTransformVectorModifier_operator_delete {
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

void hkbTransformVectorModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbTransformVectorModifier_operator_delete

// @f4 0x141ef6620
namespace ns_hkbTransformVectorModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbTransformVectorModifier_scalar_deleting_dtor
