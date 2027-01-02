// Functions of Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ef63f0  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.cpp:23
namespace ns_hkbTransformVectorModifier_ctor {
struct hkbTransformVectorModifier;

struct hkbTransformVectorModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0xf];
    __m128 m_rotation; // +0x60
    __m128 m_translation; // +0x70
    __m128 m_vectorIn; // +0x80
    __m128 m_vectorOut; // +0x90
    int ma0; // +0xa0
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbTransformVectorModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbTransformVectorModifier_ctor(hkbTransformVectorModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_TRANSFORM_VECTOR_MODIFIER);
    apArg1->m_enable = 1;
    apArg1->m0 = hkbTransformVectorModifier_vftable;
    apArg1->m_rotation = g_vectorfConstants_32_m128_f32_0;
    apArg1->m_translation = g_vectorfConstants_2_m128_f32_0;
    apArg1->m_vectorIn = g_vectorfConstants_2_m128_f32_0;
    apArg1->m_vectorOut = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->ma0)[0] = 0x10000;
    return apArg1;
}
}   // namespace ns_hkbTransformVectorModifier_ctor

// @f4 0x141ef6460  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.cpp:28
namespace ns_hkbTransformVectorModifier_ctor_2 {
extern "C" uint8_t hkbModifier_vftable;
extern "C" uint8_t hkbTransformVectorModifier_vftable;

void hkbNode_ctor(void* dest, const void* source);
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
    __m128 m_vectorOut;
    uint32_t unk40;
};

struct hkbTransformVectorModifier {
    void* vtable;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint8_t m_enable;
    uint8_t unk51;
    uint16_t unk52;
    uint32_t unk54;
    uint64_t unk58;
    Data data;
};

void* hkbTransformVectorModifier_ctor_2(hkbTransformVectorModifier* dest, const hkbTransformVectorModifier& that)
{
    hkbNode_ctor(dest, &that);
    dest->vtable = &hkbModifier_vftable;
    dest->m_enable = that.m_enable;
    dest->vtable = &hkbTransformVectorModifier_vftable;
    hkString_memCpy(&dest->data, &that.data, 0x44);
    dest->data.m_vectorOut = _mm_setzero_ps();
    return dest;
}
}   // namespace ns_hkbTransformVectorModifier_ctor_2

// @f4 0x141ef64d0  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.cpp:45
namespace ns_hkbTransformVectorModifier_activate {
struct LocalObject;

struct hkbTransformVectorModifier
{
    uint8_t unk00[0x90];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    uint8_t unkA0[2];
    uint8_t flagA2;
};
void hkbTransformVectorModifierUtils_modifyInternal(LocalObject*);

void hkbTransformVectorModifier_activate(hkbTransformVectorModifier* object)
{
    if (object->flagA2 != 0)
    {
        hkbTransformVectorModifierUtils_modifyInternal((LocalObject*)object);
        return;
    }
    __m128 zero = _mm_setzero_ps();
    *(__m128*)&object->unk90 = zero;
}
}   // namespace ns_hkbTransformVectorModifier_activate

// @f4 0x141ef64f0  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.cpp:57
namespace ns_hkbTransformVectorModifier_cloneNode {
struct hkMemoryRouter
{
    char pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbTransformVectorModifier_ctor_2(uint64_t, uint64_t);

void hkbTransformVectorModifier_cloneNode(uint64_t self)
{
  int64_t value1 = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  value1 = (uint64_t)(reinterpret_cast<hkMemoryRouter*>(value1)->m_heap)->blockAlloc(0xb0);
  if (value1 == 0) {
    return;
  }
  hkbTransformVectorModifier_ctor_2((uint64_t)(value1), self);
}
}   // namespace ns_hkbTransformVectorModifier_cloneNode

// @f4 0x141ef6540  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.cpp:62
namespace ns_hkbTransformVectorModifier_modify {
struct hkbTransformVectorModifier {
    char pad00[0xa3];
    uint8_t m_computeOnModify;
};

void hkbTransformVectorModifierUtils_modifyInternal(hkbTransformVectorModifier* object);

void hkbTransformVectorModifier_modify(hkbTransformVectorModifier* object)
{
    if (object->m_computeOnModify != 0)
        hkbTransformVectorModifierUtils_modifyInternal(object);
}
}   // namespace ns_hkbTransformVectorModifier_modify

// @f4 0x141ef6560  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.cpp:37
// src: PC_PDB_2019 0x141ef6560




class hkbVariableBindingSet;
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    hkbVariableBindingSet* m_variableBindingSet;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_type;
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
        m_type = 0x5A;
}

// @f4 0x141ef65a0  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.h:23
namespace ns_hkbTransformVectorModifier_operator_new {
// src: PC_PDB_2019 0x141ef65a0
// Allocates the modifier from the heap allocator of the calling thread's
// memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index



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

// @f4 0x141ef65d0  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifier.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbTransformVectorModifier_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141ef6620
namespace ns_hkbTransformVectorModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbTransformVectorModifier_scalar_deleting_dtor
