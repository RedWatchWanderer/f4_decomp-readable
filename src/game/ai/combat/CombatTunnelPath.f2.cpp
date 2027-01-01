// Functions of game/ai/combat/CombatTunnelPath in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include "AITimer.h"
#include "layout/BSPathingSolution.h"
#include "layout/BSTArray_BSPathingNode_BSTArrayHeapAllocator.h"
#include "layout/BSTSmartPointer_BSPathingSolution.h"

// @f4 0x1409b9dd0  game/ai/combat/CombatTunnelPath.cpp:178
namespace ns_CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent {
struct CombatTunnelPathController   // the members used here
{
    char pad00[0x20];
    layout::BSTSmartPointer_BSPathingSolution spPath;   // 0x20
    char pad28[0x8];
    AITimer TunnelTimer;   // 0x30
    AITimer UpdateTimer;   // 0x38
};

struct MovementMessage {
    virtual void s0();
    virtual void s1();
    virtual int s2(__int64);
    ~MovementMessage() throw() {}
};

extern float fCombatPathingTunnelControllerUpdateTime_uValue_str;
extern float AITimer_fTimer;
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void*, void*);
unsigned int CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType();

void CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent(CombatTunnelPathController* a0, __int64 arEvent)
{
    CombatTunnelPathController* self = a0;
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper((void*)(&self->spPath), (void*)(arEvent + 8));
    layout::BSPathingSolution* spPath = self->spPath.pPtr;
    unsigned int index = 0;
    unsigned char found = 0;
    if (spPath->CurrentPathingNodes.iSize > index) {
        for (;;) {
            if (found) goto L_77;
            __int64 array = reinterpret_cast<__int64>(spPath->CurrentPathingNodes.pBuffer);
            uint64_t offset = (uint64_t)index * 9;
            __int64 elem = *(__int64*)(array + offset * 8 + 0x30);
            if (elem != 0) {
                int r = ((MovementMessage*)elem)->s2(reinterpret_cast<__int64>(spPath));
                unsigned int c = CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType();
                if (r == c) {
                    found = 1;
                    goto advance;
                }
            }
            found = 0;
        advance:
            spPath = self->spPath.pPtr;
            index++;
            if (index < spPath->CurrentPathingNodes.iSize) continue;
            break;
        }
    }
    if (!found) goto L_a7;
L_77:
    {
        float f = -FLT_MAX;
        if (f < self->UpdateTimer.fTargetTime) goto end;
        if (f < self->TunnelTimer.fTargetTime) goto end;
        float v1 = fCombatPathingTunnelControllerUpdateTime_uValue_str;
        float v0 = AITimer_fTimer;
        self->UpdateTimer.fStartTime = v0;
        self->UpdateTimer.fTargetTime = v1;
        goto end;
    }
L_a7:
    *reinterpret_cast<int*>(&self->UpdateTimer.fStartTime) = -8388609;
    *reinterpret_cast<int*>(&self->UpdateTimer.fTargetTime) = -8388609;
end:
    ;
}
}   // namespace ns_CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent

// @f4 0x1409bbb90  game/ai/AITimer.h:49


// src: reasoned name. Whether the value lies between real_ff7fffff and 0.
bool AITimer::IsForced() const
{
    float value = fTargetTime;
    if (value > -FLT_MAX && value < 0.0f) {
        return true;
    }
    return false;
}
