// Functions of Havok/behavior/custom/classes/reflections/BGSGamebryoSequenceGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df01c0
namespace ns_finishLoadedObjectBGSGamebryoSequenceGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BGSGamebryoSequenceGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBGSGamebryoSequenceGenerator(void* apThis)
{
	if (apThis)
		BGSGamebryoSequenceGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBGSGamebryoSequenceGenerator

// @f4 0x141df01e0
namespace ns_cleanupLoadedObjectBGSGamebryoSequenceGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBGSGamebryoSequenceGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBGSGamebryoSequenceGenerator

// @f4 0x141df01f0
namespace ns_getVtableBGSGamebryoSequenceGenerator {
void BGSGamebryoSequenceGenerator_ctor_hkFinishLoadedObjectFlag(void* out, int value);

void* getVtableBGSGamebryoSequenceGenerator()
{
    uint8_t buffer[0xb8];
    BGSGamebryoSequenceGenerator_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtableBGSGamebryoSequenceGenerator

// @f4 0x142b05c40
namespace ns_init_BGSGamebryoSequenceGenerator_Members {
extern uint64_t BGSGamebryoSequenceGeneratorBlendModeFunctionEnum;
extern uint64_t BGSGamebryoSequenceGenerator_Members_1_m_enum;
extern uint64_t BGSGamebryoSequenceGeneratorUseTimeVariableEnum;
extern uint64_t BGSGamebryoSequenceGenerator_Members_3_m_enum;

// src: REASONED; Copies two static values in order.
void init_BGSGamebryoSequenceGenerator_Members() {
    BGSGamebryoSequenceGenerator_Members_1_m_enum = BGSGamebryoSequenceGeneratorBlendModeFunctionEnum;
    BGSGamebryoSequenceGenerator_Members_3_m_enum = BGSGamebryoSequenceGeneratorUseTimeVariableEnum;
}
}   // namespace ns_init_BGSGamebryoSequenceGenerator_Members

// @f4 0x142b05c60
namespace ns_init_BGSGamebryoSequenceGeneratorClass {
extern unsigned char BGSGamebryoSequenceGeneratorEnums[];
extern unsigned char BGSGamebryoSequenceGenerator_Default[];
extern unsigned char BGSGamebryoSequenceGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BGSGamebryoSequenceGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BGSGamebryoSequenceGeneratorClass()
{
    hkClass_ctor(BGSGamebryoSequenceGeneratorClass, "BGSGamebryoSequenceGenerator", hkbGeneratorClass, 184, 0, 0, BGSGamebryoSequenceGeneratorEnums, 2, BGSGamebryoSequenceGenerator_Members, 9, BGSGamebryoSequenceGenerator_Default, 0, 0, 2);
}
}   // namespace ns_init_BGSGamebryoSequenceGeneratorClass

// @f4 0x142b05ce0
namespace ns_init_BGSGamebryoSequenceGeneratorTypeInfo {
extern const void* BGSGamebryoSequenceGeneratorTypeInfo;
extern const void* BGSGamebryoSequenceGeneratorTypeInfo_m_scopedName;
extern void (*BGSGamebryoSequenceGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BGSGamebryoSequenceGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BGSGamebryoSequenceGeneratorTypeInfo_m_vtable;
extern unsigned __int64 BGSGamebryoSequenceGeneratorTypeInfo_m_size;
extern char str_BGSGamebryoSequenceGenerator[];
extern char str_BGSGamebryoSequenceGenerator_2[];
void* getVtableBGSGamebryoSequenceGenerator();
void finishLoadedObjectBGSGamebryoSequenceGenerator();
void cleanupLoadedObjectBGSGamebryoSequenceGenerator();

void init_BGSGamebryoSequenceGeneratorTypeInfo()
{
	void* pResult = getVtableBGSGamebryoSequenceGenerator();
	BGSGamebryoSequenceGeneratorTypeInfo = str_BGSGamebryoSequenceGenerator;
	BGSGamebryoSequenceGeneratorTypeInfo_m_scopedName = str_BGSGamebryoSequenceGenerator_2;
	BGSGamebryoSequenceGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBGSGamebryoSequenceGenerator;
	BGSGamebryoSequenceGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBGSGamebryoSequenceGenerator;
	BGSGamebryoSequenceGeneratorTypeInfo_m_vtable = pResult;
	BGSGamebryoSequenceGeneratorTypeInfo_m_size = 0xb8;
}
}   // namespace ns_init_BGSGamebryoSequenceGeneratorTypeInfo
