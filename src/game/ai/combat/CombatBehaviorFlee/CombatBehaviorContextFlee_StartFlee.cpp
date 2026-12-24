#include "f4_common.h"

class CombatBehaviorContextFlee;
class CombatController;
class CombatDialogueManager;
class CombatBehaviorContextFlee {
public:
    bool StartFlee() const;
};
class CombatDialogueManager {
public:
    bool StartDialogue(::CombatController *, int, int, bool, float) const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x14113a870
bool CombatBehaviorContextFlee::StartFlee() const
{
    uint8_t *self = (uint8_t *)this;
    ((::CombatDialogueManager *)(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager))->StartDialogue((::CombatController *)(*(uint8_t **)(*(int64_t *)(CombatBehaviorController_pCurrentThread + 0x158) + 0x68)), 3, 0x1d, true, -1.0f);
    return true;
}
