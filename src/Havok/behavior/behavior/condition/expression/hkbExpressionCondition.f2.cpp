// Functions of Havok/behavior/behavior/condition/expression/hkbExpressionCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1419b0620
namespace ns_hkbExpressionCondition_isTrue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;
class hkbCompiledExpressionSet
{
public:
    bool evaluateExpression(const hkbContext& context, int index, float& result) const;
};

struct hkbExpressionCondition
{
    uint8_t unknown000[0x18];
    hkbCompiledExpressionSet* compiledExpressionSet;
};

bool hkbExpressionCondition_isTrue(const hkbExpressionCondition& object, const hkbContext& context)
{
    float result = 0.0f;
    if (object.compiledExpressionSet->evaluateExpression(context, 0, result))
    {
        return result != 0.0f;
    }
    return false;
}
}   // namespace ns_hkbExpressionCondition_isTrue
