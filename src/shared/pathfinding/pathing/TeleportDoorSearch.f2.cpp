// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14077d800
namespace ns_AStarSearch_GetOrCreateAStarNode_TeleportDoorSearch {
unsigned char BSTBTreePolicy_GetAtImpl_u_int64_AStarNode_ParentSpaceNode_TeleportLink(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_TeleportDoorSearch(__int64);
void BSTBTreePolicy_SetAtImpl_u_int64_AStarNode_ParentSpaceNode_TeleportLink(__int64, __int64, __int64);

int AStarSearch_GetOrCreateAStarNode_TeleportDoorSearch(__int64 value, __int64 value2, float x, __int64 obj, __int64 obj2)
{
    __int64 value3;
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value5;
    __int64 ptr6;
    __int64 value6;
    value3 = value + 80;
    if (BSTBTreePolicy_GetAtImpl_u_int64_AStarNode_ParentSpaceNode_TeleportLink(value3, (__int64)&value2, obj2) != 0) {
        ptr = *(__int64*)obj2;
        if (!(x < *(float*)ptr)) {
            result = 2;
            goto done;
        }
        ptr2 = *(__int64*)((char*)ptr + 0x48);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)((char*)ptr + 0x50);
        }
        ptr3 = *(__int64*)((char*)ptr + 0x50);
        if (ptr3 != 0) {
            *(__int64*)((char*)ptr3 + 0x48) = *(__int64*)((char*)ptr + 0x48);
        }
        *(__int64*)((char*)ptr + 0x48) = 0;
        *(__int64*)((char*)ptr + 0x50) = 0;
        *(float*)*(__int64*)obj2 = x;
        result = (unsigned int)0 + 1;
        goto done;
    }
    value4 = *(__int64*)obj;
    ptr4 = *(__int64*)((char*)obj + 8);
    ptr5 = BSTObjectArena_Reserve_TeleportDoorSearch(value4);
    if (ptr5 != 0) {
        *(__int64*)ptr5 = 0;
        *(__int64*)((char*)ptr5 + 8) = *(__int64*)ptr4;
        *(__int64*)((char*)ptr5 + 0x10) = *(__int64*)((char*)ptr4 + 8);
        value5 = *(__int64*)((char*)ptr4 + 0x10);
        *(__int64*)((char*)ptr5 + 0x38) = 0;
        *(__int64*)((char*)ptr5 + 0x40) = 0;
        *(__int64*)((char*)ptr5 + 0x48) = 0;
        *(__int64*)((char*)ptr5 + 0x50) = 0;
        *(__int64*)((char*)ptr5 + 0x18) = value5;
    } else {
        ptr5 = 0;
    }
    *(__int64*)obj2 = ptr5;
    *(__int64*)((char*)ptr5 + 0x38) = value2;
    ptr6 = *(__int64*)obj2;
    value6 = value3;
    *(float*)ptr6 = x;
    BSTBTreePolicy_SetAtImpl_u_int64_AStarNode_ParentSpaceNode_TeleportLink(value6, (__int64)&value2, obj2);
    result = 0;
    done:
    return result;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_TeleportDoorSearch

// @f4 0x14077f100
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep {
struct _14077f100_Node {
    float f00;
    float f04;
    uint8_t pad08[0x38];
    _14077f100_Node* parent;
    _14077f100_Node** prev;
    _14077f100_Node* next;
};

struct _14077f100_SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        _14077f100_Node** heapData;
        _14077f100_Node* inlineData;
    };
    uint32_t size;

    _14077f100_Node** Data() {
        return (capacityFlags & 0x80000000u) ? &inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct _14077f100_SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(_14077f100_Node* n, _14077f100_SmallArray* out) = 0;
    virtual bool IsGoal(_14077f100_Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    _14077f100_Node* buckets[20];
    _14077f100_Node* bestNode;
    _14077f100_Node* curNode;
    uint8_t pad120[0x18];
    _14077f100_SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(void* ctx, _14077f100_Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool _14077f100_SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        _14077f100_Node* n = arr.Data()[i];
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
        _14077f100_Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_ParentSpaceNode_TeleportLink_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    _14077f100_Node* next = 0;
    uint32_t i = 0;
    _14077f100_Node** b = buckets;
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
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep
