// Functions of Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6da0
namespace ns_finishLoadedObjecthkbScriptGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbScriptGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbScriptGenerator(void* apThis)
{
	if (apThis)
		hkbScriptGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbScriptGenerator

// @f4 0x141de6dc0
namespace ns_cleanupLoadedObjecthkbScriptGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbScriptGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbScriptGenerator

// @f4 0x141de6dd0
namespace ns_getVtablehkbScriptGenerator {
// src: REASONED 0x141de6dd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbScriptGenerator
{
public:
	hkbScriptGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbScriptGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbScriptGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbScriptGenerator

// @f4 0x142afefd0
namespace ns_init_hkbScriptGeneratorClass {
extern unsigned char hkbScriptGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbScriptGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbScriptGeneratorClass()
{
    hkClass_ctor(hkbScriptGeneratorClass, "hkbScriptGenerator", hkbGeneratorClass, 208, 0, 0, 0, 0, hkbScriptGenerator_Members, 12, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbScriptGeneratorClass

// @f4 0x142aff040
namespace ns_init_hkbScriptGeneratorTypeInfo {
extern const void* hkbScriptGeneratorTypeInfo;
extern const void* hkbScriptGeneratorTypeInfo_m_scopedName;
extern void (*hkbScriptGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbScriptGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbScriptGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbScriptGeneratorTypeInfo_m_size;
extern char string_2051[];
extern char string_2052[];
void* getVtablehkbScriptGenerator_hkbScriptGeneratorReflection();
void finishLoadedObjecthkbScriptGenerator();
void cleanupLoadedObjecthkbScriptGenerator();

void init_hkbScriptGeneratorTypeInfo()
{
	void* pResult = getVtablehkbScriptGenerator_hkbScriptGeneratorReflection();
	hkbScriptGeneratorTypeInfo = string_2051;
	hkbScriptGeneratorTypeInfo_m_scopedName = string_2052;
	hkbScriptGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbScriptGenerator;
	hkbScriptGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbScriptGenerator;
	hkbScriptGeneratorTypeInfo_m_vtable = pResult;
	hkbScriptGeneratorTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hkbScriptGeneratorTypeInfo
