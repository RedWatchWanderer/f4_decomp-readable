#include "f4_common.h"
#include "MemoryManager.h"

// src: RTTI (the vftable named in the listing)
class CombatBehaviorChargePast;

extern uint32_t MemoryManager_Instance_uiinitFence;   // MemoryManager::FlagsMemoryManager

extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);   // MemoryManager::UpdateInitState

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

// The base of every node of the combat behavior trees; its members are not used here.
class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode();
    virtual ~CombatBehaviorTreeNode();

    static void operator delete(void* apPtr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
    }

    uint8_t unknown[0x20];
};

template <class Behavior, class Flag>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeNode
{
public:
    uint8_t flag;
};

CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>* CombatBehaviorTree_CreateObject_CombatBehaviorChargePast_bool(uint8_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>* node =
        (CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>*)
            MemoryManager_Instance_cbuffer.Allocate(sizeof(CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>), 0, false);
    if (node)
    {
        new (node) CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>();
        node->flag = *arData1;
        return node;
    }
    return node;
}
