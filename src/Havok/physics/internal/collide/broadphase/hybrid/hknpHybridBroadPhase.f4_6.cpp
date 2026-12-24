// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14178e380
namespace ns_hknpHybridBroadPhase_updateDirtyBodies {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream's thread-local slot

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hkAabb16
{
    hkUint16 m_min[3], m_key;
    hkUint16 m_max[3], m_key1;
};

class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

class hkBitField
{
public:
    void assignAll(int value)
    {
        const int fill = value ? -1 : 0;
        hkString::memSet4(m_words.begin(), fill, m_words.getSize());
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    void updateDirtyBodies(hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    void* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// `anonymous namespace'::hknpHybridBroadPhaseInternals::assignBodiesToTrees
void hknpHybridBroadPhaseInternals_assignBodiesToTrees(hknpHybridBroadPhase* broadPhase, hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);

namespace {

template<int Capacity>
struct DirtyBodyDispatcher
{
    DirtyBodyDispatcher(hknpHybridBroadPhase* broadPhase, hknpBody* bodies)
        : m_broadPhase(broadPhase), m_bodies(bodies)
    {
    }

    ~DirtyBodyDispatcher()
    {
        if (m_bodyIds.getSize())
        {
            hknpHybridBroadPhaseInternals_assignBodiesToTrees(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
        }
    }

    void onBitSet(int index)
    {
        if (m_bodies[index].m_broadPhaseId + 1u != 0)
        {
            hknpBodyId id;
            id.m_value = index;
            m_bodyIds.pushBackUnchecked(id);
            if (m_bodyIds.getSize() == Capacity)
            {
                hknpHybridBroadPhaseInternals_assignBodiesToTrees(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
                m_bodyIds.clear();
            }
        }
    }

    hknpHybridBroadPhase* m_broadPhase;
    hknpBody* m_bodies;
    hkInplaceArray<hknpBodyId, Capacity> m_bodyIds;
    hkUint8 m_layerIndices[Capacity];
};

struct hkBitFieldEx
{
    template<class Collector>
    static __forceinline void forEach(const hkBitField& bitField, int firstBit, int lastBit, Collector& collector)
    {
        firstBit = hkMath::max2(firstBit, 0);
        lastBit = hkMath::min2(lastBit, bitField.m_numBits - 1);
        if (lastBit < firstBit)
            return;
        const int firstWordIndex = firstBit >> 5;
        const int lastWordIndex = lastBit >> 5;
        const int numWords = lastWordIndex - firstWordIndex + 1;
        const hkUint32* word = bitField.m_words.begin() + firstWordIndex;
        for (int i = 0; i < numWords; ++i, ++word)
        {
            hkUint32 mask = ~0u;
            while (*word & mask)
            {
                int bitIndex = hkMath::countTrailingZeros(*word & mask);
                mask &= (~0u << bitIndex) << 1;
                bitIndex += (firstWordIndex + i) << 5;
                collector.onBitSet(bitIndex);
            }
        }
    }
};

}

// src: PC_PDB_2019 0x14178e380
void hknpHybridBroadPhase::updateDirtyBodies(hknpBody* bodies)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtUpdateDirtyBodies";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    {
        DirtyBodyDispatcher<256> dispatcher(this, bodies);
        hkBitFieldEx::forEach(m_dirtyBodies, m_minDirtyBodiesBit, m_maxDirtyBodiesBit, dispatcher);
    }

    m_dirtyBodies.assignAll(0);
    m_minDirtyBodiesBit = 0xffffffff;
    m_maxDirtyBodiesBit = 0;

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_updateDirtyBodies

// @f4 0x141794c40
namespace ns_hknpHybridBroadPhaseUtils_cleanupLeaf {
// Quantized 16-bit AABB.  // src: PDB 1.10.155
struct __declspec(align(16)) hkAabb16
{
	union
	{
		struct
		{
			hkUint16 m_min[3];
			hkUint16 m_key;
			hkUint16 m_max[3];
			hkUint16 m_key1;
		};
		__m128i m_quad;
	};

	void setEmpty()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
		m_key = 0;
		m_key1 = 0;
	}
};

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
	enum { INVALID_IDX = 0x7fffffff };

	struct Node
	{
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};

		AabbType m_volume;
		union
		{
			NodeDataType m_nodeData;
			NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;

		bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
		unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
		void setChild(int i, unsigned int idx) { m_nodeData.m_childIdx[i] = idx; }
	};

	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		AabbType m_aabbs[31];
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

		void removeAt(unsigned int idx);
	};

	Node* getNode(int idx) { return &m_nodeManager.m_nodes[idx]; }
	Node* getRootNode() { return m_rootNodeIdx == INVALID_IDX ? 0 : getNode(m_rootNodeIdx); }
	Node* getChild(const Node* node, int i) { return getNode(node->getChildIdx(i)); }

	void deallocateLeafDataIdx(unsigned int idx)
	{
		m_freeLeafDataIdx.pushBack(idx);
		m_numLeaves--;
	}

	NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
	typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
	static void cleanupLeaf(Tree* tree, unsigned int leafIndex);
};

// Removes a leaf from the hybrid tree: frees its leaf data, then collapses its parent into the remaining child.
// src: PC_PDB_2019 0x141794c40
void hknpHybridBroadPhaseUtils::cleanupLeaf(Tree* tree, unsigned int leafIndex)
{
	Tree::Node* targetNode = tree->getNode(leafIndex);
	Tree::LeafData* leafData = &tree->m_leafDatas[targetNode->m_leafData.m_leafArrayIdx];

	hkAabb16 removeAabb = targetNode->m_volume;
	unsigned int centerX = (removeAabb.m_max[0] >> 1) + (removeAabb.m_min[0] >> 1);
	unsigned int centerY = (removeAabb.m_max[1] >> 1) + (removeAabb.m_min[1] >> 1);
	unsigned int centerZ = (removeAabb.m_max[2] >> 1) + (removeAabb.m_min[2] >> 1);

	// Walk down to the leaf, recording the path.
	hkInplaceArray<Tree::Node*, 32> traversalStack;
	Tree::Node* traverseNode = tree->getRootNode();
	traversalStack.pushBack(traverseNode);
	Tree::Node* previousNode = 0;
	while (traverseNode != targetNode)
	{
		if (traverseNode->isLeaf())
		{
			traversalStack.popBack();
		}
		else
		{
			Tree::Node* child0 = tree->getChild(traverseNode, 0);
			Tree::Node* child1 = tree->getChild(traverseNode, 1);
			if (previousNode != child0 && previousNode != child1)
			{
				if (child1 && centerX >= child1->m_volume.m_min[0] && centerY >= child1->m_volume.m_min[1] &&
					centerZ >= child1->m_volume.m_min[2])
				{
					traversalStack.pushBack(child1);
				}
				if (child0 && centerX <= child0->m_volume.m_max[0] && centerY <= child0->m_volume.m_max[1] &&
					centerZ <= child0->m_volume.m_max[2])
				{
					traversalStack.pushBack(child0);
				}
			}
			if (traverseNode == traversalStack.back())
			{
				traversalStack.popBack();
			}
		}
		previousNode = traverseNode;
		traverseNode = traversalStack.back();
	}

	leafData->m_numAabbs = 0;
	tree->deallocateLeafDataIdx(targetNode->m_leafData.m_leafArrayIdx);

	// Find the leaf's parent and grandparent on the path.
	Tree::Node* leafParent = traverseNode;
	int i = 2;
	for (; i < 4; i++)
	{
		if (traversalStack.getSize() < i)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - i];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == traverseNode || tree->getChild(candidate, 1) == traverseNode))
		{
			leafParent = candidate;
			break;
		}
	}
	Tree::Node* leafGrandParent = leafParent;
	for (; i < 6; i++)
	{
		if (traversalStack.getSize() < i)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - i];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == leafParent || tree->getChild(candidate, 1) == leafParent))
		{
			leafGrandParent = candidate;
			break;
		}
	}

	if (traverseNode == tree->getRootNode())
	{
		tree->getNode(leafIndex)->m_volume.setEmpty();
		tree->m_nodeManager.removeAt(leafIndex);
		tree->m_rootNodeIdx = Tree::INVALID_IDX;
	}
	else
	{
		unsigned int remainingChildIndex = leafParent->getChildIdx(0);
		if (remainingChildIndex == leafIndex)
		{
			remainingChildIndex = leafParent->getChildIdx(1);
		}
		if (leafGrandParent == leafParent)
		{
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(tree->m_rootNodeIdx)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(tree->m_rootNodeIdx);
			tree->m_rootNodeIdx = remainingChildIndex;
		}
		else
		{
			int replaceBranch = tree->getChild(leafGrandParent, 0) != leafParent;
			unsigned int parentIndex = leafGrandParent->getChildIdx(replaceBranch);
			leafGrandParent->setChild(replaceBranch, remainingChildIndex);
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(parentIndex)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(parentIndex);
		}
	}
}
}   // namespace ns_hknpHybridBroadPhaseUtils_cleanupLeaf
