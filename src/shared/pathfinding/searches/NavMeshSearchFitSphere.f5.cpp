// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x140785bb0  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:116
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p) { _InterlockedIncrement(reinterpret_cast<long*>(&p->uiRefCount)); }
    static void Release(T* p) {
        if (p && !p->DecRef())
            delete p;
    }
};

template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            Policy<T>::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() {
        Policy<T>::Release(pPtr);
    }
    T* pPtr;
};

// The shared allocator stores the tagged capacity and the buffer union in ExtendedBuffer.
template<class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;
    struct Buffer {
        uint32_t capacity;
        union {
            T items[N];
            T* data;
        };
    };
    static_assert(sizeof(Buffer) == sizeof(Allocator), "small array storage");
    Buffer& Storage() { return *reinterpret_cast<Buffer*>(Allocator::ExtendedBuffer); }
    T* Data() { return Storage().capacity & 0x80000000u ? Storage().items : Storage().data; }
public:
    void Clear() {
        if (Data())
            this->size = 0;
    }
    void Add(const T& item) {
        uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                                Storage().capacity & 0x7fffffffu, sizeof(T));
        if (index != UINT32_MAX)
            new (Data() + index) T(item);
    }
};

class BSNavmesh;
typedef BSTSmartPointer<BSNavmesh> NavmeshPtr;

struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;
    bool GetMatchingTri(uint16_t triangle, int edge, NavmeshPtr& mesh, uint16_t& nextTriangle);
    const BSNavmeshTriangle& Triangle(uint16_t index) const {
        return static_cast<const BSNavmeshTriangle*>(Triangles.QBuffer())[index];
    }
    NiPoint3 GetTriangleCenter(uint16_t index) const {
        const BSNavmeshTriangle& triangle = Triangle(index);
        const NiPoint3* p = static_cast<const NiPoint3*>(Vertices.QBuffer());
        NiPoint3 center = p[triangle.Vertices[0]];
        center += p[triangle.Vertices[1]];
        center += p[triangle.Vertices[2]];
        center *= 0.333333f;
        return center;
    }
private:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* mesh, uint16_t triangle) : mesh(mesh), triangle(triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other) {
        mesh = other.mesh;
        triangle = other.triangle;
        return *this;
    }
    BSNavmesh* mesh;
    uint16_t triangle;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh* mesh, uint16_t triangle, const NiPoint3& position)
        : handle(mesh, triangle), point(position) {}
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

template<class Location, class Edge>
class AStarNode {
public:
    AStarNode() : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}

    void Unlink() {
        if (ppPrevNode)
            *ppPrevNode = pNextNode;
        if (pNextNode)
            pNextNode->ppPrevNode = ppPrevNode;
        ppPrevNode = nullptr;
        pNextNode = nullptr;
    }

    float fCost;
    float fHeuristic;
    Location NodeData;
    Edge ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};


template<class T, class Allocator, unsigned Count>
class BSTObjectArena {
public:
    T* Create() { return new (Reserve()) T; }
private:
    void* Reserve();
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

template<class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool AllowDuplicates>
class BSTBTreePolicy {
    enum { kEntries = (PageBytes - sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*)) };
    struct Page {
        Entry Entries[kEntries];
        Page* pNodes[kEntries + 1];
        uint32_t uiUsedEntries;
    };
public:
    bool SetAtImpl(const Key& key, const Value& value);

    bool Find(const Key& key, Value& value) const {
        for (const Page* page = pRoot; page;) {
            uint32_t first = 0;
            uint32_t last = page->uiUsedEntries;
            if (last) {
                while (first < last) {
                    uint32_t middle = (first + last) / 2;
                    if (key <= page->Entries[middle].key)
                        last = middle;
                    else
                        first = middle + 1;
                }
                if (last < page->uiUsedEntries && page->Entries[last].key == key) {
                    value = page->Entries[last].value;
                    return true;
                }
            }
            page = page->pNodes[last];
        }
        return false;
    }
private:
    uint32_t size;
    uint32_t uiAllocatedSize;
    Page* pRoot;
    Page* pAvailNodes;
};

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE,
    ASTAR_MUST_SET_LINKDATA,
    ASTAR_OLD_COST_IS_BETTER
};

template<class Location, class Edge, unsigned MaxConnections>
class AStarSearch {
public:
    typedef AStarNode<Location, Edge> Node;
    typedef BSTSmallArray<Node*, MaxConnections> Connections;
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const Node* node, Connections& connections) = 0;

protected:
    struct MapEntry {
        uint64_t key;
        Node* value;
    };

    typedef BSTBTreePolicy<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, false> NodeMap;
    typedef BSTObjectArena<Node, BSTObjectArenaHeapAlloc, 512> NodeArena;
    struct Creator {
        NodeArena& pool;
        Node* operator()() const { return pool.Create(); }
    };
    // Q14: Keep the map and the arena creator as separate arguments to the inline search.
    static __forceinline CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(NodeMap& nodes, uint64_t key,
                                                                    float cost, const Creator& create, Node*& node) {
        if (!nodes.Find(key, node)) {
            node = create();
            node->iKey = key;
            node->fCost = cost;
            nodes.SetAtImpl(key, node);
            return ASTAR_CREATED_NEW_NODE;
        }
        if (cost >= node->fCost)
            return ASTAR_OLD_COST_IS_BETTER;
        node->Unlink();
        node->fCost = cost;
        return ASTAR_MUST_SET_LINKDATA;
    }

    uint32_t searchState;
    NodeArena arena;
    uint64_t uiUnknown48;
    NodeMap nodes;
    uint64_t uiSearchQueue[21];
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    uint64_t uiSearchTimerStart;
    uint64_t uiSearchTimerFreq;
    Connections ConnectedNodes;
    bool bIsRunningInTasklet;
};

class BSPathingAvoidNodeArray;

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3> {
public:
    virtual bool GetNodeConnections(const Node* apNode, Connections& arRetNodes);
private:
    NiPoint3 SearchCenter;
    float fSearchRadius;
    float fSphereRadius;
    BSTArray<NavmeshPtr, BSTArrayHeapAllocator> keepMeshesAround;
    BSPathingAvoidNodeArray* pAvoidNodeArray;
    bool bAllowWaterTriangles;
    uint8_t ucActorTraversalFlags;

    static __forceinline void RememberMesh(BSTArray<NavmeshPtr, BSTArrayHeapAllocator>& keepMeshesAround,
                                           const NavmeshPtr& mesh) {
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < keepMeshesAround.size && found == UINT32_MAX; ++i) {
            if (static_cast<NavmeshPtr*>(keepMeshesAround.QBuffer())[i].pPtr == mesh.pPtr)
                found = i;
        }
        if (found == UINT32_MAX) {
            uint32_t index = keepMeshesAround.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&keepMeshesAround),
                                                      keepMeshesAround.QAllocSize(), sizeof(NavmeshPtr));
            if (index != UINT32_MAX)
                new (static_cast<NavmeshPtr*>(keepMeshesAround.QBuffer()) + index) NavmeshPtr(mesh);
        }
    }
};

static_assert(sizeof(NavMeshSearchFitSphere) == 424, "search layout");

static inline uint32_t MakeUniqueID(const BSNavmesh* apMesh, uint16_t ausTri)
{
    return (apMesh->GetNavmeshID() << 16) | ausTri;
}

// src: PC_PDB_2019 0x140785bb0
bool NavMeshSearchFitSphere::GetNodeConnections(const Node* apNode, Connections& arRetNodes)
{
    arRetNodes.Clear();
    for (int edge = 0; edge < 3; ++edge) {
        NavmeshPtr spotherMesh;
        uint16_t usotherTri;
        if (apNode->NodeData.handle.mesh->GetMatchingTri(apNode->NodeData.handle.triangle, edge, spotherMesh, usotherTri)) {
            BSNavmesh* potherMesh = spotherMesh.pPtr;
            uint64_t key = MakeUniqueID(potherMesh, usotherTri);
            if (!apNode->pParentAStarNode || apNode->pParentAStarNode->iKey != key) {
                const uint8_t options = ucActorTraversalFlags;
                const uint8_t flags = potherMesh->Triangle(usotherTri).ucTraversalFlags;
                const bool allowRestricted = (options & 8) != 0;
                const bool ground = (flags & 1) != 0;
                const bool allowGround = (options & 16) == 0;
                const bool allowWater = (options & 2) != 0;
                const bool water = (flags & 4) != 0;
                if (!(((flags & 16) && !allowRestricted) || (ground && !allowGround) ||
                    (water && !allowWater && !allowRestricted))) {
                    if (potherMesh != apNode->NodeData.handle.mesh)
                        RememberMesh(keepMeshesAround, spotherMesh);

                    NiPoint3 point = potherMesh->GetTriangleCenter(usotherTri);
                    float distance = (point - SearchCenter).Length();
                    if (distance < fSearchRadius) {
                        float cost = apNode->fCost + (point - apNode->NodeData.point).Length();
                        Node* pnewNode = nullptr;
                        Creator create = { arena };
                        switch (GetOrCreateAStarNode(nodes, key, cost, create, pnewNode)) {
                        case ASTAR_CREATED_NEW_NODE:
                            pnewNode->NodeData = BSFastNavmeshTriLocation(potherMesh, usotherTri, point);
                            pnewNode->fHeuristic = distance;
                            // fall through
                        case ASTAR_MUST_SET_LINKDATA:
                            arRetNodes.Add(pnewNode);
                            break;
                        }
                    }
                }
            }
        }
    }
    return arRetNodes.size != 0;
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
