// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2410
namespace ns_init_hkaSkeletonMapperClass {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hkaSkeletonMapperClass_2;
extern const HkClass hkReferencedObjectClass_2;
extern const HkClassEnum hkaSkeletonMapperEnums;
extern const HkClassMember hkaSkeletonMapperClass_Members;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkaSkeletonMapperClass()
{
    hkClass_ctor(&hkaSkeletonMapperClass_2, "hkaSkeletonMapper", &hkReferencedObjectClass_2, 0xc0,
                  0, 0, &hkaSkeletonMapperEnums, 1, &hkaSkeletonMapperClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaSkeletonMapperClass

// @f4 0x142ae2480
namespace ns_init_hkaSkeletonMapperTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaSkeletonMapper_hkaSkeletonMapperReflection();

extern unsigned char finishLoadedObjecthkaSkeletonMapper[];
extern unsigned char cleanupLoadedObjecthkaSkeletonMapper[];
extern const char* hkaSkeletonMapperTypeInfo;
extern const char* hkaSkeletonMapperTypeInfo_m_scopedName;
extern void* hkaSkeletonMapperTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaSkeletonMapperTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaSkeletonMapperTypeInfo_m_vtable;
extern uint64_t hkaSkeletonMapperTypeInfo_m_size;

void init_hkaSkeletonMapperTypeInfo()
{
    void* parent = getVtablehkaSkeletonMapper_hkaSkeletonMapperReflection();
    hkaSkeletonMapperTypeInfo_m_size = 0xc0;
    hkaSkeletonMapperTypeInfo = "hkaSkeletonMapper";
    hkaSkeletonMapperTypeInfo_m_scopedName = "!hkaSkeletonMapper";
    hkaSkeletonMapperTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaSkeletonMapper;
    hkaSkeletonMapperTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaSkeletonMapper;
    hkaSkeletonMapperTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkaSkeletonMapperTypeInfo
