// Functions of shared/ai/TESCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14072b050
namespace ns_TESCondition_CheckValue {
bool TESCondition_CheckValue(int comparison, float first, float second)
{
    bool result = true;

    switch (comparison)
    {
    case 0: result = first == second; break;
    case 1: result = first != second; break;
    case 2: result = first > second; break;
    case 3: result = first >= second; break;
    case 4: result = first < second; break;
    case 5: result = first <= second; break;
    }

    return result;
}
}   // namespace ns_TESCondition_CheckValue
