// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5000
namespace ns_init_hkbVariableInfoClass {
extern unsigned char hkbVariableInfoEnums[];
extern unsigned char hkbVariableInfoClass_Members[];
extern unsigned char hkbVariableInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableInfoClass()
{
    hkClass_ctor(hkbVariableInfoClass, "hkbVariableInfo", 0, 6, 0, 0, hkbVariableInfoEnums, 1, hkbVariableInfoClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbVariableInfoClass

// @f4 0x142ae5070
namespace ns_init_hkbVariableInfoClass_Members {
extern uint64_t hkbVariableInfoVariableTypeEnum;
extern uint64_t hkbVariableInfoClass_Members_1_m_enum;

void init_hkbVariableInfoClass_Members()
{
    hkbVariableInfoClass_Members_1_m_enum = hkbVariableInfoVariableTypeEnum;
}
}   // namespace ns_init_hkbVariableInfoClass_Members
