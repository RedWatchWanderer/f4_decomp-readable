// Functions of Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5c10
namespace ns_finishLoadedObjecthkbParametricMotionGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbParametricMotionGenerator(void* apThis)
{
	if (apThis)
		hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbParametricMotionGenerator

// @f4 0x141de5c30
namespace ns_cleanupLoadedObjecthkbParametricMotionGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbParametricMotionGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbParametricMotionGenerator

// @f4 0x141de5c40
namespace ns_getVtablehkbParametricMotionGenerator {
void hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtablehkbParametricMotionGenerator()
{
    uint8_t buffer[0xF0];
    hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbParametricMotionGenerator

// @f4 0x142afe2f0
namespace ns_init_hkbParametricMotionGenerator_Members {
extern uint64_t hkbParametricMotionGeneratorMotionSpaceTypeEnum;
extern uint64_t hkbParametricMotionGenerator_Members_0_m_enum;

void init_hkbParametricMotionGenerator_Members()
{
    hkbParametricMotionGenerator_Members_0_m_enum = hkbParametricMotionGeneratorMotionSpaceTypeEnum;
}
}   // namespace ns_init_hkbParametricMotionGenerator_Members

// @f4 0x142afe300
namespace ns_init_hkbParametricMotionGeneratorClass {
extern unsigned char hkbParametricMotionGenerator_Default[];
extern unsigned char hkbParametricMotionGeneratorEnums[];
extern unsigned char hkbParametricMotionGenerator_Members[];
extern unsigned char hkbProceduralBlenderGeneratorClass[];
extern unsigned char hkbParametricMotionGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbParametricMotionGeneratorClass()
{
    hkClass_ctor(hkbParametricMotionGeneratorClass, "hkbParametricMotionGenerator", hkbProceduralBlenderGeneratorClass, 240, 0, 0, hkbParametricMotionGeneratorEnums, 1, hkbParametricMotionGenerator_Members, 7, hkbParametricMotionGenerator_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbParametricMotionGeneratorClass

// @f4 0x142afe380
namespace ns_init_hkbParametricMotionGeneratorTypeInfo {
extern const void* hkbParametricMotionGeneratorTypeInfo;
extern const void* hkbParametricMotionGeneratorTypeInfo_m_scopedName;
extern void (*hkbParametricMotionGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbParametricMotionGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbParametricMotionGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbParametricMotionGeneratorTypeInfo_m_size;
extern char str_hkbParametricMotionGenerator[];
extern char str_hkbParametricMotionGenerator_2[];
void* getVtablehkbParametricMotionGenerator();
void finishLoadedObjecthkbParametricMotionGenerator();
void cleanupLoadedObjecthkbParametricMotionGenerator();

void init_hkbParametricMotionGeneratorTypeInfo()
{
	void* pResult = getVtablehkbParametricMotionGenerator();
	hkbParametricMotionGeneratorTypeInfo = str_hkbParametricMotionGenerator;
	hkbParametricMotionGeneratorTypeInfo_m_scopedName = str_hkbParametricMotionGenerator_2;
	hkbParametricMotionGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbParametricMotionGenerator;
	hkbParametricMotionGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbParametricMotionGenerator;
	hkbParametricMotionGeneratorTypeInfo_m_vtable = pResult;
	hkbParametricMotionGeneratorTypeInfo_m_size = 0xf0;
}
}   // namespace ns_init_hkbParametricMotionGeneratorTypeInfo
