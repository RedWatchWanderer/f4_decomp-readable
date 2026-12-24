// Functions of Umbra/NodeLocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1429028d0
namespace ns_Umbra_NodeLocator_ctor {
namespace Umbra
{

struct Vector3
{
    float x;
    float y;
    float z;

    Vector3()
        : x(0.0f)
        , y(0.0f)
        , z(0.0f)
    {
    }
};

struct KDTreeStackEntry
{
    Vector3 min;
    int32_t nodeIndex;
    Vector3 max;
    uint8_t flags;
    uint8_t axis;
    uint16_t mask;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;

    KDTreeStackEntry()
        : min()
        , nodeIndex(-1)
        , max()
    {
    }
};

struct KDTreeSplitPlanes
{
    const void* base;
    int32_t byteOffset;
    int32_t stride;
    int32_t count;

    KDTreeSplitPlanes()
        : base(nullptr)
        , byteOffset(0)
        , stride(0)
        , count(0)
    {
    }
};

struct KDTreeData
{
    int32_t nodeCount;
    const void* nodes;
    const void* extra;
    KDTreeSplitPlanes splitPlanes;

    KDTreeData()
        : nodeCount(0)
        , nodes(nullptr)
        , splitPlanes()
    {
    }
};

struct KDTreeTraversal
{
    KDTreeData data;
    int32_t stackTop;
    KDTreeStackEntry stack[40];
};

struct KDTreePointLocator
{
    Vector3 point;
    KDTreeTraversal traversal;
    bool checkBounds;

    KDTreePointLocator();
};

// src: reasoned (Umbra KDTree point-locator constructor called by 0x142903fa0 before 0x1428e2450; initializes point, TreeTraversal data, and 40-entry node stack)
KDTreePointLocator::KDTreePointLocator()
{
}

} // namespace Umbra
}   // namespace ns_Umbra_NodeLocator_ctor
