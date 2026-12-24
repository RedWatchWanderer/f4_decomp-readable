// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f2b4e0
namespace ns_hkcdPlanarSolid_ctor_hkcdPlanarSolid_3 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}

    void addReference() const
    {
        if ((uint16_t)(m_memSizeAndRefCount >> 16) != 0)
        {
            long expected;
            long updated;
            do
            {
                expected = (long)m_memSizeAndRefCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, updated, expected) != expected);
        }
    }

    mutable uint32_t m_memSizeAndRefCount;      // 0x08
};

template <class T>
struct hkRefPtr
{
    hkRefPtr(T* p) throw()
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    T* m_pntr;
};

template <class T, T invalid, class D>
struct hkHandle
{
    hkHandle() throw() : m_value(invalid) {}
    T m_value;
};

class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    char pad10[0x10 - 0x10 + 8];
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    char pad10[0x40 - 0x10];
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) throw() : m_debugger(debugger) {}
    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;      // 0x10
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    struct NodeStorage : public hkReferencedObject
    {
        char pad10[0x28 - 0x10];
    };

    hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw();
    virtual ~hkcdPlanarSolid();

    hkRefPtr<NodeStorage> m_nodes;                                          // 0x18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;            // 0x20
    hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> m_rootNodeId;   // 0x28
};

// src: PC_PDB_2019 0x141f2b4e0
hkcdPlanarSolid::hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
    const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw()
    : hkcdPlanarEntity(debugger), m_nodes(nodeStorage), m_planes(planesCollection), m_rootNodeId(rootNodeId)
{
}
}   // namespace ns_hkcdPlanarSolid_ctor_hkcdPlanarSolid_3

// @f4 0x141f2b750
namespace ns_hkcdPlanarSolid_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char hkcdPlanarSolid_vftable[];

Object* hkcdPlanarSolid_ctor(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m0 = hkcdPlanarSolid_vftable;
    return apArg1;
}
}   // namespace ns_hkcdPlanarSolid_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f2b890
namespace ns_hkcdPlanarSolid_buildConvex {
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
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    struct NodeIdDiscriminant {};
    typedef hkHandle<hkUint32, 0xffffffffu, NodeIdDiscriminant> NodeId;

    enum NodeTypes
    {
        NODE_TYPE_INTERNAL = 0,
        NODE_TYPE_IN = 1,
        NODE_TYPE_OUT = 2,
        NODE_TYPE_FREE = 15
    };

    struct Node
    {
        Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}

        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        PlaneId m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    struct NodeStorage : hkReferencedObject
    {
        __forceinline NodeId allocate()
        {
            if (m_firstFreeNodeId.isValid()) {
                const NodeId freeNode = m_firstFreeNodeId;
                m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
                m_storage[freeNode.value()].m_nextFreeNodeId = NodeId::invalid();
                return freeNode;
            }
            m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
            return NodeId(m_storage.getSize() - 1);
        }

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };

    void buildConvex(const PlaneId* __restrict planes, int numPlanes);

    Node& accessNode(NodeId nodeId)
    {
        return m_nodes->m_storage[nodeId.value()];
    }

    __forceinline NodeId createInsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_IN;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

    __forceinline NodeId createOutsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_OUT;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

protected:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

// src: shared symbol map, 0x141f2b890
void hkcdPlanarSolid::buildConvex(const PlaneId* __restrict planes, int numPlanes)
{
    if (!numPlanes) {
        return;
    }

    NodeId current = m_nodes->allocate();
    accessNode(current).m_parent = NodeId::invalid();
    m_rootNodeId = current;

    for (int i = 0; i < numPlanes; ++i) {
        Node& split = accessNode(current);
        split.m_typeAndFlags = NODE_TYPE_INTERNAL;
        split.m_data = 0;
        split.m_planeId = planes[i];

        NodeId inside = createInsideNode(current);
        NodeId outside = createOutsideNode(current);
        accessNode(current).m_left = inside;
        accessNode(current).m_right = outside;
        current = accessNode(current).m_left;
    }
}
}   // namespace ns_hkcdPlanarSolid_buildConvex
