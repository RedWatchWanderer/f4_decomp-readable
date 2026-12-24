// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418cb3e0
namespace ns_hkbBlenderGenerator_ctor_void {
extern "C" void* hkbGenerator_vftable;
extern "C" void* hkbBlenderGenerator_vftable;
void hkbNode_ctor_hkbNodeType(void*, int);
void hkbGeneratorPartitionInfo_ctor_void(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad08[0x48];

    hkbNode(int type)
    {
        hkbNode_ctor_hkbNodeType(this, type);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        hkbGeneratorPartitionInfo_ctor_void(this);
    }
};

struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m78;
    uint8_t pad80[0x8];

    hkbGenerator(int type)
        : hkbNode(type)
        , m_partitionInfo((vftable = &hkbGenerator_vftable, 0))
    {
        m78 = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct M9C {
    uint8_t v;
    M9C() : v(0) {}
};

struct MDC {
    uint16_t v;
    MDC() : v(0) {}
};

struct hkbBlenderGenerator_ctor_void : hkbGenerator {
    void* m88;
    int32_t m90;
    float m94;
    int16_t m98;
    uint16_t m9a;
    M9C m9c;
    hkArray ma0;
    hkArray mb0;
    hkArray mc0;
    void* md0;
    int32_t md8;
    MDC mdc;

    hkbBlenderGenerator_ctor_void();
};

hkbBlenderGenerator_ctor_void::hkbBlenderGenerator_ctor_void()
    : hkbGenerator(3)
    , m88((vftable = &hkbBlenderGenerator_vftable, (void*)0))
    , m90(0)
    , m94(1.0f)
    , m98(-1)
    , m9a(0)
    , m9c()
    , md0(0)
    , md8(0)
    , mdc()
{
}
}   // namespace ns_hkbBlenderGenerator_ctor_void

// @f4 0x1418cb880
namespace ns_hkbBlenderGenerator_collectBindables {
class hkbBindable;

class hkbBindableCollector {
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable {
public:
    virtual ~hkbBindable();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void collectBindables(hkbBindableCollector& collector);

    uint8_t bindableData[0x28];
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t getSize() const { return m_size; }
    T& operator[](int32_t i) { return m_data[i]; }
};

class hkbBlenderGeneratorChild : public hkbBindable {
};

class hkbGenerator : public hkbBindable {
public:
    uint8_t generatorData[0x88 - 0x30];
};

// src: PC_PDB_2019 0x1418cb880
class hkbBlenderGenerator : public hkbGenerator {
public:
    virtual void collectBindables(hkbBindableCollector& collector);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    int16_t m_indexOfSyncMasterChild;
    int16_t m_flags;
    bool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

void hkbBlenderGenerator::collectBindables(hkbBindableCollector& collector)
{
    collector.collectBindable(this);
    int32_t numChildren = m_children.getSize();
    for (int32_t i = 0; i < numChildren; i++) {
        m_children[i]->collectBindables(collector);
    }
}
}   // namespace ns_hkbBlenderGenerator_collectBindables

// @f4 0x1418cb900
namespace ns_hkbBlenderGenerator_activate {
// src: PC_PDB_2019 0x1418cb900 (hkbBlenderGenerator::activate, Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)
// Resets the blend interval, sizes the per-child internal states to the child count and clears them, then asks the
// behavior graph to update its active nodes if the children's active flags changed.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkString::memSet), called by placeholder: the shared map binds another name here
void hkString_memSet(void* dst, int c, int n);

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
    }

    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newCapacity = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

class hkbContext;

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool& operator=(bool b) { m_bool = b ? 1 : 0; return *this; }

    char m_bool;
};

// src: Havok (hkbNode)
class hkbNode
{
public:
    virtual ~hkbNode();
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    char unk08[0xa0 - 0x08];
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool activeNodesChanged);
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;   // 80
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

    hkbCharacter* m_character;           // 00
    hkbBehaviorGraph* m_rootBehavior;    // 08
    hkbBehaviorGraph* m_behavior;        // 10
};

class hkbBlenderGeneratorChild;

// src: PC_PDB_2019 (hkbBlenderGenerator)
class hkbBlenderGenerator : public hkbGenerator
{
public:
    // src: Havok (hkbBlenderGenerator::ChildInternalState)
    struct ChildInternalState
    {
        bool m_isActive;
        bool m_syncNextFrame;
    };

    virtual void activate(const hkbContext& context);

private:
    bool updateChildrenActiveFlags();

public:

    hkArray<hkbBlenderGeneratorChild*> m_children;                // a0
    hkArray<ChildInternalState> m_childrenInternalStates;         // b0
    hkArray<short> m_sortedChildren;                              // c0
    float m_endIntervalWeight;                                    // d0
    int m_numActiveChildren;                                      // d4
    short m_beginIntervalIndex;                                   // d8
    short m_endIntervalIndex;                                     // da
    hkBool m_initSync;                                              // dc
    hkBool m_doSubtractiveBlend;                                    // dd
};

void hkbBlenderGenerator::activate(const hkbContext& context)
{
    m_beginIntervalIndex = 0;
    m_endIntervalIndex = 0;
    m_endIntervalWeight = 0.0f;
    m_initSync = true;

    int numChildren = m_children.getSize();
    m_childrenInternalStates.reserveExactly(numChildren);
    m_childrenInternalStates.setSize(numChildren);
    hkString_memSet(m_childrenInternalStates.begin(), 0, numChildren * sizeof(ChildInternalState));

    if (updateChildrenActiveFlags())
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
}
}   // namespace ns_hkbBlenderGenerator_activate

// @f4 0x1418cbb50
namespace ns_hkbBlenderGenerator_deactivate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate() {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBool {
public:
    char m_bool;

    hkBool& operator=(bool b) {
        m_bool = static_cast<char>(b);
        return *this;
    }
};

class hkbContext;
class hkbBlenderGeneratorChild;

class hkbGenerator {
public:
    virtual ~hkbGenerator();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    struct ChildInternalState {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };

    virtual void deactivate(const hkbContext& context);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild;
    short m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*, hkContainerHeapAllocator> m_children;
    hkArray<ChildInternalState, hkContainerHeapAllocator> m_childrenInternalStates;
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
};

// src: PC_PDB_2019 0x1418cbb50
void hkbBlenderGenerator::deactivate(const hkbContext& context) {
    m_sortedChildren.clearAndDeallocate();
    const int numChildren = m_childrenInternalStates.getSize();
    for (int i = 0; i < numChildren; i++) {
        m_childrenInternalStates[i].m_isActive = false;
    }
    m_numActiveChildren = 0;
}
}   // namespace ns_hkbBlenderGenerator_deactivate

// @f4 0x1418cbbf0
namespace ns_hkbBlenderGenerator_getMaxNumChildren {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    int ma8; // +0xa8
    uint8_t padac[0x28];
    int md4; // +0xd4
};


int hkbBlenderGenerator_getMaxNumChildren(Object* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        return apArg1->md4;
    }
    return apArg1->ma8;
}
}   // namespace ns_hkbBlenderGenerator_getMaxNumChildren

// @f4 0x1418cbc10
namespace ns_hkbBlenderGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
};

class hkbBlenderGeneratorChild
{
public:
    char m_childPad[0x30];
    hkbNode* m_generator;
};

class hkbBlenderGenerator : public hkbNode
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char m_pad0[0x98 - 8];
    hkInt16 m_indexOfSyncMasterChild;
    hkInt16 m_flags;
    char m_pad1[0xa0 - 0x9c];
    hkArray<hkbBlenderGeneratorChild*> m_children;
    hkArray<ChildInternalState> m_childrenInternalStates;
};

// src: PC_PDB_2019 0x1418cbc10
void hkbBlenderGenerator::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    const bool syncAll = (m_flags & 1) && (flags & 1);
    const int n = m_children.getSize();
    int count = 0;
    unsigned int activeOnly = flags & 1;
    if (activeOnly && m_childrenInternalStates.getSize() != m_children.getSize())
    {
        return;
    }
    for (int i = 0; i < n; ++i)
    {
        if (activeOnly && !m_childrenInternalStates.begin()[i].m_isActive)
        {
            continue;
        }
        if (!m_children.begin()[i]->m_generator)
        {
            continue;
        }
        childrenInfo.m_childInfos.setSize(count + 1);
        childrenInfo.m_childInfos[count].m_node = m_children.begin()[i]->m_generator;
        bool sync;
        if (syncAll)
        {
            sync = true;
        }
        else
        {
            sync = (i == m_indexOfSyncMasterChild);
        }
        childrenInfo.m_childInfos[count].m_syncToParent = sync;
        count++;
    }
}
}   // namespace ns_hkbBlenderGenerator_getChildren

// @f4 0x1418cbea0
namespace ns_hkbBlenderGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBlenderGenerator_ctor_hkbBlenderGenerator(uint64_t, uint64_t);

void hkbBlenderGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  hkbBlenderGenerator_ctor_hkbBlenderGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbBlenderGenerator_cloneNode

// @f4 0x1418cbef0
namespace ns_hkbBlenderGenerator_generate {
// addr: 0x1418cbef0
// src: reasoned; forwards a blender generator's generate call to the shared blending routine

class hkbBlenderGenerator;
class hkbGeneratorOutput;
class hkQsTransformf;
class hkaSkeleton;

struct TrackHeader {
    char pad00[0x14];
    int16_t dataOffset;
};

struct Tracks {
    TrackHeader* header;
};

struct Rig {
    char pad00[0x38];
    const hkQsTransformf* referencePose;
};

struct Setup {
    char pad00[0x20];
    Rig* skeleton;
};

struct ContextData {
    char pad00[0x30];
    Tracks* tracks;
    char pad38[0x40];
    Setup* setup;
};

struct Context {
    ContextData* data;
};

class UtilsBase {
};

class hkbBlenderGeneratorUtils : public UtilsBase
{
public:
    static void generateInternal(const hkbBlenderGenerator& gen, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output, const hkQsTransformf& worldFromModel, const hkaSkeleton* skeleton, const hkQsTransformf* referencePose);
};

void hkbBlenderGenerator_generate(const hkbBlenderGenerator& gen, const Context& context, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output)
{
    ContextData* data = context.data;
    Tracks* tracks = data->tracks;
    Rig* skeleton = data->setup->skeleton;
    hkbBlenderGeneratorUtils::generateInternal(gen, childOutputs, output, *(const hkQsTransformf*)((char*)tracks->header + tracks->header->dataOffset), (const hkaSkeleton*)skeleton, skeleton->referencePose);
}
}   // namespace ns_hkbBlenderGenerator_generate
