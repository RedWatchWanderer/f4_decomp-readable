// Functions of Havok/physics/physics/classes/reflections/hknpConstraintCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8480
namespace ns_init_hknpConstraintCinfoClass {
extern unsigned char hknpConstraintCinfoClass_Members[];
extern unsigned char hknpConstraintCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpConstraintCinfoClass()
{
    hkClass_ctor(hknpConstraintCinfoClass, "hknpConstraintCinfo", 0, 24, 0, 0, 0, 0, hknpConstraintCinfoClass_Members, 4, 0, 0, 0, 2);
}
}   // namespace ns_init_hknpConstraintCinfoClass

// @f4 0x142ae84f0
namespace ns_init_hknpConstraintCinfoClass_Members {
extern uint64_t hknpConstraintFlagsEnumEnum;
extern uint64_t hknpConstraintCinfoClass_Members_3_m_enum;

void init_hknpConstraintCinfoClass_Members()
{
    hknpConstraintCinfoClass_Members_3_m_enum = hknpConstraintFlagsEnumEnum;
}
}   // namespace ns_init_hknpConstraintCinfoClass_Members
