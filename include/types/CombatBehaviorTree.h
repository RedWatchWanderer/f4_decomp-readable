// CombatBehaviorTree: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class CombatBehaviorTreeNode;

class CombatBehaviorTree
{
public:
    virtual void Initialize();
    bool ValidateTree() const;
    void CreateTree(CombatBehaviorTreeNode *);

    BSFixedString Name;   // 0x8
    CombatBehaviorTreeNode *pRoot;   // 0x10
};   // 0x18
