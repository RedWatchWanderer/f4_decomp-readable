// Functions of Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd400
namespace ns_init_hkbKeyframeBonesModifierClass {
extern unsigned char hkbKeyframeBonesModifierClass_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbKeyframeBonesModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbKeyframeBonesModifierClass()
{
    hkClass_ctor(hkbKeyframeBonesModifierClass, "hkbKeyframeBonesModifier", hkbModifierClass_2, 112, 0, 0, 0, 0, hkbKeyframeBonesModifierClass_Members, 2, 0, 0, 0, 3);
}
}   // namespace ns_init_hkbKeyframeBonesModifierClass

// @f4 0x142afd470
namespace ns_init_hkbKeyframeBonesModifierKeyframeInfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbKeyframeBonesModifierKeyframeInfoClass;
extern hkClassMember const hkbKeyframeBonesModifier_KeyframeInfoClass_Members[];
extern unsigned char const hkbKeyframeBonesModifierKeyframeInfo_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbKeyframeBonesModifierKeyframeInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbKeyframeBonesModifierKeyframeInfo()
{
    hkClass_ctor(&hkbKeyframeBonesModifierKeyframeInfoClass, "hkbKeyframeBonesModifierKeyframeInfo", 0, 0x30, 0, 0,
                  0, 0, hkbKeyframeBonesModifier_KeyframeInfoClass_Members, 4, hkbKeyframeBonesModifierKeyframeInfo_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbKeyframeBonesModifierKeyframeInfoClass

// @f4 0x142afd4e0
namespace ns_init_hkbKeyframeBonesModifierTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbKeyframeBonesModifierTypeInfo;
const void* getVtablehkbKeyframeBonesModifier_hkbKeyframeBonesModifierReflection();
void finishLoadedObjecthkbKeyframeBonesModifier(void* object, int finishing);
void cleanupLoadedObjecthkbKeyframeBonesModifier(void* object);

// src: string ("hkbKeyframeBonesModifier" type info registration)
void InitTypeInfo_hkbKeyframeBonesModifier()
{
    const void* vtable = getVtablehkbKeyframeBonesModifier_hkbKeyframeBonesModifierReflection();
    hkbKeyframeBonesModifierTypeInfo.typeName = "hkbKeyframeBonesModifier";
    hkbKeyframeBonesModifierTypeInfo.scopedName = "!hkbKeyframeBonesModifier";
    hkbKeyframeBonesModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbKeyframeBonesModifier;
    hkbKeyframeBonesModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbKeyframeBonesModifier;
    hkbKeyframeBonesModifierTypeInfo.vtable = vtable;
    hkbKeyframeBonesModifierTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbKeyframeBonesModifierTypeInfo
