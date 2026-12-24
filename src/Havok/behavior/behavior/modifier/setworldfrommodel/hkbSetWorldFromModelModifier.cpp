// Functions of Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5d20
namespace ns_hkbSetWorldFromModelModifier_ctor_void {
class hkbNode_ctor_hkbNodeType_ {
public:
    explicit hkbNode_ctor_hkbNodeType_(int nodeType) throw();
    virtual void Update();
private:
    unsigned char nodeState[0x48];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

extern const hkVector4f g_vectorfConstants_32_m128_f32_0;     // g_vectorfConstants[HK_QUADREAL_0001]
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;     // g_vectorfConstants[HK_QUADREAL_0]

// src: RTTI.
class hkbModifier : public hkbNode_ctor_hkbNodeType_ {
public:
    hkbModifier() throw() : hkbNode_ctor_hkbNodeType_(0x58), enabled(true) {}
    virtual void Update();
protected:
    hkBool enabled;               // 0x50
    char pad51[15];
};

// src: RTTI.
class hkbSetWorldFromModelModifier : public hkbModifier {
public:
    hkbSetWorldFromModelModifier() throw();
    virtual void Update();
private:
    hkVector4f m_translation;       // 0x60
    hkQuaternionf m_rotation;       // 0x70
    hkBool m_setTranslation;        // 0x80
    hkBool m_setRotation;           // 0x81
};

// src: PC_PDB_2019 0x141ef5d20
hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier() throw()
{
    m_translation = g_vectorfConstants_2_m128_f32_0;
    m_rotation.m_vec = g_vectorfConstants_32_m128_f32_0;
    m_setTranslation = true;
    m_setRotation = true;
}
}   // namespace ns_hkbSetWorldFromModelModifier_ctor_void

// @f4 0x141ef5d70
namespace ns_hkbSetWorldFromModelModifier_ctor_hkbSetWorldFromModelModifier {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbSetWorldFromModelModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor_hkbNode(void*, void*);

void* hkbSetWorldFromModelModifier_ctor(Object2* apArg1, Object* apArg2)
{
    hkbNode_ctor_hkbNode(apArg1, apArg2);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = hkbSetWorldFromModelModifier_vftable;
    hkString_memCpy(&apArg1->m60, &apArg2->m60, 0x22);
    return apArg1;
}
}   // namespace ns_hkbSetWorldFromModelModifier_ctor_hkbSetWorldFromModelModifier

// @f4 0x141ef5dd0
namespace ns_hkbSetWorldFromModelModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbSetWorldFromModelModifier_ctor(uint64_t, uint64_t);

void hkbSetWorldFromModelModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbSetWorldFromModelModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbSetWorldFromModelModifier_cloneNode

// @f4 0x141ef5e20
namespace ns_hkbSetWorldFromModelModifier_modify {
struct Object
{
    char pad00[0x60];
    __m128 unk60;
    __m128 unk70;
    uint8_t flag80;
    uint8_t flag81;
};

struct Target
{
    char pad00[0x14];
    int16_t offset;
};

void hkbSetWorldFromModelModifier_modify(Object* obj, void* unused, Target** targetPtr)
{
    if (obj->flag80 != 0)
    {
        Target* target = *targetPtr;
        __m128 value = obj->unk60;
        *(__m128*)((uint8_t*)target + target->offset) = value;
    }

    if (obj->flag81 != 0)
    {
        Target* target = *targetPtr;
        __m128 value = obj->unk70;
        *(__m128*)((uint8_t*)target + target->offset + 0x10) = value;
    }
}
}   // namespace ns_hkbSetWorldFromModelModifier_modify

// @f4 0x141ef5e60
namespace ns_hkbSetWorldFromModelModifier_predictiveModify {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void hkbSetWorldFromModelModifier_predictiveModify(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace ns_hkbSetWorldFromModelModifier_predictiveModify

// @f4 0x141ef5e70
namespace ns_hkbSetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef5e70

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_SET_WORLD_FROM_MODEL = 0x58
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbSetWorldFromModelModifier : public hkbModifier
{
public:
    hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_reserved[8];                 // 0x58
    float m_translation[4];             // 0x60
    float m_rotation[4];                // 0x70
    bool m_setTranslation;              // 0x80
    bool m_setRotation;                 // 0x81
};

hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_SET_WORLD_FROM_MODEL;
    }
}
}   // namespace ns_hkbSetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef5eb0
namespace ns_hkbSetWorldFromModelModifier_operator_new {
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
class hkbSetWorldFromModelModifier : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ef5eb0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbSetWorldFromModelModifier::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbSetWorldFromModelModifier_operator_new

// @f4 0x141ef5ee0
namespace ns_hkbSetWorldFromModelModifier_operator_delete {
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

void hkbSetWorldFromModelModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbSetWorldFromModelModifier_operator_delete

// @f4 0x141ef5f30
namespace ns_hkbSetWorldFromModelModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbSetWorldFromModelModifier_scalar_deleting_dtor
