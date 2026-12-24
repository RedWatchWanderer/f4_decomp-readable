// Functions of Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f42ed0
namespace ns_hkbAnimatedSkeletonGenerator_ctor_void {
// src: PC_PDB_2019 0x141f42ed0
// hkbAnimatedSkeletonGenerator default constructor: the node part with node type 0xe, the generator part (partition
// info and no sync info), then no animated skeleton.

enum hkbNodeType
{
    HKB_NODE_TYPE_ANIMATED_SKELETON_GENERATOR = 0xe
};

// src: Havok (hkReferencedObject / hkbBindable / hkbNode layout)
class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    uint32_t m_memSizeAndRefCount;        // 08
    void* m_variableBindingSet;           // 10
    void* m_cachedBindablesData;          // 18
    int32_t m_cachedBindablesSize;        // 20
    int32_t m_cachedBindablesCapacity;    // 24
    bool m_areBindablesCached;            // 28
    bool m_hasEnableChanged;              // 29
    uint64_t m_userData;                  // 30
    const char* m_name;                   // 38
    int16_t m_id;                         // 40
    int8_t m_cloneState;                  // 42
    uint8_t m_type;                       // 43
    void* m_nodeInfo;                     // 48
};

// src: Havok (hkbGeneratorPartitionInfo)
class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();

    uint32_t m_boneMask[8];               // 00
    uint32_t m_partitionMask[1];          // 20
    int16_t m_numBones;                   // 24
    int16_t m_numMaxPartitions;           // 26
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
    virtual ~hkbGenerator();

    hkbGeneratorPartitionInfo m_partitionInfo;   // 50
    void* m_syncInfo;                            // 78
    int8_t m_pad[4];                             // 80
};

class hkaAnimatedSkeleton;

// src: Havok (hkRefPtr)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator();
    virtual ~hkbAnimatedSkeletonGenerator();

    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator() : hkbGenerator(HKB_NODE_TYPE_ANIMATED_SKELETON_GENERATOR)
{
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_ctor_void
