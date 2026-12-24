// Functions of Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1b90
namespace ns_finishLoadedObjecthkbDockingGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbDockingGenerator(void* apThis)
{
	if (apThis)
		hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbDockingGenerator

// @f4 0x141de1bb0
namespace ns_cleanupLoadedObjecthkbDockingGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDockingGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDockingGenerator

// @f4 0x141de1bc0
namespace ns_getVtablehkbDockingGenerator {
// src: PC_PDB_2019 0x141de1bc0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbDockingGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbDockingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbDockingGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbDockingGenerator

// @f4 0x142afb4c0
namespace ns_init_hkbDockingGenerator_Members {
extern uint64_t hkbDockingGeneratorBlendTypeEnum;
extern uint64_t hkbDockingGenerator_Members_3_m_enum;
extern uint64_t hkbDockingGeneratorDockingFlagBitsEnum;
extern uint64_t hkbDockingGenerator_Members_4_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbDockingGenerator_Members() {
    hkbDockingGenerator_Members_3_m_enum = hkbDockingGeneratorBlendTypeEnum;
    hkbDockingGenerator_Members_4_m_enum = hkbDockingGeneratorDockingFlagBitsEnum;
}
}   // namespace ns_init_hkbDockingGenerator_Members

// @f4 0x142afb4e0
namespace ns_init_hkbDockingGeneratorClass {
extern unsigned char hkbDockingGeneratorEnums[];
extern const char hkbDockingGenerator_Default[];
extern unsigned char hkbDockingGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbDockingGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbDockingGeneratorClass()
{
    hkClass_ctor(hkbDockingGeneratorClass, "hkbDockingGenerator", hkbGeneratorClass, 224, 0, 0, hkbDockingGeneratorEnums, 2, hkbDockingGenerator_Members, 12, hkbDockingGenerator_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbDockingGeneratorClass

// @f4 0x142afb560
namespace ns_init_hkbDockingGeneratorTypeInfo {
extern const void* hkbDockingGeneratorTypeInfo;
extern const void* hkbDockingGeneratorTypeInfo_m_scopedName;
extern void (*hkbDockingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbDockingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbDockingGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbDockingGeneratorTypeInfo_m_size;
extern char string_2025[];
extern char string_2026[];
void* getVtablehkbDockingGenerator_hkbDockingGeneratorReflection();
void finishLoadedObjecthkbDockingGenerator();
void cleanupLoadedObjecthkbDockingGenerator();

void init_hkbDockingGeneratorTypeInfo()
{
	void* pResult = getVtablehkbDockingGenerator_hkbDockingGeneratorReflection();
	hkbDockingGeneratorTypeInfo = string_2025;
	hkbDockingGeneratorTypeInfo_m_scopedName = string_2026;
	hkbDockingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDockingGenerator;
	hkbDockingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDockingGenerator;
	hkbDockingGeneratorTypeInfo_m_vtable = pResult;
	hkbDockingGeneratorTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkbDockingGeneratorTypeInfo
