// Functions of bspathfinding/BSNavmeshSearch in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/AStarSearchBase.h"
#include "types/BSNavmeshTriangle.h"

// @f4 0x14251a950  bspathfinding/BSNavmeshSearch.cpp:147
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  static bool GetMatchingTri(const BSFastNavmeshEdgeHandle &arThisEdge,
                             BSFastNavmeshTriHandle &arRetOtherTri);
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  const BSNavmeshTriangle &GetTriangle(unsigned index) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[index];
  }
  const NiPoint3 &GetVertex(unsigned index) const {
    return static_cast<const NiPoint3 *>(Vertices.data)[index];
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short i)
      : pNavMesh(m), usTriangle(i) {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &h)
      : pNavMesh(h.pNavMesh), usTriangle(h.usTriangle) {}
  bool operator==(const BSFastNavmeshTriHandle &h) const {
    return pNavMesh == h.pNavMesh && usTriangle == h.usTriangle;
  }
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
  BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &e) {
    pNavMesh = e.pNavMesh;
    usTriangle = e.usTriangle;
    iEdgeIndex = e.iEdgeIndex;
    return *this;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct NavmeshSearchTraversalData {
  NiPoint3 FromNodeCenter, ToNodeCenter;
  BSFastNavmeshEdgeHandle hFromTriAndEdge;
  BSFastNavmeshTriHandle hToTri;
  const BSNavmeshTriangle *pFromTriangle, *pToTriangle;
  float fCostUpToFromNode;
};
template <class Data, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  Data NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  void unlink() {
    if (ppPrevNode)
      *ppPrevNode = pNextNode;
    if (pNextNode)
      pNextNode->ppPrevNode = ppPrevNode;
    ppPrevNode = 0;
    pNextNode = 0;
  }
  AStarNode()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;
class INavmeshSearchFilterSet {
public:
  virtual ~INavmeshSearchFilterSet();
  virtual bool CanCrossEdge(const NavmeshSearchTraversalData &,
                              float &) const;
};
template <class T, int N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
  typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Storage;
  struct Buffer {
    unsigned flagsAndCapacity;
    union {
      T local[N];
      T *heap;
    };
  };

public:
  void Add(const T &value) {
    Buffer &buffer = *reinterpret_cast<Buffer *>(this->ExtendedBuffer);
    unsigned index =
        this->AddUninitialized(BSTArrayAllocatorFunctor<Storage>(this),
                               buffer.flagsAndCapacity & 0x7fffffff, sizeof(T));
    if (index != ~0u) {
      T *data =
          buffer.flagsAndCapacity & 0x80000000 ? buffer.local : buffer.heap;
      new (data + index) T(value);
    }
  }
};
typedef BSTSmallArray<Node *, 3> Connections;
template <class T, class Allocator, unsigned N> class BSTObjectArena {
  void *Reserve();
  struct Page;
  Page *pHead, **ppTail, *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

public:
  T *Create() { return new (Reserve()) T; }
};
template <class Data, class Link, int N> class AStarNodeHeap {
public:
  BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, N> Arena;
  AStarNode<Data, Link> *AllocateNode() { return Arena.Create(); }
};
template <class Data, class Link> struct DefaultConstructNodeHelper {
  typedef AStarNodeHeap<Data, Link, 512> Heap;
  Heap &rHeap;
  explicit DefaultConstructNodeHelper(Heap &arHeap) : rHeap(arHeap) {}
  AStarNode<Data, Link> *Create() const { return rHeap.AllocateNode(); }
};
struct NodeIndex;
// The insertion passes the map policy and the addresses of both stack slots.
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(NodeIndex *self, const unsigned __int64 &arKey,
                          Node *const &arValue);
struct NodeIndex {
  struct Entry {
    unsigned __int64 First;
    Node *Second;
  };
  struct Page {
    Entry Entries[84];
    Page *pNodes[85];
    unsigned uiUsedEntries;
  };
  unsigned uiActiveEntry, uiAllocatedSize;
  Page *pRoot, *pAvailNodes;
  bool Find(unsigned __int64 k, Node *&out) const {
    for (Page *page = pRoot; page;) {
      const unsigned count = page->uiUsedEntries;
      unsigned low = 0, high = count;
      while (low < high) {
        unsigned mid = (low + high) / 2;
        if (k <= page->Entries[mid].First)
          high = mid;
        else
          low = mid + 1;
      }
      if (high < count && page->Entries[high].First == k) {
        out = page->Entries[high].Second;
        return true;
      }
      page = page->pNodes[high];
    }
    return false;
  }
};

template <class Data, class Link, int N>
class AStarSearch : public AStarSearchBase {
protected:
  virtual ~AStarSearch();
  AStarNodeHeap<Data, Link, 512> NodeHeap;
  struct NodeMap {
    char traits[8];
    NodeIndex policy;
  } AStarNodeMap;
  char searchData[0x168 - 0x68];
  enum NodeResult { Created, Improved, Unchanged };
  template <class Helper>
  __forceinline NodeResult
  GetOrCreateAStarNode(unsigned __int64 key, float cost, const Helper &arHelper,
                       Node *&pnode) {
    NodeIndex &index = AStarNodeMap.policy;
    if (index.Find(key, pnode)) {
      if (cost >= pnode->fCost)
        return Unchanged;
      pnode->unlink();
      pnode->fCost = cost;
      return Improved;
    }
    pnode = arHelper.Create();
    pnode->iKey = key;
    pnode->fCost = cost;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(&index, key, pnode);
    return Created;
  }
  __forceinline NodeResult GetOrCreateAStarNode(unsigned __int64 aiKey,
                                                float afCost,
                                                Node *&arpRetNode) {
    DefaultConstructNodeHelper<Data, Link> constructNodeHelper(NodeHeap);
    return GetOrCreateAStarNode(aiKey, afCost, constructNodeHelper, arpRetNode);
  }
};
class BSNavmeshSearch
    : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
  virtual bool GetNodeConnections(const Node *, Connections &);
  BSFastNavmeshTriLocation StartNode, GoalNode;
  INavmeshSearchFilterSet *pFilters;
  float fPreferredTriangleMultiplier;
};
// src: PC_PDB_2019 0x14251a950
bool BSNavmeshSearch::GetNodeConnections(const Node *apNode,
                                         Connections &arRetNodes) {
  NavmeshSearchTraversalData traversalData;
  traversalData.hFromTriAndEdge.pNavMesh = apNode->NodeData.pNavMesh;
  traversalData.hFromTriAndEdge.usTriangle = apNode->NodeData.usTriangle;
  traversalData.pFromTriangle =
      &apNode->NodeData.pNavMesh->GetTriangle(apNode->NodeData.usTriangle);
  traversalData.FromNodeCenter = apNode->NodeData.Location;
  traversalData.fCostUpToFromNode = apNode->fCost;
  BSFastNavmeshTriHandle parent =
      apNode->pParentAStarNode ? static_cast<const BSFastNavmeshTriHandle &>(
                                     apNode->pParentAStarNode->NodeData)
                               : BSFastNavmeshTriHandle(0, 0xffff);
  for (int edge = 0; edge < 3; ++edge) {
    traversalData.hFromTriAndEdge.iEdgeIndex = edge;
    if (!BSNavmesh::GetMatchingTri(traversalData.hFromTriAndEdge,
                                   traversalData.hToTri) ||
        parent == traversalData.hToTri)
      continue;
    BSNavmesh *mesh = traversalData.hToTri.pNavMesh;
    unsigned tri = traversalData.hToTri.usTriangle;
    traversalData.pToTriangle = &mesh->GetTriangle(tri);
    const BSNavmeshTriangle &t = mesh->GetTriangle(tri);
    NiPoint3 sum = mesh->GetVertex(t.Vertices[0]);
    sum += mesh->GetVertex(t.Vertices[1]);
    sum += mesh->GetVertex(t.Vertices[2]);
    traversalData.ToNodeCenter = sum * 0.333333f;
    if (!traversalData.pToTriangle || !traversalData.pFromTriangle)
      continue;
    float dx = traversalData.ToNodeCenter.x - traversalData.FromNodeCenter.x,
          dy = traversalData.ToNodeCenter.y - traversalData.FromNodeCenter.y;
    float fcost = sqrtf(dx * dx + dy * dy);
    if (!pFilters->CanCrossEdge(traversalData, fcost))
      continue;
    fcost += apNode->fCost;
    Node *pnode = 0;
    unsigned key = (traversalData.hToTri.pNavMesh->GetID() << 16) |
                   traversalData.hToTri.usTriangle;
    switch (GetOrCreateAStarNode(key, fcost, pnode)) {
    case Created: {
      Node &node = *pnode;
      const NiPoint3 position = traversalData.ToNodeCenter;
      const unsigned short triIndex = traversalData.hToTri.usTriangle;
      node.NodeData.pNavMesh = traversalData.hToTri.pNavMesh;
      node.NodeData.usTriangle = triIndex;
      node.NodeData.Location = position;
      node.fHeuristic = (position - GoalNode.Location).Length() *
                        fPreferredTriangleMultiplier;
    }
    // New and improved nodes both need the incoming edge.
    case Improved:
      pnode->ParentLink = traversalData.hFromTriAndEdge;
      arRetNodes.Add(pnode);
      break;
    case Unchanged:
      break;
    }
  }
  return true;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
