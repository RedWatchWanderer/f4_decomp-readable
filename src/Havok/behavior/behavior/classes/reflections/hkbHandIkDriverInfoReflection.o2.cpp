// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkDriverInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5620
namespace ns_init_hkbHandIkDriverInfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbHandIkDriverInfoClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassMember const hkbHandIkDriverInfoClass_Members[];
extern unsigned char const hkbHandIkDriverInfo_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbHandIkDriverInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbHandIkDriverInfo()
{
    hkClass_ctor(&hkbHandIkDriverInfoClass, "hkbHandIkDriverInfo", &hkReferencedObjectClass_2, 0x28, 0, 0,
                  0, 0, hkbHandIkDriverInfoClass_Members, 2, hkbHandIkDriverInfo_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbHandIkDriverInfoClass

// @f4 0x142ae5690
namespace ns_init_hkbHandIkDriverInfoClass_Members {
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t hkbHandIkDriverInfoClass_Members_1_m_enum;

void init_hkbHandIkDriverInfoClass_Members()
{
    hkbHandIkDriverInfoClass_Members_1_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace ns_init_hkbHandIkDriverInfoClass_Members

// @f4 0x142ae56a0
namespace ns_init_hkbHandIkDriverInfoHandClass {
extern unsigned char hkbHandIkDriverInfo_HandClass_Members[];
extern const char hkbHandIkDriverInfoHand_Default[];
extern unsigned char hkbHandIkDriverInfoHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkDriverInfoHandClass()
{
    hkClass_ctor(hkbHandIkDriverInfoHandClass, "hkbHandIkDriverInfoHand", 0, 96, 0, 0, 0, 0, hkbHandIkDriverInfo_HandClass_Members, 14, hkbHandIkDriverInfoHand_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbHandIkDriverInfoHandClass

// @f4 0x142ae5710
namespace ns_init_hkbHandIkDriverInfoTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbHandIkDriverInfo();
void finishLoadedObjecthkbHandIkDriverInfo();
void cleanupLoadedObjecthkbHandIkDriverInfo();

extern const char* hkbHandIkDriverInfoTypeInfo;
extern const char* hkbHandIkDriverInfoTypeInfo_m_scopedName;
extern void (*hkbHandIkDriverInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkDriverInfoTypeInfo_m_vtable;
extern uint64_t hkbHandIkDriverInfoTypeInfo_m_size;

void init_hkbHandIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbHandIkDriverInfo();
    hkbHandIkDriverInfoTypeInfo_m_size = 0x28;
    hkbHandIkDriverInfoTypeInfo = "hkbHandIkDriverInfo";
    hkbHandIkDriverInfoTypeInfo_m_scopedName = "!hkbHandIkDriverInfo";
    hkbHandIkDriverInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkDriverInfo;
    hkbHandIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkDriverInfo;
    hkbHandIkDriverInfoTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbHandIkDriverInfoTypeInfo
