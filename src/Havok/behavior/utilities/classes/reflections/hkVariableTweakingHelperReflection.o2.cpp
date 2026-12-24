// Functions of Havok/behavior/utilities/classes/reflections/hkVariableTweakingHelperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b05450
namespace ns_init_hkVariableTweakingHelperBoolVariableInfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkVariableTweakingHelperBoolVariableInfoClass;
extern const hkClassMember hkVariableTweakingHelper_BoolVariableInfoClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkVariableTweakingHelperBoolVariableInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkVariableTweakingHelperBoolVariableInfo()
{
    hkClass_ctor(&hkVariableTweakingHelperBoolVariableInfoClass, "hkVariableTweakingHelperBoolVariableInfo", 0, 0x10,
                  0, 0, 0, 0, hkVariableTweakingHelper_BoolVariableInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVariableTweakingHelperBoolVariableInfoClass

// @f4 0x142b054b0
namespace ns_init_hkVariableTweakingHelperClass {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass hkVariableTweakingHelperClass;
extern const hkClassMember hkVariableTweakingHelper_Members[];

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of hkVariableTweakingHelper at startup.
void init_hkVariableTweakingHelperClass()
{
    hkClass_ctor(&hkVariableTweakingHelperClass, "hkVariableTweakingHelper", 0, 0x88, 0, 0, 0, 0, hkVariableTweakingHelper_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVariableTweakingHelperClass

// @f4 0x142b05510
namespace ns_init_hkVariableTweakingHelperIntVariableInfoClass {
extern unsigned char hkVariableTweakingHelper_IntVariableInfoClass_Members[];
extern unsigned char hkVariableTweakingHelperIntVariableInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVariableTweakingHelperIntVariableInfoClass()
{
    hkClass_ctor(hkVariableTweakingHelperIntVariableInfoClass, "hkVariableTweakingHelperIntVariableInfo", 0, 16, 0, 0, 0, 0, hkVariableTweakingHelper_IntVariableInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVariableTweakingHelperIntVariableInfoClass

// @f4 0x142b05570
namespace ns_init_hkVariableTweakingHelperRealVariableInfoClass {
extern unsigned char hkVariableTweakingHelper_RealVariableInfoClass_Members[];
extern unsigned char hkVariableTweakingHelperRealVariableInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVariableTweakingHelperRealVariableInfoClass()
{
    hkClass_ctor(hkVariableTweakingHelperRealVariableInfoClass, "hkVariableTweakingHelperRealVariableInfo", 0, 16, 0, 0, 0, 0, hkVariableTweakingHelper_RealVariableInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVariableTweakingHelperRealVariableInfoClass

// @f4 0x142b055d0
namespace ns_init_hkVariableTweakingHelperVector4VariableInfoClass {
extern unsigned char hkVariableTweakingHelper_Vector4VariableInfoClass_Members[];
extern unsigned char hkVariableTweakingHelperVector4VariableInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVariableTweakingHelperVector4VariableInfoClass()
{
    hkClass_ctor(hkVariableTweakingHelperVector4VariableInfoClass, "hkVariableTweakingHelperVector4VariableInfo", 0, 32, 0, 0, 0, 0, hkVariableTweakingHelper_Vector4VariableInfoClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVariableTweakingHelperVector4VariableInfoClass
