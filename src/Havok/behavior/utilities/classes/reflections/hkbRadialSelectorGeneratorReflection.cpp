// Functions of Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def410
namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo() {
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo

// @f4 0x141def420
namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair() {
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair

// @f4 0x141def430
namespace ns_finishLoadedObjecthkbRadialSelectorGenerator {
void hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbRadialSelectorGenerator(void* object)
{
    if (object != 0)
        hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbRadialSelectorGenerator

// @f4 0x141def450
namespace ns_cleanupLoadedObjecthkbRadialSelectorGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbRadialSelectorGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGenerator

// @f4 0x141def460
namespace ns_getVtablehkbRadialSelectorGenerator {
// src: REASONED 0x141def460
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRadialSelectorGenerator
{
public:
	hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbRadialSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRadialSelectorGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbRadialSelectorGenerator

// @f4 0x142b05100
namespace ns_init_hkbRadialSelectorGeneratorClass {
extern unsigned char hkbRadialSelectorGenerator_Default[];
extern unsigned char hkbRadialSelectorGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbRadialSelectorGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorClass, "hkbRadialSelectorGenerator", hkbGeneratorClass, 184, 0, 0, 0, 0, hkbRadialSelectorGenerator_Members, 8, hkbRadialSelectorGenerator_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRadialSelectorGeneratorClass

// @f4 0x142b05170
namespace ns_init_hkbRadialSelectorGeneratorGeneratorInfoClass {
extern unsigned char hkbRadialSelectorGenerator_GeneratorInfoClass_Members[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorInfo_Default[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorGeneratorInfoClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorGeneratorInfoClass, "hkbRadialSelectorGeneratorGeneratorInfo", 0, 16, 0, 0, 0, 0, hkbRadialSelectorGenerator_GeneratorInfoClass_Members, 3, hkbRadialSelectorGeneratorGeneratorInfo_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRadialSelectorGeneratorGeneratorInfoClass

// @f4 0x142b051e0
namespace ns_init_hkbRadialSelectorGeneratorGeneratorPairClass {
extern unsigned char hkbRadialSelectorGenerator_GeneratorPairClass_Members[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorPair_Default[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorGeneratorPairClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorGeneratorPairClass, "hkbRadialSelectorGeneratorGeneratorPair", 0, 40, 0, 0, 0, 0, hkbRadialSelectorGenerator_GeneratorPairClass_Members, 3, hkbRadialSelectorGeneratorGeneratorPair_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRadialSelectorGeneratorGeneratorPairClass

// @f4 0x142b05250
namespace ns_init_hkbRadialSelectorGeneratorTypeInfo {
extern const void* hkbRadialSelectorGeneratorTypeInfo;
extern const void* hkbRadialSelectorGeneratorTypeInfo_m_scopedName;
extern void (*hkbRadialSelectorGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbRadialSelectorGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbRadialSelectorGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbRadialSelectorGeneratorTypeInfo_m_size;
extern char str_hkbRadialSelectorGenerator[];
extern char str_hkbRadialSelectorGenerator_2[];
void* getVtablehkbRadialSelectorGenerator();
void finishLoadedObjecthkbRadialSelectorGenerator();
void cleanupLoadedObjecthkbRadialSelectorGenerator();

void init_hkbRadialSelectorGeneratorTypeInfo()
{
	void* pResult = getVtablehkbRadialSelectorGenerator();
	hkbRadialSelectorGeneratorTypeInfo = str_hkbRadialSelectorGenerator;
	hkbRadialSelectorGeneratorTypeInfo_m_scopedName = str_hkbRadialSelectorGenerator_2;
	hkbRadialSelectorGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRadialSelectorGenerator;
	hkbRadialSelectorGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRadialSelectorGenerator;
	hkbRadialSelectorGeneratorTypeInfo_m_vtable = pResult;
	hkbRadialSelectorGeneratorTypeInfo_m_size = 0xb8;
}
}   // namespace ns_init_hkbRadialSelectorGeneratorTypeInfo
