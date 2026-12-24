// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140788260
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep {
struct _140788260_Node {
    float f00;
    float f04;
    uint8_t pad08[0x30];
    _140788260_Node* parent;
    _140788260_Node** prev;
    _140788260_Node* next;
};

struct _140788260_SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        _140788260_Node** heapData;
        _140788260_Node* inlineData[3];
    };
    uint32_t size;

    _140788260_Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct _140788260_SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(_140788260_Node* n, _140788260_SmallArray* out) = 0;
    virtual bool IsGoal(_140788260_Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    _140788260_Node* buckets[20];
    _140788260_Node* bestNode;
    _140788260_Node* curNode;
    uint8_t pad120[0x18];
    _140788260_SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_BSFastNavmeshTriLocation_void_AddNode(void* ctx, _140788260_Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool _140788260_SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        _140788260_Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        _140788260_Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_BSFastNavmeshTriLocation_void_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    _140788260_Node* next = 0;
    uint32_t i = 0;
    _140788260_Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep
