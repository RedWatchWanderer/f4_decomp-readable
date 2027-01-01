// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140788260  bspathfinding/astarsearch.h:521
struct Node {
    float fCost;
    float fHeuristic;
    uint8_t pad08[0x30];
    Node* pParentAStarNode;
    Node** ppPrevNode;
    Node* pNextNode;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData[3];
    };
    uint32_t iSize;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            iSize = 0;
        }
    }
};

struct SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(Node* n, SmallArray* out) = 0;
    virtual bool IsGoal(Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    Node* SearchQueue_Buckets[20];
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    uint8_t pad120[0x18];
    SmallArray ConnectedNodes;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_BSFastNavmeshTriLocation_void_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool SearchCtx::AdvanceSearch() {
    if (IsGoal(pLastSearchedNode)) {
        pBestNodeSoFar = pLastSearchedNode;
        pLastSearchedNode = 0;
        return true;
    }
    ConnectedNodes.Clear();
    GetNeighbors(pLastSearchedNode, &ConnectedNodes);
    for (uint32_t i = 0; i < ConnectedNodes.iSize; ++i) {
        Node* n = ConnectedNodes.Data()[i];
        float f0 = n->fCost;
        float f1 = n->fHeuristic;
        if (n->ppPrevNode) {
            *n->ppPrevNode = n->pNextNode;
        }
        if (n->pNextNode) {
            n->pNextNode->ppPrevNode = n->ppPrevNode;
        }
        n->ppPrevNode = 0;
        n->pNextNode = 0;
        Node* cur = pLastSearchedNode;
        if (cur->fCost > f0) {
            n->fCost = cur->fCost;
        }
        cur = pLastSearchedNode;
        if (cur->pParentAStarNode == n) {
            pLastSearchedNode = 0;
            break;
        }
        n->pParentAStarNode = cur;
        AStarQueue_BSFastNavmeshTriLocation_void_AddNode(bucketState68, n);
        if (f1 < pBestNodeSoFar->fHeuristic) {
            pBestNodeSoFar = n;
        }
    }
    Node* next = 0;
    uint32_t i = 0;
    Node** b = SearchQueue_Buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->pNextNode) {
                next->pNextNode->ppPrevNode = b;
                *b = (*b)->pNextNode;
            } else {
                *b = 0;
            }
            next->ppPrevNode = 0;
            next->pNextNode = 0;
            break;
        }
    }
    pLastSearchedNode = next;
    return false;
}
