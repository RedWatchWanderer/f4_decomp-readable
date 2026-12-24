// Functions of Havok/common/base/classes/reflections/hkAttributesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae4020
namespace ns_init_hkGizmoAttributeClass {
extern unsigned char hkGizmoAttributeEnums[];
extern unsigned char hkGizmoAttributeClass_Members[];
extern unsigned char hkGizmoAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkGizmoAttributeClass()
{
    hkClass_ctor(hkGizmoAttributeClass, "hkGizmoAttribute", 0, 24, 0, 0, hkGizmoAttributeEnums, 1, hkGizmoAttributeClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkGizmoAttributeClass

// @f4 0x142ae4090
namespace ns_init_hkGizmoAttributeClass_Members {
extern uint64_t hkGizmoAttributeGizmoTypeEnum;
extern uint64_t hkGizmoAttributeClass_Members_2_m_enum;

void init_hkGizmoAttributeClass_Members()
{
    hkGizmoAttributeClass_Members_2_m_enum = hkGizmoAttributeGizmoTypeEnum;
}
}   // namespace ns_init_hkGizmoAttributeClass_Members

// @f4 0x142ae40a0
namespace ns_init_hkLinkAttributeClass {
extern unsigned char hkLinkAttributeEnums[];
extern unsigned char hkLinkAttributeClass_Members[];
extern unsigned char hkLinkAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkLinkAttributeClass()
{
    hkClass_ctor(hkLinkAttributeClass, "hkLinkAttribute", 0, 1, 0, 0, hkLinkAttributeEnums, 1, hkLinkAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkLinkAttributeClass

// @f4 0x142ae4110
namespace ns_init_hkLinkAttributeClass_Members {
extern uint64_t hkLinkAttributeLinkEnum;
extern uint64_t hkLinkAttributeClass_Members_0_m_enum;

void init_hkLinkAttributeClass_Members()
{
    hkLinkAttributeClass_Members_0_m_enum = hkLinkAttributeLinkEnum;
}
}   // namespace ns_init_hkLinkAttributeClass_Members

// @f4 0x142ae4120
namespace ns_init_hkModelerNodeTypeAttributeClass {
extern unsigned char hkModelerNodeTypeAttributeEnums[];
extern unsigned char hkModelerNodeTypeAttributeClass_Members[];
extern unsigned char hkModelerNodeTypeAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkModelerNodeTypeAttributeClass()
{
    hkClass_ctor(hkModelerNodeTypeAttributeClass, "hkModelerNodeTypeAttribute", 0, 1, 0, 0, hkModelerNodeTypeAttributeEnums, 1, hkModelerNodeTypeAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkModelerNodeTypeAttributeClass

// @f4 0x142ae4190
namespace ns_init_hkModelerNodeTypeAttributeClass_Members {
extern uint64_t hkModelerNodeTypeAttributeModelerTypeEnum;
extern uint64_t hkModelerNodeTypeAttributeClass_Members_0_m_enum;

void init_hkModelerNodeTypeAttributeClass_Members()
{
    hkModelerNodeTypeAttributeClass_Members_0_m_enum = hkModelerNodeTypeAttributeModelerTypeEnum;
}
}   // namespace ns_init_hkModelerNodeTypeAttributeClass_Members

// @f4 0x142ae41a0
namespace ns_init_hkPostFinishAttributeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkPostFinishAttributeClass;
extern hkClassMember const hkPostFinishAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkPostFinishAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkPostFinishAttribute()
{
    hkClass_ctor(&hkPostFinishAttributeClass, "hkPostFinishAttribute", 0, 8, 0, 0, 0, 0, hkPostFinishAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkPostFinishAttributeClass

// @f4 0x142ae4200
namespace ns_init_hkRangeInt32AttributeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRangeInt32AttributeClass_Members[];
extern unsigned char hkRangeInt32AttributeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRangeInt32AttributeClass()
{
    hkClass_ctor(hkRangeInt32AttributeClass, "hkRangeInt32Attribute", 0, 16,
                  0, 0, 0, 0, hkRangeInt32AttributeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRangeInt32AttributeClass

// @f4 0x142ae4260
namespace ns_init_hkRangeRealAttributeClass {
extern "C" {
extern unsigned char hkRangeRealAttributeClass[];
extern unsigned char hkRangeRealAttributeClass_Members[];
void *hkClass_ctor(void *dst, const char *name, void *p3, int n4,
                    void *p5, int n6, void *p7, int n8, void *p9, int n10,
                    void *p11, void *p12, int n13, int n14);
}

void *init_hkRangeRealAttributeClass()
{
    return hkClass_ctor(hkRangeRealAttributeClass, "hkRangeRealAttribute", 0, 16,
                         0, 0, 0, 0, hkRangeRealAttributeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRangeRealAttributeClass

// @f4 0x142ae42c0
namespace ns_init_hkScriptableAttributeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkScriptableAttributeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkScriptableAttributeClass()
{
    hkClass_ctor(hkScriptableAttributeClass, "hkScriptableAttribute", 0, 1,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkScriptableAttributeClass

// @f4 0x142ae4320
namespace ns_init_hkSemanticsAttributeClass {
extern unsigned char hkSemanticsAttributeEnums[];
extern unsigned char hkSemanticsAttributeClass_Members[];
extern unsigned char hkSemanticsAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSemanticsAttributeClass()
{
    hkClass_ctor(hkSemanticsAttributeClass, "hkSemanticsAttribute", 0, 1, 0, 0, hkSemanticsAttributeEnums, 1, hkSemanticsAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSemanticsAttributeClass

// @f4 0x142ae4390
namespace ns_init_hkSemanticsAttributeClass_Members {
extern uint64_t hkSemanticsAttributeSemanticsEnum;
extern uint64_t hkSemanticsAttributeClass_Members_0_m_enum;

void init_hkSemanticsAttributeClass_Members()
{
    hkSemanticsAttributeClass_Members_0_m_enum = hkSemanticsAttributeSemanticsEnum;
}
}   // namespace ns_init_hkSemanticsAttributeClass_Members

// @f4 0x142ae43a0
namespace ns_init_hkUiAttributeClass {
extern const char hkUiAttributeEnums[];
extern unsigned char hkUiAttributeClass_Members[];
extern unsigned char hkUiAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkUiAttributeClass()
{
    hkClass_ctor(hkUiAttributeClass, "hkUiAttribute", 0, 40, 0, 0, hkUiAttributeEnums, 1, hkUiAttributeClass_Members, 9, 0, 0, 0, 4);
}
}   // namespace ns_init_hkUiAttributeClass

// @f4 0x142ae4410
namespace ns_init_hkUiAttributeClass_Members {
extern uint64_t hkUiAttributeHideCriteriaEnum;
extern uint64_t hkUiAttributeClass_Members_2_m_enum;

void init_hkUiAttributeClass_Members()
{
    hkUiAttributeClass_Members_2_m_enum = hkUiAttributeHideCriteriaEnum;
}
}   // namespace ns_init_hkUiAttributeClass_Members
