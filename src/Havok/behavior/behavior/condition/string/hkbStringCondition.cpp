// Functions of Havok/behavior/behavior/condition/string/hkbStringCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5f90
namespace ns_hkbStringCondition_isTrue {
extern void* hkbStringCondition_m_evaluationFunction;
extern uint8_t hkbStringCondition_m_defaultReturnValue;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

uint8_t hkbStringCondition_isTrue(Object* object)
{
    void* fn = hkbStringCondition_m_evaluationFunction;
    if (fn == 0)
        return hkbStringCondition_m_defaultReturnValue;
    uint64_t arg = object->field10 & ~(uint64_t)1;
    return ((uint8_t (*)(uint64_t))fn)(arg);
}
}   // namespace ns_hkbStringCondition_isTrue
