// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>

// @f4 0x141f2e2c0
namespace ns_hkcdPlanarSolid_shiftPlaneIds {
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

template<typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarSolid
{
public:
    enum
    {
        NODE_TYPE_FREE      = 15,
        INVALID_PLANE_ID    = 0x0FFFFFFF,
        FLIPPED_PLANE_BIT   = 0x10000000,
        NUM_BOUNDING_PLANES = 6
    };

    struct PlaneId
    {
        PlaneId() {}

        explicit PlaneId(hkUint32 value) : m_value(value) {}

        hkUint32 value() const { return m_value; }

        hkUint32 valueUnflipped() const { return m_value & ~FLIPPED_PLANE_BIT; }

        bool isValid() const { return m_value != INVALID_PLANE_ID; }

        hkUint32 m_value;
    };

    struct Node
    {
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_right;
        hkUint32 m_nextFreeNodeId;
        PlaneId  m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    class NodeStorage : public hkReferencedObject
    {
    public:
        hkArray<Node> m_storage;
    };

    void shiftPlaneIds(int offsetValue);

    unsigned char                                    m_base[24];
    hkRefPtr<NodeStorage>                            m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkUint32                                         m_rootNodeId;
};

// Adds offsetValue to the plane id of every allocated node that uses a non-boundary plane.
// src: PC_PDB_2019 0x141f2e2c0
void hkcdPlanarSolid::shiftPlaneIds(int offsetValue)
{
    for (int k = m_nodes->m_storage.getSize() - 1; k >= 0; k--)
    {
        Node& node = m_nodes->m_storage[k];
        const PlaneId planeId = node.m_planeId;
        if (node.m_typeAndFlags != NODE_TYPE_FREE && planeId.isValid() && (int)planeId.valueUnflipped() >= NUM_BOUNDING_PLANES)
        {
            node.m_planeId = PlaneId(planeId.value() + offsetValue);
        }
    }
}
}   // namespace ns_hkcdPlanarSolid_shiftPlaneIds

// @f4 0x141f2e330
namespace ns_hkcdPlanarSolid_collapseIdenticalLabels {
// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline void clear() { m_typeAndFlags = NODE_TYPE_FREE; }

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }
			__forceinline void release(NodeId nodeId)
			{
				accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
				accessNode(nodeId).clear();
				m_firstFreeNodeId = nodeId;
			}

			protected:

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const	{ return m_nodes->getNode(nodeId); }
		__forceinline Node& accessNode(NodeId nodeId)			{ return m_nodes->accessNode(nodeId); }

		__forceinline bool canCollapse(NodeId nodeId) const
		{
			if ( !nodeId.isValid() ) return false;
			const Node& node		= getNode(nodeId);
			const Node& nodeLeft	= getNode(node.m_left);
			const Node& nodeRight	= getNode(node.m_right);
			return	(nodeLeft.m_typeAndFlags == nodeRight.m_typeAndFlags) &&
					((nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) || (nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_OUT));
		}

		hkBool32 collapseIdenticalLabels();

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// Collapses internal nodes whose two children are the same leaf label, walking up to the root.
// src: PC_PDB_2019 0x141f2e330
hkBool32 hkcdPlanarSolid::collapseIdenticalLabels()
{
	int numIterations = -1;
	bool found;
	do
	{
		found = false;
		numIterations++;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			if ( getNode(NodeId(ni)).m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				for (NodeId nodeId(ni); canCollapse(nodeId); nodeId = getNode(nodeId).m_parent)
				{
					accessNode(nodeId).m_typeAndFlags = getNode(getNode(nodeId).m_left).m_typeAndFlags;
					m_nodes->release(accessNode(nodeId).m_left);
					m_nodes->release(accessNode(nodeId).m_right);
					accessNode(nodeId).m_left	= NodeId::invalid();
					accessNode(nodeId).m_right	= NodeId::invalid();
					found = true;
				}
			}
		}
	} while ( found );

	return numIterations;
}
}   // namespace ns_hkcdPlanarSolid_collapseIdenticalLabels

// @f4 0x141f2e750
namespace ns_hkcdPlanarSolid_collapseUnknownLabels {
class hkcdPlanarGeometryPlanesCollection;
class hkGeometry;

// Havok 2014.1 hkcdPlanarEntity.h, only what this function uses.
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
};

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::PlaneId					PlaneId;
		typedef hkcdPlanarGeometryPlanesCollection						PlanesCollection;

		virtual void extractGeometry(hkGeometry& geomOut) const {}

	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// Havok 2014.1 hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct Node;
		struct NodeIdDiscriminant {}; typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage : public hkReferencedObject
		{
			public:

				__forceinline const Node& getNode(NodeId nodeId) const;
				__forceinline Node& accessNode(NodeId nodeId);
				__forceinline int getCapacity() const;
				__forceinline void release(NodeId nodeId);

			protected:

				hkArray<Node> m_storage;
				NodeId m_firstFreeNodeId;
		};

	public:

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline bool isAllocated() const;
			__forceinline void clear();

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

	public:

		hkBool32 collapseUnknownLabels();

		__forceinline const Node& getNode(NodeId nodeId) const;
		__forceinline Node& accessNode(NodeId nodeId);

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::getNode(NodeId nodeId) const
{
	return m_storage[nodeId.value()];
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline void hkcdPlanarSolid::NodeStorage::release(NodeId nodeId)
{
	accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
	accessNode(nodeId).clear();
	m_firstFreeNodeId = nodeId;
}

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::getNode(NodeId nodeId) const	{	return m_nodes->getNode(nodeId);	}
__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)			{	return m_nodes->accessNode(nodeId);	}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline void hkcdPlanarSolid::Node::clear()
{
	m_typeAndFlags = NODE_TYPE_FREE;
}

// Collapses internal nodes that still have an unknown child into their other child.
// src: PC_PDB_2019 0x141f2e750
hkBool32 hkcdPlanarSolid::collapseUnknownLabels()
{
	hkBool32 numCollapsed = 0;
	bool found = true;
	while ( found )
	{
		found = false;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			const NodeId nodeId(ni);
			Node& node = accessNode(nodeId);
			if ( node.m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				const Node& nodeLeft	= getNode(node.m_left);
				const Node& nodeRight	= getNode(node.m_right);
				if ( (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) || (nodeRight.m_typeAndFlags == NODE_TYPE_UNKNOWN) )
				{
					const NodeId childId	= (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_right : node.m_left;
					Node& child				= accessNode(childId);
					if ( node.m_parent.isValid() )
					{
						Node& parent = accessNode(node.m_parent);
						if ( parent.m_left == nodeId )
						{
							parent.m_left = childId;
						}
						else
						{
							parent.m_right = childId;
						}
					}
					else
					{
						m_rootNodeId = childId;
					}

					if ( child.isAllocated() )
					{
						child.m_parent = node.m_parent;
					}

					const NodeId unknownId = (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_left : node.m_right;
					m_nodes->release(unknownId);
					m_nodes->release(nodeId);
					numCollapsed++;
					found = true;
				}
			}
		}
	}

	return numCollapsed;
}
}   // namespace ns_hkcdPlanarSolid_collapseUnknownLabels

// @f4 0x141f2f160
namespace ns_hkcdPlanarSolid_collectUsedPlaneIds {
// src: PC_PDB_2019 0x141f2f160
template <class T> class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBitField
{
public:
    void set(int i) { m_words[i >> 5] |= (1 << (i & 0x1f)); }
    hkArray<unsigned int> m_words;
    int m_numBits;
};

struct hkcdPlanarSolidNode
{
    char pad00[0x10];
    unsigned int m_planeId;      // +0x10
    char pad14[0x4];
    unsigned int m_typeAndFlags; // +0x18
};

class hkcdPlanarSolidNodeStorage
{
public:
    char pad00[0x10];
    hkArray<hkcdPlanarSolidNode> m_nodes; // +0x10
};

class hkcdPlanarSolid
{
public:
    void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
    char pad00[0x18];
    hkcdPlanarSolidNodeStorage* m_nodes; // +0x18
};

void hkcdPlanarSolid::collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const
{
    for (int i = m_nodes->m_nodes.getSize() - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_nodes[i];
        const unsigned int planeId = node.m_planeId;
        if (node.m_typeAndFlags != 0xf && planeId != 0xfffffff)
            usedPlaneIdsOut.set(planeId & ~0x10000000);
    }
    for (int k = 5; k >= 0; k--)
        usedPlaneIdsOut.set(k);
}
}   // namespace ns_hkcdPlanarSolid_collectUsedPlaneIds

// @f4 0x141f2f5b0
namespace ns_hkcdPlanarSolid_computeMaxDepth {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }

		int computeMaxDepth() const;

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f2f5b0
int hkcdPlanarSolid::computeMaxDepth() const
{
	int maxDepth = 0;
	for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
	{
		const NodeId nodeId(ni);
		const Node& node = getNode(nodeId);
		NodeId parentId = nodeId;
		if ( (node.m_typeAndFlags == NODE_TYPE_INTERNAL) &&
			 node.m_left.isValid() && (getNode(node.m_left).m_typeAndFlags != NODE_TYPE_INTERNAL) &&
			 node.m_right.isValid() && (getNode(node.m_right).m_typeAndFlags != NODE_TYPE_INTERNAL) )
		{
			int depth = 0;
			for ( ; parentId.isValid(); parentId = getNode(parentId).m_parent)
			{
				depth++;
			}
			maxDepth = hkMath::max2(depth, maxDepth);
		}
	}
	return maxDepth;
}
}   // namespace ns_hkcdPlanarSolid_computeMaxDepth

// @f4 0x141f2f640
namespace ns_hkcdPlanarSolid_clear {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    unsigned int m20; // +0x20
};


void* hkcdPlanarSolid_clear(Object* apArg1)
{
    Object2* value = apArg1->m18;
    apArg1->m18->m18 = 0;
    value->m20 = 0xffffffff;
    apArg1->m28 = 0xffffffff;
    return value;
}
}   // namespace ns_hkcdPlanarSolid_clear

// @f4 0x141f2f660
namespace ns_hkcdPlanarSolid_computeNumNodesWithLabel {
struct hkcdPlanarSolidNode { char unk00[0x18]; unsigned int m_label; };
struct NodeStorage { char unk00[0x10]; hkcdPlanarSolidNode* m_data; int m_size; };
class hkcdPlanarSolid
{
public:
    virtual void v0();
    char unk08[0x10];
    NodeStorage* m_nodes;
    void* m_planes;
    unsigned int m_rootNodeId;
    int computeNumNodesWithLabel(unsigned int label) const;
};
// src: PC_PDB_2019 0x141f2f660
int hkcdPlanarSolid::computeNumNodesWithLabel(unsigned int label) const
{
    int n = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; --i)
    {
        unsigned int l = m_nodes->m_data[i].m_label;
        if (l != 15 && l == label)
            ++n;
    }
    return n;
}
}   // namespace ns_hkcdPlanarSolid_computeNumNodesWithLabel

// @f4 0x141f2f6b0
namespace ns_hkcdPlanarSolid_computeNumLeafNodes {
struct hkcdPlanarSolidNode
{
    char pad00[0x18];
    uint32_t m_typeAndFlags;     // 0x18
};

struct hkcdPlanarSolidNodeStorage
{
    char pad00[0x10];
    hkcdPlanarSolidNode* m_data;     // 0x10
    int m_size;                      // 0x18
};

class hkcdPlanarEntity
{
public:
    char pad00[0x18];
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    int computeNumLeafNodes() const;

    hkcdPlanarSolidNodeStorage* m_nodes;     // 0x18
};

// src: PC_PDB_2019 0x141f2f6b0
int hkcdPlanarSolid::computeNumLeafNodes() const
{
    int numLeaves = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_data[i];
        if (node.m_typeAndFlags != 0xf && node.m_typeAndFlags != 0)
            numLeaves++;
    }
    return numLeaves;
}
}   // namespace ns_hkcdPlanarSolid_computeNumLeafNodes

// @f4 0x141f2f8a0
namespace ns_hkcdPlanarSolid_pickSplittingPlane {
// src: PC_PDB_2019 0x141f2f8a0

struct hkPseudoRandomGenerator
{
	unsigned int m_seed;
	unsigned int m_current;

	unsigned int getRand32()
	{
		m_current = m_current * 1664525 + 1013904223;
		return m_current;
	}
};

struct hkcdPlanarGeometryPolygonCollection
{
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

struct hkcdPlanarGeometry
{
	hkcdPlanarGeometryPredicates::Orientation approxClassify(PolygonId polygonId, PlaneId planeId) const;
};

struct hkcdPlanarSolid
{
	int pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons);
};

int hkcdPlanarSolid::pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons)
{
	int bestPlane = -1;
	int bestScore = -0x7FFFFFFF;

	for (int trial = 0; trial < 5; ++trial)
	{
		unsigned int candidate = rng.getRand32() % (unsigned int)numPlanes;
		PlaneId planeId = planeIds[(int)candidate];
		int numFront = 0;
		int numSplit = 0;
		int numBehind = 0;

		for (int i = 0; i < numPolygons; ++i)
		{
			if (i == (int)candidate)
				continue;

			switch (geom.approxClassify(polygonIds[i], planeId))
			{
			case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
				++numFront;
				break;
			case hkcdPlanarGeometryPredicates::BEHIND:
				++numBehind;
				break;
			case hkcdPlanarGeometryPredicates::INTERSECT:
				++numSplit;
				break;
			default:
				break;
			}
		}

		int score = numFront - 8 * numSplit;
		if (score > bestScore)
		{
			bestScore = score;
			bestPlane = (int)candidate;
		}
	}
	return bestPlane;
}
}   // namespace ns_hkcdPlanarSolid_pickSplittingPlane

// @f4 0x141f33040
namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_reserve {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

struct HashSlot_141f33040
{
    uint32_t value;
};

struct HashTable_141f33040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f32fa0*,void*,HashTable_141f32fa0*,int,int);

HashSlot_141f33040* hkArrayBase_hkcdBspImpl_MatPoly_reserve(HashTable_141f33040* table, HashSlot_141f33040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f32fa0*)slot, key, (HashTable_141f32fa0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_reserve

// @f4 0x141f33090
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_reserve {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

struct HashSlot_141f33090
{
    uint32_t value;
};

struct HashTable_141f33090
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f32fa0*,void*,HashTable_141f32fa0*,int,int);

HashSlot_141f33090* hkArrayBase_hkcdPlanarSolid_Node_reserve(HashTable_141f33090* table, HashSlot_141f33090* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f32fa0*)slot, key, (HashTable_141f32fa0*)table, capacity, 0x1C);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_reserve

// @f4 0x141f330e0
namespace ns_hkArrayBase_reserveExactly {
// src: placeholder name hkArrayBase_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserveExactly

// @f4 0x141f33130
namespace ns_hkArrayBase_setSize_hkcdPlanarSolid {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141f33130
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarSolid
{
public:
    struct NodeIdDiscriminant;
};

typedef hkHandle<unsigned int, 0xFFFFFFFF, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;

template void hkArrayBase<NodeId>::_setSize(hkMemoryAllocator& alloc, int n, NodeId const& fill);
}   // namespace ns_hkArrayBase_setSize_hkcdPlanarSolid

// @f4 0x141f331c0
namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f331c0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_setSize

// @f4 0x141f33240
namespace ns_hkcdPlanarSolid_ArrayMgr_allocArraySlot {
template <class T, T N, class D>
struct hkHandle
{
    T m_value;
};

struct hkcdPlanarSolid
{
    struct ArrayIdDiscriminant {};
    struct ArraySlot
    {
        void* m_value;
    };
    struct ArrayMgr;
};

template <class T>
struct hkDefaultFreeListArrayOperations {};

template <class T, class Handle, int N, class Ops>
struct hkFreeListArray
{
    void grow(int n);

    int allocate()
    {
        if (m_firstFree < 0)
            grow(N);
        int id = m_firstFree;
        T* slot = &m_elements[id];
        m_firstFree = (int)(intptr_t)slot->m_value;
        *slot = T();
        return id;
    }
    T* m_elements;          // 0x00
    int m_numElements;      // 0x08
    int m_lastFree;         // 0x0c
    int m_firstFree;        // 0x10 (relative offsets inside the array)
};

typedef hkHandle<unsigned int, 0xFFFFFFFFu, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;

struct hkcdPlanarSolid::ArrayMgr
{
    ArrayId allocArraySlot();

    char pad[0xd90];
    hkFreeListArray<hkcdPlanarSolid::ArraySlot, ArrayId, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > m_arrays;
};

// src: PC_PDB_2019 0x141f33240
ArrayId hkcdPlanarSolid::ArrayMgr::allocArraySlot()
{
    ArrayId result;
    result.m_value = m_arrays.allocate();
    return result;
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_allocArraySlot

// @f4 0x141f33290
namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_hkcdPlanarSolid {
// Allocates storage for one polygon array of a planar solid and copies the polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33290
    void ArrayMgr::allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds)
    {
        const int numPolygons = polygonIds.m_size;
        const hkcdPlanarGeometryPolygonCollection::PolygonId* srcIds = polygonIds.m_data;
        ArraySlot& slot = m_arrays.m_data[(int)arrayId.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (srcIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_hkcdPlanarSolid

// @f4 0x141f33340
namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_hkcdPlanarSolid_2 {
// Allocates storage for one polygon array of a planar solid and copies the given polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33340
    void ArrayMgr::allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons)
    {
        ArraySlot& slot = m_arrays.m_data[(int)arrayId.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (polygonIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_hkcdPlanarSolid_2

// @f4 0x141f333f0
namespace ns_hkFreeListArray_allocate_hkcdPlanarSolid {
class hkcdPlanarSolid {
public:
    struct ArrayIdDiscriminant;
    struct ArraySlot {
        union {
            int m_nextFree;
            unsigned m_planeId;
        };
        unsigned m_nodeId;
    };
};

template <class T>
struct hkDefaultFreeListArrayOperations;

template <class T, class Handle, int GrowSize, class Operations>
class hkFreeListArray {
public:
    Handle allocate();
    void grow(int count);

private:
    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

typedef hkHandle<unsigned, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;
typedef hkFreeListArray<hkcdPlanarSolid::ArraySlot, ArrayId, 128,
    hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > PlanarFreeList;

// src: PC_PDB_2019 0x141f333f0
template <>
ArrayId PlanarFreeList::allocate()
{
    if (m_firstFree < 0)
        grow(128);
    const int next = m_elements[m_firstFree].m_nextFree;
    const int index = m_firstFree;
    m_firstFree = next;
    return ArrayId(index);
}
}   // namespace ns_hkFreeListArray_allocate_hkcdPlanarSolid

// @f4 0x141f33430
namespace ns_hkcdPlanarSolid_NodeStorage_allocate {
class hkcdPlanarSolid {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> NodeId;

    struct Node {
        Node() : m_planeId(0xffffffffu), m_typeAndFlags(15) {}

        unsigned int m_planeId;
        unsigned int m_left;
        unsigned int m_right;
        NodeId m_nextFreeNodeId;
        unsigned int m_parent;
        unsigned int m_material;
        unsigned int m_typeAndFlags;
    };

    struct NodeStorage : public hkReferencedObject {
        NodeId allocate();

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };
};

// src: PC_PDB_2019 0x141f33430
hkcdPlanarSolid::NodeId hkcdPlanarSolid::NodeStorage::allocate() {
    if (m_firstFreeNodeId.isValid()) {
        const NodeId freeId = m_firstFreeNodeId;
        m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
        m_storage[freeId.value()].m_nextFreeNodeId = NodeId(0xffffffffu);
        return freeId;
    }
    Node& node = m_storage.expandOne();
    node.m_nextFreeNodeId = NodeId(0xffffffffu);
    return NodeId(m_storage.getSize() - 1);
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_allocate

// @f4 0x141f335f0
namespace ns_hkArrayBase_clear_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141f335f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f335f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike>;
}   // namespace ns_hkArrayBase_clear_hkcdPlanarSolid

// @f4 0x141f336b0
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarSolid {
// src: PC_PDB_2019 0x140060630 (twin 0x141f336b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarSolid

// @f4 0x141f33710
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f33710)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f33770
namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f33770)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f337d0
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarSolid_2 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f337d0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarSolid_2

// @f4 0x141f33890
namespace ns_hkcdPlanarSolid_NodeStorage_compact {
// src: PC_PDB_2019 0x141f33890
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
class hkArrayUtil { public: static void _reduce(hkMemoryAllocator& a, void* arr, int elemSize, char* defaultVal, int n); };
struct Node { char b[0x1c]; };
struct hkcdPlanarSolid {
  struct NodeStorage {
    virtual void v0();
    int refInfo[2];
    struct Arr { Node* m_data; int m_size; int m_capAndFlags; } m_storage;
    unsigned int m_firstFreeNodeId;
    void compact();
  };
};
void hkcdPlanarSolid::NodeStorage::compact()
{
  NodeStorage::Arr* a = &m_storage;
  if (a->m_size < (a->m_capAndFlags & 0x3fffffff))
    hkArrayUtil::_reduce(hkContainerHeapAllocator_s_alloc, a, 0x1c, 0, a->m_size);
  m_firstFreeNodeId = 0xffffffff;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_compact

// @f4 0x141f338d0
namespace ns_hkcdPlanarSolid_createInsideNode {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createInsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f338d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createInsideNode(NodeId parentId)
{
	NodeId inNodeId			= m_nodes->allocate();
	Node& nodeIn				= accessNode(inNodeId);
	nodeIn.m_left				= NodeId::invalid();
	nodeIn.m_right				= NodeId::invalid();
	nodeIn.m_typeAndFlags		= NODE_TYPE_IN;
	nodeIn.m_planeId			= PlaneId::invalid();
	nodeIn.m_parent			= parentId;
	nodeIn.m_data				= 0;
	return inNodeId;
}
}   // namespace ns_hkcdPlanarSolid_createInsideNode

// @f4 0x141f339d0
namespace ns_hkcdPlanarSolid_createOutsideNode {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createOutsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f339d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createOutsideNode(NodeId parentId)
{
	NodeId outNodeId			= m_nodes->allocate();
	Node& nodeOut				= accessNode(outNodeId);
	nodeOut.m_left				= NodeId::invalid();
	nodeOut.m_right				= NodeId::invalid();
	nodeOut.m_typeAndFlags		= NODE_TYPE_OUT;
	nodeOut.m_planeId			= PlaneId::invalid();
	nodeOut.m_parent			= parentId;
	nodeOut.m_data				= 0;
	return outNodeId;
}
}   // namespace ns_hkcdPlanarSolid_createOutsideNode

// @f4 0x141f33ad0
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandBy {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkcdBspImpl
{
    struct Job
    {
        uint32_t m_nodeId;
        uint32_t m_arrays[4];
    };
}

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T* expandBy(int n);
};

// src: PC_PDB_2019 0x141f33ad0
template <>
hkcdBspImpl::Job* hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    this->_reserve(hkContainerHeapAllocator_s_alloc, oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandBy

// @f4 0x141f33b60
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandOne {
class hkcdPlanarSolid
{
public:
    struct NodeIdDiscriminant;
    struct ArrayIdDiscriminant;
};

template <class Storage, Storage InvalidValue, class Discriminant>
struct hkHandle
{
    Storage m_value;
};

class hkcdBspImpl
{
public:
    struct Job
    {
        hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::NodeIdDiscriminant> m_nodeId;
        hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant> m_arrays[4];
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141f33b60
template <>
hkcdBspImpl::Job& hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdBspImpl::Job));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandOne

// @f4 0x141f33bb0
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_expandOne {
struct QwordArray;

struct Object
{
    int32_t unk00;
    uint8_t unk04[0x14];
    int32_t unk18;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

Object* hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x1c);

    Object* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = -1;
        entry->unk18 = 0xf;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_expandOne

// @f4 0x141f33c10
namespace ns_hkArray_expandOne_hkcdPlanarSolid {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141f33c10
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkArray<hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> PlaneIdArray;
template PlaneIdArray& hkArray<PlaneIdArray, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkcdPlanarSolid

// @f4 0x141f33c70
namespace ns_hkcdPlanarSolid_ArrayMgr_freeArray {
namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 offset, hkUint32 size);

private:
    hkArray<hkUint32> m_storage;
    hkUint32 m_firstLevelMask;
    hkUint32 m_secondLevelMasks[NumBits - 2];
    hkUint32 m_freeBlockHeads[NumBits - 2][32];
};
}

template <class T>
union hkFreeListArrayElement
{
    T m_value;
    int m_nextFree;
};

template <class T>
struct hkDefaultFreeListArrayOperations;

template <class T, class Handle, int GrowSize, class Operations = hkDefaultFreeListArrayOperations<T>>
class hkFreeListArray
{
public:
    const T& operator[](Handle id) const { return m_elements[static_cast<int>(id.value())].m_value; }

    void release(Handle id)
    {
        m_elements[static_cast<int>(id.value())].m_nextFree = m_firstFree;
        m_firstFree = static_cast<int>(id.value());
    }

private:
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffffu, ArrayIdDiscriminant> ArrayId;

    struct ArraySlot
    {
        hkUint32 m_offset;
        hkUint32 m_size;
    };

    struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void freeArray(ArrayId id);

    private:
        hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
    };
};

// src: PC_PDB_2019 0x141f33c70
void hkcdPlanarSolid::ArrayMgr::freeArray(ArrayId id)
{
    const ArraySlot& slot = m_arrays[id];
    if (slot.m_offset != 0)
        blockFree(slot.m_offset, slot.m_size);
    m_arrays.release(id);
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_freeArray

// @f4 0x141f33da0
namespace ns_hkFreeListArray_grow_hkcdPlanarSolid {
// Havok: free-list array of planar-solid array slots; grow() enlarges the storage and threads the new slots onto the free list.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    explicit hkHandle(int value) : m_value(static_cast<TYPE>(value)) {}
    TYPE value() const { return m_value; }

    TYPE m_value;  // src: Havok
};

// src: Havok (class name)
template <typename T>
struct hkDefaultFreeListArrayOperations {
    // An empty element keeps the index of the next free slot in its first 32 bits.
    static void setEmpty(T& element, uint32_t next) { reinterpret_cast<uint32_t&>(element) = next; }
};

// src: Havok (class name)
class hkcdPlanarSolid {
public:
    // src: Havok (nested type name)
    struct ArrayIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct ArraySlot {
        ArraySlot() {}

        uint32_t unk00;
        uint32_t unk04;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x141f33da0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<uint32_t, 0xFFFFFFFF, hkcdPlanarSolid::ArrayIdDiscriminant>,
                              128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::grow(int);
}   // namespace ns_hkFreeListArray_grow_hkcdPlanarSolid

// @f4 0x141f33e90
namespace ns_hkcdBspImpl_MatPoly_less {
int hkcdBspImpl_MatPoly_less(const unsigned* left, const unsigned* right)
{
    return *left < *right;
}
}   // namespace ns_hkcdBspImpl_MatPoly_less

// @f4 0x141f33ea0
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_optimizeCapacity {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t frontCount, uint32_t minCount);

struct DynamicArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_optimizeCapacity(DynamicArray* array, uint32_t count, uint32_t append)
{
    uint32_t required;
    if (append != 0)
    {
        required = count + array->size;
    }
    else
    {
        uint32_t value = count - 1 + array->size;
        value |= value >> 16;
        value |= value >> 8;
        value |= value >> 4;
        value |= value >> 2;
        value |= value >> 1;
        required = value + 1;
    }

    if ((int32_t)required < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 0x1c, 0, required);
    }
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x141f33f20
namespace ns_hkcdBspImpl_Stack_pop {
struct Out {
    hkUint32* m_0;
    hkUint32* m_8;
    int m_10;
    int m_14;
    hkUint32 m_18;
    hkUint32 m_1c;
};

void hkcdBspImpl_Stack_pop(hkArray<hkUint32>* arr, Out* out) {
    int sz = arr->getSize();
    out->m_18 = (*arr)[sz - 2] & 0x80000000u;
    out->m_1c = (*arr)[sz - 1];
    out->m_14 = (*arr)[sz - 2] & 0x7fffffffu;
    out->m_10 = (*arr)[sz - 3];
    out->m_8 = &(*arr)[sz - out->m_14 - 3];
    out->m_0 = &(*arr)[sz - out->m_14 - out->m_10 - 3];
    arr->setSize(sz - out->m_14 - out->m_10 - 3);
}
}   // namespace ns_hkcdBspImpl_Stack_pop

// @f4 0x141f33fe0
namespace ns_hkcdBspImpl_Stack_push {
// src: PC_PDB_2019 0x141f33fe0

struct hkResult {
    int m_enum;
    hkResult() {}
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int reqCapacity, int elementSize);
};

template <typename T>
class hkArray {
public:
    void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, (n < cap2) ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspImpl {

struct StackEntry {
    const int* m_p00;   // +0x00
    const int* m_p08;   // +0x08
    int m_num0;         // +0x10
    int m_num1;         // +0x14
    int m_flag;         // +0x18
    int m_nodeId;       // +0x1c
};

class Stack {
public:
    hkArray<int> m_storage;

    void push(const StackEntry& entryIn);
};

// src: PC_PDB_2019 0x141f33fe0
void Stack::push(const StackEntry& entryIn)
{
    int total = m_storage.m_size + entryIn.m_num0 + entryIn.m_num1 + 3;
    m_storage.setSize(total);

    int n0 = entryIn.m_num0;
    const int* src0 = entryIn.m_p00;
    int* dst0 = &m_storage.m_data[total - n0 - entryIn.m_num1 - 3];
    for (int i = 0; i < n0; ++i) {
        *dst0++ = *src0++;
    }

    int n1 = entryIn.m_num1;
    const int* src1 = entryIn.m_p08;
    int* dst1 = &m_storage.m_data[total - n1 - 3];
    for (int i = 0; i < n1; ++i) {
        *dst1++ = *src1++;
    }

    m_storage.m_data[total - 3] = entryIn.m_num0;
    m_storage.m_data[total - 2] = (entryIn.m_flag ? 0x80000000 : 0) | entryIn.m_num1;
    m_storage.m_data[total - 1] = entryIn.m_nodeId;
}

} // namespace hkcdBspImpl
}   // namespace ns_hkcdBspImpl_Stack_push
