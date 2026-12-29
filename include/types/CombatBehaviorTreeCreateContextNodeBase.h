// CombatBehaviorTreeCreateContextNodeBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorTreeNode.h"

class CombatBehaviorContextBase;
class CombatBehaviorThread;

class CombatBehaviorTreeCreateContextNodeBase : public CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeCreateContextNodeBase();
    virtual void UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
};   // 0x28
