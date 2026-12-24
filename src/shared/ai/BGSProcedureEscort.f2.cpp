// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1406d1940
namespace ns_BSPathingGoal_SetGoalRadius_BGSProcedureEscort {
extern "C" float real_7f7fffff;

struct BSPathingGoal_SetGoalRadius_BGSProcedureEscort_Param {
    uint8_t unk00[0x44];
    float targetField;
};

void BSPathingGoal_SetGoalRadius_BGSProcedureEscort(BSPathingGoal_SetGoalRadius_BGSProcedureEscort_Param* self, float val)
{
    if (val <= 0.0f)
    {
        self->targetField = real_7f7fffff;
    }
    else
    {
        self->targetField = val;
    }
}
}   // namespace ns_BSPathingGoal_SetGoalRadius_BGSProcedureEscort

// @f4 0x1406d19b0
namespace ns_BSPathingRequest_SetTargetRadius {
extern "C" float real_7f7fffff;

struct BSPathingRequest_SetTargetRadius_Param {
    uint8_t unk00[0x8c];
    float targetField;
};

void BSPathingRequest_SetTargetRadius(BSPathingRequest_SetTargetRadius_Param* self, float val)
{
    if (val <= 0.0f)
    {
        self->targetField = real_7f7fffff;
    }
    else
    {
        self->targetField = val;
    }
}
}   // namespace ns_BSPathingRequest_SetTargetRadius
