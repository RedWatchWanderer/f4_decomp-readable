// Functions of Havok/behavior/custom/classes/reflections/BSOffsetAnimationGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1bb0
namespace ns_finishLoadedObjectBSOffsetAnimationGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSOffsetAnimationGenerator(void* apThis)
{
	if (apThis)
		BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSOffsetAnimationGenerator

// @f4 0x141df1bd0
namespace ns_cleanupLoadedObjectBSOffsetAnimationGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSOffsetAnimationGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSOffsetAnimationGenerator

// @f4 0x141df1be0
namespace ns_getVtableBSOffsetAnimationGenerator {
void BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtableBSOffsetAnimationGenerator()
{
    uint8_t buffer[0xF0];
    BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtableBSOffsetAnimationGenerator

// @f4 0x142b07e00
namespace ns_init_BSOffsetAnimationGeneratorClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass BSOffsetAnimationGeneratorClass;
extern const hkClass hkbGeneratorClass;
extern const hkClassMember BSOffsetAnimationGenerator_Members; extern const char BSOffsetAnimationGenerator_Default;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_BSOffsetAnimationGeneratorClass()
{
    hkClass_ctor(&BSOffsetAnimationGeneratorClass, "BSOffsetAnimationGenerator", &hkbGeneratorClass,
                  0xf0, 0, 0, 0, 0, &BSOffsetAnimationGenerator_Members, 11, &BSOffsetAnimationGenerator_Default, 0, 0, 1);
}
}   // namespace ns_init_BSOffsetAnimationGeneratorClass

// @f4 0x142b07e70
namespace ns_init_BSOffsetAnimationGeneratorTypeInfo {
extern const void* BSOffsetAnimationGeneratorTypeInfo;
extern const void* BSOffsetAnimationGeneratorTypeInfo_m_scopedName;
extern void (*BSOffsetAnimationGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSOffsetAnimationGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSOffsetAnimationGeneratorTypeInfo_m_vtable;
extern unsigned __int64 BSOffsetAnimationGeneratorTypeInfo_m_size;
extern char str_BSOffsetAnimationGenerator[];
extern char str_BSOffsetAnimationGenerator_2[];
void* getVtableBSOffsetAnimationGenerator();
void finishLoadedObjectBSOffsetAnimationGenerator();
void cleanupLoadedObjectBSOffsetAnimationGenerator();

void init_BSOffsetAnimationGeneratorTypeInfo()
{
	void* pResult = getVtableBSOffsetAnimationGenerator();
	BSOffsetAnimationGeneratorTypeInfo = str_BSOffsetAnimationGenerator;
	BSOffsetAnimationGeneratorTypeInfo_m_scopedName = str_BSOffsetAnimationGenerator_2;
	BSOffsetAnimationGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSOffsetAnimationGenerator;
	BSOffsetAnimationGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSOffsetAnimationGenerator;
	BSOffsetAnimationGeneratorTypeInfo_m_vtable = pResult;
	BSOffsetAnimationGeneratorTypeInfo_m_size = 0xf0;
}
}   // namespace ns_init_BSOffsetAnimationGeneratorTypeInfo
