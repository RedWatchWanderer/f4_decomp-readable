// Functions of Havok/physics/physics/classes/reflections/hknpBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8370
namespace ns_init_hknpBody_Members {
extern uint64_t hknpBodySpuFlagsEnumEnum;
extern uint64_t hknpBody_Members_16_m_enum;

void init_hknpBody_Members()
{
    hknpBody_Members_16_m_enum = hknpBodySpuFlagsEnumEnum;
}
}   // namespace ns_init_hknpBody_Members

// @f4 0x142ae8380
namespace ns_init_hknpBodyCinfoClass {
extern unsigned char hknpBodyCinfo_Default[];
extern unsigned char hknpBodyCinfoClass_Members[];
extern unsigned char hknpBodyCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpBodyCinfoClass()
{
    hkClass_ctor(hknpBodyCinfoClass, "hknpBodyCinfo", 0, 96, 0, 0, 0, 0, hknpBodyCinfoClass_Members, 14, hknpBodyCinfo_Default, 0, 0, 2);
}
}   // namespace ns_init_hknpBodyCinfoClass

// @f4 0x142ae83f0
namespace ns_init_hknpBodyCinfoClass_Members {
extern uint64_t hknpBodySpuFlagsEnumEnum;
extern uint64_t hknpBodyCinfoClass_Members_12_m_enum;

void init_hknpBodyCinfoClass_Members()
{
    hknpBodyCinfoClass_Members_12_m_enum = hknpBodySpuFlagsEnumEnum;
}
}   // namespace ns_init_hknpBodyCinfoClass_Members

// @f4 0x142ae8400
namespace ns_init_hknpBodyClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpBodyClass_2;             // hknpBodyClass
extern const hkClassEnum hknpBodyEnums[]; // hknpBody enums
extern hkClassMember hknpBody_Members[];     // hknpBody members
extern const char hknpBody_Default[];        // hknpBody defaults

// src: STRING "hknpBody" (static construction of its reflection class)
void InitHknpBodyClass()
{
    hkClass_ctor(&hknpBodyClass_2, "hknpBody", 0, 0x90, 0, 0, hknpBodyEnums, 2, hknpBody_Members, 0x14, hknpBody_Default, 0,
                  0, 1);
}
}   // namespace ns_init_hknpBodyClass
