// Functions of Havok/behavior/behavior/classes/reflections/hkbExpressionConditionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1419b3410
namespace ns_hkbExpressionCondition_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1419b3410 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbCondition
{
public:
    virtual ~hkbCondition();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbExpressionCondition : public hkbCondition
{
public:
    hkbExpressionCondition(hkFinishLoadedObjectFlag);

    hkStringPtr m_expression;   // 10
    uint8_t m_compiledExpressionSet[0x8];   // 18 hkRefPtr<hkbCompiledExpressionSet>
};

hkbExpressionCondition::hkbExpressionCondition(hkFinishLoadedObjectFlag flag)
    : m_expression(flag)
{
}
}   // namespace ns_hkbExpressionCondition_ctor_hkFinishLoadedObjectFlag
