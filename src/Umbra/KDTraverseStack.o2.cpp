// Functions of Umbra/KDTraverseStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x142902270
namespace ns_Umbra_KDTraverseStack_unsigned_int_pushChildren_1 {
struct State
{
    float unk00[3];
    uint32_t key;
    float unk10[3];
    union {
        uint32_t packed;
        struct {
            uint8_t countByte;
            uint8_t direction;
            uint8_t flags;
            uint8_t unk1f;
        } bytes;
    };
};

struct Node
{
    State state;
    uint32_t type;
    uint32_t value;
};

struct Data
{
    uint8_t unk00[8];
    uint32_t* bitArray;
    uint8_t unk10[0x20];
    int32_t count;
    Node nodes[1];
};

int32_t Umbra_KDTree_rank(Data* data, int32_t key);

inline uint8_t GetDirection(const Data* data, int32_t key)
{
    return (uint8_t)((data->bitArray[(key * 2) >> 5] >> ((key & 0xf) * 2)) & 3);
}

void Umbra_KDTraverseStack_unsigned_int_pushChildren_1(Data* data, int32_t mode, float newValue, uint8_t flag,
                   uint32_t valueA, uint32_t valueB)
{
    int32_t extra = 0;
    int32_t isThree = (mode == 3);

    if (isThree)
    {
        int32_t index = data->count;
        data->nodes[index + 1].state = data->nodes[index].state;
    }

    extra = (flag != 0) & isThree;

    int32_t index = data->count;
    int32_t key = (int32_t)data->nodes[index].state.key;
    int32_t result = Umbra_KDTree_rank(data, key);
    int32_t slot = result + result;
    int32_t direction = data->nodes[data->count].state.bytes.direction;

    if (mode & 2)
    {
        Node& node = data->nodes[data->count + ((extra ^ 1) & isThree)];
        node.state.key = (uint32_t)slot;
        node.state.bytes.direction = GetDirection(data, slot);
        node.value = valueB;
        node.type = 2;
        node.state.unk00[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(1 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    if (mode & 1)
    {
        Node& node = data->nodes[data->count + extra];
        int32_t oddSlot = slot - 1;
        node.state.key = (uint32_t)oddSlot;
        node.state.bytes.direction = GetDirection(data, oddSlot);
        node.type = 1;
        node.value = valueA;
        node.state.unk10[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(2 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    data->count += isThree;
}
}   // namespace ns_Umbra_KDTraverseStack_unsigned_int_pushChildren_1

// @f4 0x142904b50
namespace ns_Umbra_KDTraverseStack_unsigned_int_init {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void Umbra_KDTraverseStack_unsigned_int_init(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace ns_Umbra_KDTraverseStack_unsigned_int_init

// @f4 0x142904c50
namespace ns_Umbra_KDTraverseStack_unsigned_int_isEmpty {
bool Umbra_KDTraverseStack_unsigned_int_isEmpty(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x30) == 0xffffffffu;
}
}   // namespace ns_Umbra_KDTraverseStack_unsigned_int_isEmpty

// @f4 0x142915920
namespace ns_Umbra_KDTraverseStack_int_init {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void Umbra_KDTraverseStack_int_init(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace ns_Umbra_KDTraverseStack_int_init
