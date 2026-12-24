#include "f4_common.h"

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct PackageGroup;

struct PackageNode {
    uint64_t unk00;
    uint64_t unk08;
    PackageGroup* group;
};

struct PackageGroup {
    void CombatBehaviorTreeNode_AddChild(PackageNode* node);

    uint8_t unk00[0x18];
    PackageNode** nodes;
    uint32_t capacity;
};

// Starts the group with node as its only member.
void PackageGroup::CombatBehaviorTreeNode_AddChild(PackageNode* node) {
    uint32_t count = 1;
    capacity = count;
    nodes = new PackageNode*[count];
    nodes[0] = node;
    node->group = this;
}
