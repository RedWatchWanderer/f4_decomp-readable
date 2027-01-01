// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x140788750  bspathfinding/astarsearch.h:695
struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& o)
        : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle), Location(o.Location) {}
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint8_t pad0a[0x06];
    NiPoint3 Location;
};

template <class Loc, class UserData>
class AStarNode {
public:
    AStarNode(const Loc& loc)
        : field00(0), NodeData(loc), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}

    uint64_t field00;
    Loc NodeData;
    uint64_t pad28;
    uint64_t iKey;
    uint64_t pParentAStarNode;
    uint64_t ppPrevNode;
    uint64_t pNextNode;
};

template <class T, class Alloc, uint32_t N>
class BSTObjectArena {
private:
    void* Reserve();
public:
    __forceinline void* AllocRaw() { return Reserve(); }
};

typedef AStarNode<BSFastNavmeshTriLocation, void*> NavAStarNode;
typedef BSTObjectArena<NavAStarNode, BSTObjectArenaHeapAlloc, 0x200> NavNodeArena;

struct NodeCreator {
    NavNodeArena* rHeap;
    const BSFastNavmeshTriLocation* rNodeData;
};

extern "C" NavAStarNode* CopyConstructNodeHelper_BSFastNavmeshTriLocation_void_Create(NodeCreator* self) {
    const BSFastNavmeshTriLocation* loc = self->rNodeData;
    void* mem = self->rHeap->AllocRaw();
    return new (mem) NavAStarNode(*loc);
}
