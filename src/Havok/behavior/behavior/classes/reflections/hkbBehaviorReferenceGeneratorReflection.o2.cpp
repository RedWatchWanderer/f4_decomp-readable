// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorReferenceGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2a70
namespace ns_init_hkbBehaviorReferenceGeneratorClass {
extern unsigned char hkbBehaviorReferenceGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbBehaviorReferenceGeneratorClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBehaviorReferenceGeneratorClass()
{
    hkClass_ctor(hkbBehaviorReferenceGeneratorClass_2, "hkbBehaviorReferenceGenerator", hkbGeneratorClass, 152, 0, 0, 0, 0, hkbBehaviorReferenceGenerator_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBehaviorReferenceGeneratorClass

// @f4 0x142ae2ae0
namespace ns_init_hkbBehaviorReferenceGeneratorTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbBehaviorReferenceGenerator_hkbBehaviorReferenceGeneratorReflection();
extern unsigned char finishLoadedObjecthkbBehaviorReferenceGenerator[];
extern unsigned char cleanupLoadedObjecthkbBehaviorReferenceGenerator[];
extern const char* hkbBehaviorReferenceGeneratorTypeInfo;
extern const char* hkbBehaviorReferenceGeneratorTypeInfo_m_scopedName;
extern void* hkbBehaviorReferenceGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBehaviorReferenceGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBehaviorReferenceGeneratorTypeInfo_m_vtable;
extern uint64_t hkbBehaviorReferenceGeneratorTypeInfo_m_size;

void init_hkbBehaviorReferenceGeneratorTypeInfo()
{
    void* parent = getVtablehkbBehaviorReferenceGenerator_hkbBehaviorReferenceGeneratorReflection();
    hkbBehaviorReferenceGeneratorTypeInfo_m_size = 0x98;
    hkbBehaviorReferenceGeneratorTypeInfo = "hkbBehaviorReferenceGenerator";
    hkbBehaviorReferenceGeneratorTypeInfo_m_scopedName = "!hkbBehaviorReferenceGenerator";
    hkbBehaviorReferenceGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBehaviorReferenceGenerator;
    hkbBehaviorReferenceGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBehaviorReferenceGenerator;
    hkbBehaviorReferenceGeneratorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbBehaviorReferenceGeneratorTypeInfo
