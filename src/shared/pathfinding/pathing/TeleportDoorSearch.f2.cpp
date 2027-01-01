// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14077d800  bspathfinding/astarsearch.h:610
unsigned char BSTBTreePolicy_GetAtImpl_ParentSpaceNode(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_ParentSpaceNode(__int64);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(__int64, __int64, __int64);

int AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(__int64 value, __int64 aiKey, float afCost, __int64 arHelper, __int64 arpRetNode)
{
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 nodeData;
    __int64 ptr5;
    __int64 interiorCell;
    __int64 ptr6;
    __int64 value6;
    __int64 value3 = value + 80;
    if (BSTBTreePolicy_GetAtImpl_ParentSpaceNode(value3, (__int64)&aiKey, arpRetNode) != 0) {
        ptr = *(__int64*)arpRetNode;
        if (!(afCost < *(float*)ptr)) {
            result = 2;
        } else {
            ptr2 = *(__int64*)(ptr + 0x48);
            if (ptr2 != 0) {
                *(__int64*)ptr2 = *(__int64*)(ptr + 0x50);
            }
            ptr3 = *(__int64*)(ptr + 0x50);
            if (ptr3 != 0) {
                *(__int64*)(ptr3 + 0x48) = *(__int64*)(ptr + 0x48);
            }
            *(__int64*)(ptr + 0x48) = 0;
            *(__int64*)(ptr + 0x50) = 0;
            *(float*)*(__int64*)arpRetNode = afCost;
            result = (unsigned int)0 + 1;
        }
    } else {
        value4 = *(__int64*)arHelper;
        nodeData = *(__int64*)(arHelper + 8);
        ptr5 = BSTObjectArena_Reserve_ParentSpaceNode(value4);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = 0;
            *(__int64*)(ptr5 + 8) = *(__int64*)nodeData;
            *(__int64*)(ptr5 + 0x10) = *(__int64*)(nodeData + 8);
            interiorCell = *(__int64*)(nodeData + 0x10);
            *(__int64*)(ptr5 + 0x38) = 0;
            *(__int64*)(ptr5 + 0x40) = 0;
            *(__int64*)(ptr5 + 0x48) = 0;
            *(__int64*)(ptr5 + 0x50) = 0;
            *(__int64*)(ptr5 + 0x18) = interiorCell;
        } else {
            ptr5 = 0;
        }
        *(__int64*)arpRetNode = ptr5;
        *(__int64*)(ptr5 + 0x38) = aiKey;
        ptr6 = *(__int64*)arpRetNode;
        value6 = value3;
        *(float*)ptr6 = afCost;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(value6, (__int64)&aiKey, arpRetNode);
        result = 0;
    }
    return result;
}

// @f4 0x14077f100  bspathfinding/astarsearch.h:521
// src: PDB 1.10.155 name AStarSearch::BuildPathStep.
struct Node {
    float fCost;
    float fHeuristic;
    uint8_t pad08[0x38];
    Node* pParentAStarNode;
    Node** ppPrevNode;
    Node* pNextNode;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData;
    };
    uint32_t iSize;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? &inlineData : heapData;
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

    bool BuildPathStep();
};

extern "C" void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
bool SearchCtx::BuildPathStep() {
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
        AStarQueue_ParentSpaceNode_TeleportLink_AddNode(bucketState68, n);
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
