// Functions of Havok/behavior/utilities/modifier/computeworldfrommodel/hkbComputeWorldFromModelModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f49290
namespace ns_hkbComputeWorldFromModelModifier_ctor_void {
enum hkbNodeType { HKB_NODE_TYPE_COMPUTE_WORLD_FROM_MODEL_MODIFIER = 0x67 };
class hkBool {
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    char m_bool;
};
class hkbNode {
public:
    hkbNode(hkbNodeType type);
    virtual ~hkbNode();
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
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}
    hkBool m_enable;   // 50
    uint8_t unk51;
    uint16_t unk52;
    uint32_t unk54;
};
class hkbComputeWorldFromModelModifier : public hkbModifier {
public:
    hkbComputeWorldFromModelModifier();
    virtual ~hkbComputeWorldFromModelModifier();
    short m_poseMatchingRootBoneIndex;      // 58
    short m_poseMatchingOtherBoneIndex;     // 5a
    short m_poseMatchingAnotherBoneIndex;   // 5c
};

// src: PC_PDB_2019 0x141f49290
hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier()
    : hkbModifier(HKB_NODE_TYPE_COMPUTE_WORLD_FROM_MODEL_MODIFIER), m_poseMatchingRootBoneIndex(-1), m_poseMatchingOtherBoneIndex(-1), m_poseMatchingAnotherBoneIndex(-1) {}
}   // namespace ns_hkbComputeWorldFromModelModifier_ctor_void

// @f4 0x141f492d0
namespace ns_hkbComputeWorldFromModelModifier_cloneNode {
// src: PC_PDB_2019 0x141f492d0
class hkbBehaviorGraph;

class hkbNode
{
public:
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;
};

class hkbModifier : public hkbNode
{
};

class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const override;
};

// src: PC_PDB_2019 0x141f492d0
hkbNode* hkbComputeWorldFromModelModifier::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
    return hkbNode::cloneNode(rootBehavior);
}
}   // namespace ns_hkbComputeWorldFromModelModifier_cloneNode

// @f4 0x141f49820
namespace ns_hkbComputeWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f49820

// The finish-loaded-object flag Havok passes to constructors when an object
// is built from a packfile.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// A behavior graph node. Only the layout and the constructor are needed here.
class hkbNode
{
public:
    virtual ~hkbNode();

    hkbNode(hkFinishLoadedObjectFlag flag);

    int    m_unk08;
    int    m_unk0C;
    void*  m_unk10;
    void*  m_unk18;
    int    m_unk20;
    int    m_unk24;
    short  m_unk28;
    short  m_unk2A;
    int    m_unk2C;
    void*  m_unk30;
    void*  m_name;       // 0x38
    short  m_unk40;
    char   m_unk42;
    char   m_nodeType;   // 0x43
    int    m_unk44;
    void*  m_unk48;
};

// A behavior modifier (hkbNode plus the enable flag).
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    char m_enable;       // 0x50
    int  m_unk54;
};

// The computed-world modifier: the indices of the bones used for pose
// matching, all filled in when the object is loaded.
class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    short m_poseMatchingRootBoneIndex;      // 0x58
    short m_poseMatchingOtherBoneIndex;     // 0x5A
    short m_poseMatchingAnotherBoneIndex;   // 0x5C
};

hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x67;
}
}   // namespace ns_hkbComputeWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f49860
namespace ns_hkbComputeWorldFromModelModifier_operator_delete {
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

void hkbComputeWorldFromModelModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbComputeWorldFromModelModifier_operator_delete

// @f4 0x141f498b0
namespace ns_hkbComputeWorldFromModelModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeWorldFromModelModifier_scalar_deleting_dtor
