// Functions of Havok/common/base/classes/reflections/hkAttributesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3e80
namespace ns_init_hkArrayTypeAttributeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkArrayTypeAttributeEnums[];
extern unsigned char hkArrayTypeAttributeClass_Members[];
extern unsigned char hkArrayTypeAttributeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkArrayTypeAttributeClass()
{
    hkClass_ctor(hkArrayTypeAttributeClass, "hkArrayTypeAttribute", 0, 1,
                  0, 0, hkArrayTypeAttributeEnums, 1, hkArrayTypeAttributeClass_Members, 1,
                  0, 0, 0, 0);
}
}   // namespace ns_init_hkArrayTypeAttributeClass

// @f4 0x142ae3ef0
namespace ns_init_hkArrayTypeAttributeClass_Members {
extern uint64_t hkArrayTypeAttributeArrayTypeEnum;
extern uint64_t hkArrayTypeAttributeClass_Members_0_m_enum;

void init_hkArrayTypeAttributeClass_Members()
{
    hkArrayTypeAttributeClass_Members_0_m_enum = hkArrayTypeAttributeArrayTypeEnum;
}
}   // namespace ns_init_hkArrayTypeAttributeClass_Members

// @f4 0x142ae3f00
namespace ns_init_hkDataObjectTypeAttributeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern char hkDataObjectTypeAttributeClass_2[];             // hkDataObjectTypeAttributeClass
extern const hkClassMember hkDataObjectTypeAttributeClass_Members[]; // hkDataObjectTypeAttribute class members

void hkClass_ctor(void* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, int describedVersion);

// src: STRING "hkDataObjectTypeAttribute" (dynamic initializer of its hkClass reflection object)
void InitHkDataObjectTypeAttributeClass()
{
    hkClass_ctor(hkDataObjectTypeAttributeClass_2, "hkDataObjectTypeAttribute", 0, 8, 0, 0, 0, 0, hkDataObjectTypeAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDataObjectTypeAttributeClass

// @f4 0x142ae3f60
namespace ns_init_hkDescriptionAttributeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkDescriptionAttributeClass;
extern hkClassMember const hkDescriptionAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDescriptionAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDescriptionAttribute()
{
    hkClass_ctor(&hkDescriptionAttributeClass, "hkDescriptionAttribute", 0, 8, 0, 0, 0, 0, hkDescriptionAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDescriptionAttributeClass

// @f4 0x142ae3fc0
namespace ns_init_hkDocumentationAttributeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkDocumentationAttributeClass;
extern hkClassMember const hkDocumentationAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDocumentationAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDocumentationAttribute()
{
    hkClass_ctor(&hkDocumentationAttributeClass, "hkDocumentationAttribute", 0, 8, 0, 0, 0, 0, hkDocumentationAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDocumentationAttributeClass
