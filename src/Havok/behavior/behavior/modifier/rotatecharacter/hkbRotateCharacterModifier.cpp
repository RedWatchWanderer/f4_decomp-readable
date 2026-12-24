// Functions of Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x141ef26b0
namespace ns_hkbRotateCharacterModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    int m5c; // +0x5c
    __m128 m60; // +0x60
    int m70; // +0x70
};


extern __m128 xmm_0000000000000000000000003f800000;
extern unsigned char hkbRotateCharacterModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbRotateCharacterModifier_ctor_void(Object* __restrict apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x57);
    apArg1->m50 = 1;
    apArg1->m0 = hkbRotateCharacterModifier_vftable;
    (&apArg1->m58)[0] = 0x42b40000;
    (&apArg1->m5c)[0] = 0x3f800000;
    apArg1->m60 = xmm_0000000000000000000000003f800000;
    (&apArg1->m70)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbRotateCharacterModifier_ctor_void

// @f4 0x141ef2700
namespace ns_hkbRotateCharacterModifier_ctor_hkbRotateCharacterModifier {
// Havok behaviour-graph value types (names and layouts from the 2019-10-20 PC build).
// src: PC_PDB_2019 0x141ef2700
struct hkStringPtr
{
    const char* m_stringAndFlag;
};

struct hkBool
{
    char m_bool;
};

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(hkVector4f const& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

class __declspec(align(8)) hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;   // 0x08
};

class hkbVariableBindingSet;

class __declspec(align(8)) hkbBindable : public hkReferencedObject
{
public:
    struct BindableArray
    {
        hkbBindable** m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    hkbVariableBindingSet* m_variableBindingSet;   // 0x10
    BindableArray m_cachedBindables;               // 0x18
    hkBool m_areBindablesCached;                   // 0x30
    hkBool m_hasEnableChanged;                     // 0x31
};

class hkbNodeInfo;

class hkbNode : public hkbBindable
{
protected:
    hkbNode(hkbNode const& other);
public:
    virtual ~hkbNode();
    unsigned __int64 m_userData;      // 0x30
    hkStringPtr m_name;               // 0x38
    unsigned __int16 m_id;            // 0x40
    signed char m_cloneState;         // 0x42
    unsigned char m_type;             // 0x43
    hkbNodeInfo* m_nodeInfo;          // 0x48
};

class __declspec(align(8)) hkbModifier : public hkbNode
{
protected:
    hkbModifier(hkbModifier const& other)
        : hkbNode(other)
        , m_enable(other.m_enable)
    {
    }
public:
    virtual ~hkbModifier();
    hkBool m_enable;             // 0x50
    hkBool m_padModifier[3];     // 0x51
};

class __declspec(align(16)) hkbRotateCharacterModifier : public hkbModifier
{
public:
    // src: PC_PDB_2019 0x141ef2700
    hkbRotateCharacterModifier(hkbRotateCharacterModifier const& that);
    virtual ~hkbRotateCharacterModifier();
    float m_degreesPerSecond;     // 0x58
    float m_speedMultiplier;      // 0x5C
    hkVector4f m_axisOfRotation;  // 0x60
    float m_angle;                // 0x70
};

// Copies a behaviour-graph modifier: the base node, the enable flag, the rotation
// speed, the axis and a zeroed angle.
hkbRotateCharacterModifier::hkbRotateCharacterModifier(hkbRotateCharacterModifier const& that)
    : hkbModifier(that)
    , m_degreesPerSecond(that.m_degreesPerSecond)
    , m_speedMultiplier(that.m_speedMultiplier)
{
    m_axisOfRotation = that.m_axisOfRotation;
    m_angle = 0.0f;
}
}   // namespace ns_hkbRotateCharacterModifier_ctor_hkbRotateCharacterModifier

// @f4 0x141ef2760
namespace ns_hkbRotateCharacterModifier_activate {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    int m70; // +0x70
};


void hkbRotateCharacterModifier_activate(Object* apArg1)
{
    apArg1->m70 = 0;
}
}   // namespace ns_hkbRotateCharacterModifier_activate

// @f4 0x141ef2770
#pragma push_macro("HK_FLOAT_DEG_TO_RAD")
namespace ns_hkbRotateCharacterModifier_update {
#define HK_FLOAT_DEG_TO_RAD 0.01745329251994329576923690768489f

class hkbContext;

class hkbModifier {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void update(const hkbContext& context, float timestep);
    char pad[0x58 - 8];
};

class hkbRotateCharacterModifier : public hkbModifier {
public:
    virtual void update(const hkbContext& context, float timestep);
    float m_degreesPerSecond;
    float m_speedMultiplier;
    float m_axisOfRotation[4];   // 0x60 hkVector4f
    float m_angle;
};

// src: PC_PDB_2019 0x141ef2770
void hkbRotateCharacterModifier::update(const hkbContext& context, float timestep)
{
    m_angle = m_degreesPerSecond * HK_FLOAT_DEG_TO_RAD * m_speedMultiplier * timestep;
}
}   // namespace ns_hkbRotateCharacterModifier_update
#pragma pop_macro("HK_FLOAT_DEG_TO_RAD")

// @f4 0x141ef27a0
namespace ns_hkbRotateCharacterModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbRotateCharacterModifier_ctor_hkbRotateCharacterModifier(uint64_t, uint64_t);

void hkbRotateCharacterModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  hkbRotateCharacterModifier_ctor_hkbRotateCharacterModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbRotateCharacterModifier_cloneNode

// @f4 0x141ef27f0
namespace ns_hkbRotateCharacterModifier_modify {
class hkVector4f { public: float v[4]; };
class hkQsTransformf { public: float v[12]; };

struct OffsetBlock
{
    char pad00[0x14];
    int16_t offset;                     // 0x14: data lives at (this + offset)
};

struct PoseHolder
{
    char pad00[0x40];
    char* pose;                         // 0x40
};

struct hkbCharacter
{
    char pad00[0x30];
    OffsetBlock** ppRootTransform;      // 0x30
    char pad38[0x78 - 0x38];
    PoseHolder* poseHolder;             // 0x78
};

struct hkbContext
{
    hkbCharacter* m_character;
};

struct hkbGeneratorOutput
{
    OffsetBlock* m_tracks;
};

class hkbRotateCharacterModifier;

class hkbRotateCharacterModifierUtils
{
public:
    static void modifyInternal(hkbRotateCharacterModifier& modifier, const hkQsTransformf& worldFromModel, const hkVector4f& axis, hkQsTransformf& out, float deltaTime);
};

class hkbModifier
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);   // 0xb8
};

class hkbRotateCharacterModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141ef27f0
void hkbRotateCharacterModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbCharacter* character = context.m_character;
    OffsetBlock* tracks = inOut.m_tracks;
    OffsetBlock* root = *character->ppRootTransform;
    hkQsTransformf& out = *(hkQsTransformf*)((char*)tracks + tracks->offset);
    const hkQsTransformf& transform = *(const hkQsTransformf*)((char*)root + root->offset);
    const hkVector4f& axis = *(const hkVector4f*)(character->poseHolder->pose + 0x40);
    hkbRotateCharacterModifierUtils::modifyInternal(*this, transform, axis, out, 0.0f);
}
}   // namespace ns_hkbRotateCharacterModifier_modify

// @f4 0x141ef2840
namespace ns_hkbRotateCharacterModifier_predictiveModify {
extern "C" void hkbRotateCharacterModifierUtils_modifyInternal(void*, void*, void*, void*, float);

struct Ctx { void* character; };
struct Out { void* data; };
struct Helper { char pad[0x14]; short off; };
struct Char { char pad[0x30]; void* p30; char pad2[0x40]; void* p78; };
struct Mod { char pad[0x60]; float axis[4]; void predictiveModify(const Ctx&, Out&, float); };

// src: PC_PDB_2019 0x141ef2840
void Mod::predictiveModify(const Ctx& ctx, Out& out, float t)
{
    Char* ch = (Char*)ctx.character;
    Helper* h1 = (Helper*)out.data;
    float tsave = t;
    short o1 = h1->off;
    void** pp = *(void***)((char*)ch + 0x30);
    Helper* h2 = (Helper*)*pp;
    void* p78 = *(void**)((char*)ch + 0x78);
    void* p9 = (char*)h1 + o1;
    void* p8base = *(void**)((char*)p78 + 0x40);
    short o2 = h2->off;
    void* p8 = (char*)p8base + 0x40;
    void* pdx = (char*)h2 + o2;
    hkbRotateCharacterModifierUtils_modifyInternal(this, pdx, p8, p9, tsave);
}
}   // namespace ns_hkbRotateCharacterModifier_predictiveModify

// @f4 0x141ef2890
namespace ns_hkbRotateCharacterModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 141ef2890 hkbRotateCharacterModifier::hkbRotateCharacterModifier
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
class hkbRotateCharacterModifier : public hkbModifier {
public:
  virtual ~hkbRotateCharacterModifier();
  hkbRotateCharacterModifier(hkFinishLoadedObjectFlag f);
};
hkbRotateCharacterModifier::hkbRotateCharacterModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x57;
}
}   // namespace ns_hkbRotateCharacterModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef28d0
namespace ns_hkbRotateCharacterModifier_operator_new {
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

void hkbRotateCharacterModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbRotateCharacterModifier_operator_new

// @f4 0x141ef2900
namespace ns_hkbRotateCharacterModifier_operator_delete {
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

void hkbRotateCharacterModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbRotateCharacterModifier_operator_delete

// @f4 0x141ef2950
namespace ns_hkbRotateCharacterModifier_scalar_deleting_dtor {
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
}   // namespace ns_hkbRotateCharacterModifier_scalar_deleting_dtor
