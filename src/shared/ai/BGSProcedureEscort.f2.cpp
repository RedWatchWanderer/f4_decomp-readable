// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1406d1940
namespace ns_BSPathingGoal_SetGoalRadius_BGSProcedureEscort {
extern "C" float real_7f7fffff;

struct BSPathingGoal {
    uint8_t unk00[0x44];
    float fGoalRadius;
};

void BSPathingGoal_SetGoalRadius_BGSProcedureEscort(BSPathingGoal* self, float val)
{
    if (val <= 0.0f)
    {
        self->fGoalRadius = real_7f7fffff;
    }
    else
    {
        self->fGoalRadius = val;
    }
}
}   // namespace ns_BSPathingGoal_SetGoalRadius_BGSProcedureEscort

// @f4 0x1406d19b0
namespace ns_BSPathingRequest_SetTargetRadius {
extern "C" float real_7f7fffff;

struct BSPathingRequest {
    uint8_t unk00[0x8c];
    float Goal_fGoalRadius;
};

void BSPathingRequest_SetTargetRadius(BSPathingRequest* self, float val)
{
    if (val <= 0.0f)
    {
        self->Goal_fGoalRadius = real_7f7fffff;
    }
    else
    {
        self->Goal_fGoalRadius = val;
    }
}
}   // namespace ns_BSPathingRequest_SetTargetRadius
