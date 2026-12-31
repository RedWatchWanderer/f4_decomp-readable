// Functions of shared/ai/TESCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/TESCondition.h"
#include "enums/ENUM_COMPARISON_CONDITION.h"

// @f4 0x14072b050  shared/ai/TESCondition.cpp:601
bool TESCondition::CheckValue(int aiCondition, float afVal1, float afVal2)
{
    bool bresult = true;

    switch (aiCondition)
    {
    case CC_EQUAL: bresult = afVal1 == afVal2; break;
    case CC_NOT_EQUAL: bresult = afVal1 != afVal2; break;
    case CC_GREATER_THAN: bresult = afVal1 > afVal2; break;
    case CC_GREATER_THAN_EQUAL: bresult = afVal1 >= afVal2; break;
    case CC_LESS_THAN: bresult = afVal1 < afVal2; break;
    case CC_LESS_THAN_EQUAL: bresult = afVal1 <= afVal2; break;
    }

    return bresult;
}
