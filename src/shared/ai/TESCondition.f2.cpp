// Functions of shared/ai/TESCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/TESCondition.h"

// @f4 0x14072b050
bool TESCondition::CheckValue(int aiCondition, float afVal1, float afVal2)
{
    bool result = true;

    switch (aiCondition)
    {
    case 0: result = afVal1 == afVal2; break;
    case 1: result = afVal1 != afVal2; break;
    case 2: result = afVal1 > afVal2; break;
    case 3: result = afVal1 >= afVal2; break;
    case 4: result = afVal1 < afVal2; break;
    case 5: result = afVal1 <= afVal2; break;
    }

    return result;
}
