// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5740
namespace ns_finishLoadedObjecthkbModifierGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbModifierGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbModifierGenerator(void* apThis)
{
	if (apThis)
		hkbModifierGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbModifierGenerator

// @f4 0x141de5760
namespace ns_cleanupLoadedObjecthkbModifierGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbModifierGenerator

// @f4 0x141de5770
namespace ns_getVtablehkbModifierGenerator {
// src: PC_PDB_2019 0x141de5770
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbModifierGenerator
{
public:
	hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x98];
};

void* getVtablehkbModifierGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbModifierGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbModifierGenerator

// @f4 0x142afde10
namespace ns_init_hkbModifierGeneratorClass {
extern unsigned char hkbModifierGeneratorClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbModifierGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierGeneratorClass()
{
    hkClass_ctor(hkbModifierGeneratorClass, "hkbModifierGenerator", hkbGeneratorClass, 152, 0, 0, 0, 0, hkbModifierGeneratorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbModifierGeneratorClass

// @f4 0x142afde80
namespace ns_init_hkbModifierGeneratorTypeInfo {
extern const void* hkbModifierGeneratorTypeInfo;
extern const void* hkbModifierGeneratorTypeInfo_m_scopedName;
extern void (*hkbModifierGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbModifierGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbModifierGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbModifierGeneratorTypeInfo_m_size;
extern char string_1591[];
extern char string_2044[];
void* getVtablehkbModifierGenerator_hkbModifierGeneratorReflection();
void finishLoadedObjecthkbModifierGenerator();
void cleanupLoadedObjecthkbModifierGenerator();

void init_hkbModifierGeneratorTypeInfo()
{
	void* pResult = getVtablehkbModifierGenerator_hkbModifierGeneratorReflection();
	hkbModifierGeneratorTypeInfo = string_1591;
	hkbModifierGeneratorTypeInfo_m_scopedName = string_2044;
	hkbModifierGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbModifierGenerator;
	hkbModifierGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbModifierGenerator;
	hkbModifierGeneratorTypeInfo_m_vtable = pResult;
	hkbModifierGeneratorTypeInfo_m_size = 0x98;
}
}   // namespace ns_init_hkbModifierGeneratorTypeInfo
