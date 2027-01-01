#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
}

struct CombatBehaviorTreeNode;

struct PackageNode {
    uint64_t unk00;
    uint64_t Name;
    CombatBehaviorTreeNode* pParent;
};

struct CombatBehaviorTreeNode {
    void CombatBehaviorTreeNode_AddChild(PackageNode* node);

    uint8_t unk00[0x18];
    PackageNode** pChildArray;
    uint32_t uiChildCount;
};

// Starts the group with node as its only member.
void CombatBehaviorTreeNode::CombatBehaviorTreeNode_AddChild(PackageNode* apChild) {
    uint32_t count = 1;
    uiChildCount = count;
    pChildArray = new PackageNode*[count];
    pChildArray[0] = apChild;
    apChild->pParent = this;
}
