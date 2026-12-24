// Functions of Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141f6fd90
namespace ns_BSOffsetAnimationGenerator_ctor_void {
// src: RTTI (BSOffsetAnimationGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0x12, the offset-animation data part (stored before the final vtable, so it is a
// base), two empty arrays, an empty frame range, flag word 1, and the node flags at +0x30 cleared.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member
{
    Member() { hkbGeneratorPartitionInfo_ctor_void(); }
    void hkbGeneratorPartitionInfo_ctor_void() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member unk50;          // 50
    void* unk78;                    // 78
};

// The offset data part of the generator: the animation generator, the offset clip and the playback rate.
struct OffsetData
{
    OffsetData() : animationGenerator(0), offsetClip(0), unkA8(0), rate(1.0f) {}

    char unk80[0x90 - 0x80];
    void* animationGenerator;   // 90
    char unk98[0xa0 - 0x98];
    void* offsetClip;           // a0
    void* unkA8;                // a8
    float rate;                 // b0
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f6fd90
{
    hkArray141f6fd90() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct State
{
    State() : active(true), unkE1(false) {}

    bool active;                         // 00
    bool unkE1;                          // 01
};

// src: RTTI (BSOffsetAnimationGenerator)
class BSOffsetAnimationGenerator : public hkbGenerator, public OffsetData
{
public:
    BSOffsetAnimationGenerator();
    virtual ~BSOffsetAnimationGenerator();

    hkArray141f6fd90<float> offsets;     // b8
    hkArray141f6fd90<float> times;       // c8
    int32_t currentFrame;                // d8
    int32_t lastFrame;                   // dc
    State state;                // e0
};

BSOffsetAnimationGenerator::BSOffsetAnimationGenerator()
    : hkbGenerator(0x12), currentFrame(0), lastFrame(-1)
{
    flags = 0;
}
}   // namespace ns_BSOffsetAnimationGenerator_ctor_void

// @f4 0x141f6fe40
namespace ns_BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag {
extern const void* hkbGenerator_vftable[];
extern const void* BSOffsetAnimationGenerator_vftable[];

struct hkFinishLoadedObjectFlag
{
    int finishing;
};

struct OffsetAnimationGenerator;
void hkbNode_ctor_hkFinishLoadedObjectFlag(OffsetAnimationGenerator* generator, hkFinishLoadedObjectFlag flag);
void hkbGeneratorPartitionInfo_ctor_void(void* object);

struct GeneratorArray
{
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void Init()
    {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OffsetAnimationGenerator
{
    const void* const* vtable;
    uint8_t unk08[0x28];
    void* unk30;
    uint8_t unk38[0xb];
    uint8_t unk43;
    uint8_t unk44[0xc];
    void* unk50;
    uint8_t unk58[0x60];
    GeneratorArray unkB8;
    GeneratorArray unkC8;
    uint32_t unkD8;
    uint32_t unkDC;
    bool unkE0;
    bool unkE1;

    OffsetAnimationGenerator* BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag);
};

OffsetAnimationGenerator* OffsetAnimationGenerator::BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
    vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&unk50);
    vtable = BSOffsetAnimationGenerator_vftable;
    unkB8.Init();
    unkC8.Init();
    unkD8 = 0;
    unkDC = 0xffffffff;
    unkE0 = true;
    unkE1 = false;
    void** slot = &unk30;
    *slot = 0;
    if (flag.finishing)
        unk43 = 0x12;
    return this;
}
}   // namespace ns_BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f6fee0
namespace ns_BSOffsetAnimationGenerator_activate {
void BSOffsetAnimationGenerator_SetupOffset();

void BSOffsetAnimationGenerator_activate(void)
{
    BSOffsetAnimationGenerator_SetupOffset();
    return;
}
}   // namespace ns_BSOffsetAnimationGenerator_activate

// @f4 0x141f6fef0
namespace ns_BSOffsetAnimationGenerator_deactivate {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsD0AndC0AndE1(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 208) = 0;
    *reinterpret_cast<uint32_t*>(fields + 192) = 0;
    fields[225] = 0;
}
}   // namespace ns_BSOffsetAnimationGenerator_deactivate

// @f4 0x141f6ff10
namespace ns_BSOffsetAnimationGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSOffsetAnimationGenerator_ctor_BSOffsetAnimationGenerator(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xf0);
    return mem ? BSOffsetAnimationGenerator_ctor_BSOffsetAnimationGenerator(mem, arg) : 0;
}
}   // namespace ns_BSOffsetAnimationGenerator_cloneNode

// @f4 0x141f6ff60
namespace ns_BSOffsetAnimationGenerator_getMaxNumChildren {
void GetNumberOfChildren();

void BSOffsetAnimationGenerator_getMaxNumChildren(void)
{
    GetNumberOfChildren();
    return;
}
}   // namespace ns_BSOffsetAnimationGenerator_getMaxNumChildren

// @f4 0x141f6ff70
namespace ns_BSOffsetAnimationGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
struct ChildrenInfo {
  hkArray<hkbNodeChildInfo> &m_childInfos;
};
class BSOffsetAnimationGenerator {
public:
  char m_pad0[0x90];
  hkbNode *m_generator;
  char m_pad1[0xa0 - 0x98];
  hkbNode *m_offsetGenerator;
};
extern int GetNumberOfChildren(BSOffsetAnimationGenerator &arOffsetGen, int aFlags);
// src: PC_PDB_2019 0x141f6ff70
void BSOffsetAnimationGenerator_getChildren(BSOffsetAnimationGenerator *self, int flags, ChildrenInfo &childrenInfo) {
  int numChildren = GetNumberOfChildren(*self, flags);
  childrenInfo.m_childInfos.setSize(numChildren);
  childrenInfo.m_childInfos[0].m_node = self->m_generator;
  childrenInfo.m_childInfos[0].m_syncToParent = true;
  if (numChildren > 1) {
    childrenInfo.m_childInfos[1].m_node = self->m_offsetGenerator;
    childrenInfo.m_childInfos[1].m_syncToParent = false;
  }
}
}   // namespace ns_BSOffsetAnimationGenerator_getChildren
