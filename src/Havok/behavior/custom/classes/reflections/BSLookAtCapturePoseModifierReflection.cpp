// Functions of Havok/behavior/custom/classes/reflections/BSLookAtCapturePoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1800
namespace ns_finishLoadedObjectBSLookAtCapturePoseModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSLookAtCapturePoseModifier(void* apThis)
{
	if (apThis)
		BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSLookAtCapturePoseModifier

// @f4 0x141df1820
namespace ns_cleanupLoadedObjectBSLookAtCapturePoseModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLookAtCapturePoseModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSLookAtCapturePoseModifier

// @f4 0x141df1830
namespace ns_getVtableBSLookAtCapturePoseModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLookAtCapturePoseModifier()
{
    Result result;
    BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSLookAtCapturePoseModifier

// @f4 0x142b078c0
namespace ns_init_BSLookAtCapturePoseModifierClass {
class hkClass;
class hkClassMember;

extern hkClass BSLookAtCapturePoseModifierClass;                 // BSLookAtCapturePoseModifier's class
extern hkClass hkbModifierClass_2;                 // its parent class
extern const hkClassMember BSLookAtCapturePoseModifier_Members[];   // its declared members
extern const uint8_t BSLookAtCapturePoseModifier_Default[];         // its default values
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "BSLookAtCapturePoseModifier" (dynamic initializer of the class's reflection data)
void InitBSLookAtCapturePoseModifierClass()
{
    hkClass_ctor(&BSLookAtCapturePoseModifierClass, "BSLookAtCapturePoseModifier", &hkbModifierClass_2, 0x60, nullptr, 0, nullptr, 0,
                  BSLookAtCapturePoseModifier_Members, 3, BSLookAtCapturePoseModifier_Default, nullptr, 0, 0);
}
}   // namespace ns_init_BSLookAtCapturePoseModifierClass

// @f4 0x142b07930
namespace ns_init_BSLookAtCapturePoseModifierTypeInfo {
extern const char* BSLookAtCapturePoseModifierTypeInfo;
extern const char* BSLookAtCapturePoseModifierTypeInfo_m_scopedName;
extern void* BSLookAtCapturePoseModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSLookAtCapturePoseModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSLookAtCapturePoseModifierTypeInfo_m_vtable;
extern unsigned __int64 BSLookAtCapturePoseModifierTypeInfo_m_size;
void* getVtableBSLookAtCapturePoseModifier();
void finishLoadedObjectBSLookAtCapturePoseModifier(void* apObject);
void cleanupLoadedObjectBSLookAtCapturePoseModifier(void* apObject);

void init_BSLookAtCapturePoseModifierTypeInfo()
{
	void* pType = getVtableBSLookAtCapturePoseModifier();
	BSLookAtCapturePoseModifierTypeInfo = "BSLookAtCapturePoseModifier";
	BSLookAtCapturePoseModifierTypeInfo_m_scopedName = "!BSLookAtCapturePoseModifier";
	BSLookAtCapturePoseModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSLookAtCapturePoseModifier;
	BSLookAtCapturePoseModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSLookAtCapturePoseModifier;
	BSLookAtCapturePoseModifierTypeInfo_m_vtable = pType;
	BSLookAtCapturePoseModifierTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_BSLookAtCapturePoseModifierTypeInfo
