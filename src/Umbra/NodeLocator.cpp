// Functions of Umbra/NodeLocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1428e2450
namespace ns_Umbra_NodeLocator_findNode {
struct KDTree
{
    struct Node;
};

struct AABB;
struct TreeTraversal;

struct Vector3
{
    float x;
    float y;
    float z;
};

extern "C" void Umbra_KDTraverseStack_Umbra_NoUserData_init(TreeTraversal*, const KDTree&, const AABB&);
extern "C" bool Umbra_KDTraversal_Umbra_PointTraverse_1_next(__int64, __int64, __int64);

struct NodeLocator
{
    Vector3 position;
    float pad0;
    float traversal;
    uint8_t pad1[0x688 - 0x14];
    uint8_t finding;

    bool findNode(const KDTree& tree, const AABB& bounds,
                      const Vector3& point, KDTree::Node& node);
};

static __forceinline void setup(float* traversal, const KDTree& tree,
                                const AABB& bounds, __m128 x, __m128 y, __m128 z)
{
    _mm_store_ss(traversal - 4, x);
    _mm_store_ss(traversal - 3, y);
    _mm_store_ss(traversal - 2, z);
    Umbra_KDTraverseStack_Umbra_NoUserData_init(reinterpret_cast<TreeTraversal*>(traversal), tree, bounds);
}

bool NodeLocator::findNode(const KDTree& tree, const AABB& bounds,
                              const Vector3& point, KDTree::Node& node)
{
    __m128 x = _mm_load_ss(&point.x);
    __m128 y = _mm_load_ss(&point.y);
    __m128 z = _mm_load_ss(&point.z);
    setup(&traversal, tree, bounds, x, y, z);

    __int64 foundNode = reinterpret_cast<__int64>(&node);
    __int64 locator = reinterpret_cast<__int64>(this);
    finding = 1;
    __int64 slotAddress;
    {
        __int64 traversalSlot;
        slotAddress = reinterpret_cast<__int64>(&traversalSlot);
    }
    return Umbra_KDTraversal_Umbra_PointTraverse_1_next(locator, foundNode, slotAddress);
}
}   // namespace ns_Umbra_NodeLocator_findNode
