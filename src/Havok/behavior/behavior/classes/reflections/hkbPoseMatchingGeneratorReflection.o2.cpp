// Functions of Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2910
namespace ns_init_hkbPoseMatchingGenerator_Members {
extern uint64_t hkbPoseMatchingGeneratorModeEnum;
extern uint64_t hkbPoseMatchingGenerator_Members_11_m_enum;

void init_hkbPoseMatchingGenerator_Members()
{
    hkbPoseMatchingGenerator_Members_11_m_enum = hkbPoseMatchingGeneratorModeEnum;
}
}   // namespace ns_init_hkbPoseMatchingGenerator_Members

// @f4 0x142ae2920
namespace ns_init_hkbPoseMatchingGeneratorClass {
extern unsigned char hkbPoseMatchingGeneratorEnums[];
extern const char hkbPoseMatchingGenerator_Default[];
extern unsigned char hkbPoseMatchingGenerator_Members[];
extern unsigned char hkbPoseMatchingGeneratorClass[];
extern unsigned char hkbBlenderGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbPoseMatchingGeneratorClass()
{
    hkClass_ctor(hkbPoseMatchingGeneratorClass, "hkbPoseMatchingGenerator", hkbBlenderGeneratorClass, 304, 0, 0, hkbPoseMatchingGeneratorEnums, 1, hkbPoseMatchingGenerator_Members, 18, hkbPoseMatchingGenerator_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbPoseMatchingGeneratorClass

// @f4 0x142ae29a0
namespace ns_init_hkbPoseMatchingGeneratorTypeInfo {
void* getVtablehkbPoseMatchingGenerator();
void finishLoadedObjecthkbPoseMatchingGenerator();
void cleanupLoadedObjecthkbPoseMatchingGenerator();

extern const char* hkbPoseMatchingGeneratorTypeInfo;
extern const char* hkbPoseMatchingGeneratorTypeInfo_m_scopedName;
extern void (*hkbPoseMatchingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoseMatchingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoseMatchingGeneratorTypeInfo_m_vtable;
extern uint64_t hkbPoseMatchingGeneratorTypeInfo_m_size;

// Static initializer: fills the class description record for hkbPoseMatchingGenerator.
void init_hkbPoseMatchingGeneratorTypeInfo()
{
    void* parent = getVtablehkbPoseMatchingGenerator();
    hkbPoseMatchingGeneratorTypeInfo_m_size = 0x130;
    hkbPoseMatchingGeneratorTypeInfo = "hkbPoseMatchingGenerator";
    hkbPoseMatchingGeneratorTypeInfo_m_scopedName = "!hkbPoseMatchingGenerator";
    hkbPoseMatchingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoseMatchingGenerator;
    hkbPoseMatchingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoseMatchingGenerator;
    hkbPoseMatchingGeneratorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbPoseMatchingGeneratorTypeInfo
