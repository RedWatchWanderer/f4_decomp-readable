// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142037370
namespace ns_hkcdConvexCellsTree2D_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

template <class T>
class hkRefPtr
{
public:
    void setAndDontIncrementRefCount(T* p)
    {
        if (m_pntr && m_pntr != p)
            m_pntr->removeReference();
        m_pntr = p;
    }
    T* m_pntr;
};

template <class T, int N, class D>
struct hkHandle { T m_value; };

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntityDebugger* m_debugger;       // 0x10
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct Polygon {};
    struct PolygonIdDiscriminant {};
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int a, hkcdPlanarEntityDebugger* dbg);
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection* planes, const int* __restrict p);

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;      // 0x18
    char pad20[0x30 - 0x20];
};

template <class Cell, class CellId, class Collection>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
    hkcdConvexCellsTree(hkcdPlanarGeometry* geom);

    hkRefPtr<Collection> m_cells;       // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;    // 0x20
};

typedef hkHandle<unsigned int, 268435455, struct hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant> PlaneHandle;

class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>
{
public:
    hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneHandle supportPlaneId);

    virtual ~hkcdConvexCellsTree2D() throw();

    PlaneHandle m_supportPlaneId;       // 0x28
};

// src: PC_PDB_2019 0x142037370
hkcdConvexCellsTree2D::hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneHandle supportPlaneId)
    : hkcdConvexCellsTree(geom), m_supportPlaneId(supportPlaneId)
{
    hkcdPlanarGeometry* g = new hkcdPlanarGeometry(0, 0, 0);
    hkcdPlanarGeometry* old = m_cells.m_pntr;
    if (old && old != g)
        old->removeReference();
    m_cells.m_pntr = g;
    g->setPlanesCollection(geom->m_planes.m_pntr, 0);
}
}   // namespace ns_hkcdConvexCellsTree2D_ctor

// @f4 0x142037870
namespace ns_hkcdConvexCellsTree2D_buildFromSolid {
class hkcdPlanarSolid {
public:
  struct NodeIdDiscriminant;
  typedef hkHandle<unsigned, 0xffffffff, NodeIdDiscriminant> NodeId;
  struct Node {
    NodeId m_parent, m_left, m_right, m_nextFreeNodeId;
    unsigned m_planeId, m_data, m_typeAndFlags;
  };
  struct NodeStorage {
    char state[16];
    hkArray<Node> m_storage;
  };
  char base[0x18];
  NodeStorage *m_nodes;
  void *m_planes;
  NodeId m_rootNodeId;
  Node &node(unsigned id) { return m_nodes->m_storage[id]; }
  Node &node(NodeId id) { return node(id.value()); }
};
class hkcdPlanarGeometryPolygonCollection {
public:
  struct PolygonIdDiscriminant;
  typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
};
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
class hkcdPlanarGeometry {
public:
  hkcdPlanarGeometryPredicates::Orientation classify(PolygonId, PlaneId) const;
  void split(PolygonId, PlaneId, PolygonId &, PolygonId &);
};
class hkcdConvexCellsTree2D {
public:
  char entity[24];
  hkcdPlanarGeometry *m_mesh;
  PolygonId createBoundaryCell();
  void buildFromSolid(hkcdPlanarSolid *solid);
};
// src: PC_PDB_2019 0x142037870
void hkcdConvexCellsTree2D::buildFromSolid(hkcdPlanarSolid *solid) {
  {
    PolygonId boundaryCellId = createBoundaryCell();
    solid->node(solid->m_rootNodeId).m_data = boundaryCellId.valueUnchecked();
  }
  hkArray<hkcdPlanarSolid::NodeId> nodeStack;
  hkcdPlanarSolid::NodeId root = solid->m_rootNodeId;
  nodeStack.pushBack(root);
  while (nodeStack.getSize()) {
    hkcdPlanarSolid::Node &node = solid->node(nodeStack[0]);
    nodeStack.removeAt(0);
    PolygonId cell(node.m_data);
    if (node.m_typeAndFlags == 0) {
      PolygonId inCell(0), outCell(0);
      if (cell.valueUnchecked()) {
        PlaneId plane(node.m_planeId);
        switch (m_mesh->classify(cell, plane)) {
        case hkcdPlanarGeometryPredicates::ON_PLANE:
          inCell = outCell = PolygonId(0);
          break;
        case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
          inCell = PolygonId(0);
          outCell = cell;
          break;
        case hkcdPlanarGeometryPredicates::BEHIND:
          inCell = cell;
          outCell = PolygonId(0);
          break;
        default:
          m_mesh->split(cell, plane, inCell, outCell);
          break;
        }
      }
      solid->node(node.m_left).m_data = inCell.valueUnchecked();
      nodeStack.pushBack(node.m_left);
      solid->node(node.m_right).m_data = outCell.valueUnchecked();
      nodeStack.pushBack(node.m_right);
    }
  }
}
}   // namespace ns_hkcdConvexCellsTree2D_buildFromSolid
