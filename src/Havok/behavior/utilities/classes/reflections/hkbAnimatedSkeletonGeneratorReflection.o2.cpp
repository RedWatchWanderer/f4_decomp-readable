// Functions of Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03ba0
namespace ns_init_hkbAnimatedSkeletonGeneratorClass {
extern unsigned char hkbAnimatedSkeletonGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbAnimatedSkeletonGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAnimatedSkeletonGeneratorClass()
{
    hkClass_ctor(hkbAnimatedSkeletonGeneratorClass, "hkbAnimatedSkeletonGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbAnimatedSkeletonGenerator_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAnimatedSkeletonGeneratorClass

// @f4 0x142b03c10
namespace ns_init_hkbAnimatedSkeletonGeneratorTypeInfo {
extern const void* hkbAnimatedSkeletonGeneratorTypeInfo;
extern const void* hkbAnimatedSkeletonGeneratorTypeInfo_m_scopedName;
extern void (*hkbAnimatedSkeletonGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbAnimatedSkeletonGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbAnimatedSkeletonGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbAnimatedSkeletonGeneratorTypeInfo_m_size;
extern char string_2079[];
extern char string_2080[];
void* getVtablehkbAnimatedSkeletonGenerator_hkbAnimatedSkeletonGeneratorReflection();
void finishLoadedObjecthkbAnimatedSkeletonGenerator();
void cleanupLoadedObjecthkbAnimatedSkeletonGenerator();

void init_hkbAnimatedSkeletonGeneratorTypeInfo()
{
	void* pResult = getVtablehkbAnimatedSkeletonGenerator_hkbAnimatedSkeletonGeneratorReflection();
	hkbAnimatedSkeletonGeneratorTypeInfo = string_2079;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_scopedName = string_2080;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAnimatedSkeletonGenerator;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAnimatedSkeletonGenerator;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_vtable = pResult;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbAnimatedSkeletonGeneratorTypeInfo
