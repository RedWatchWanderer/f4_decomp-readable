// Functions of Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13d10
namespace ns_init_hkaAnimationPreviewColorContainerClass {
// Havok reflection class object; hkClass_ctor is its constructor (hkClass::hkClass), called here by the
// static initializer of the class object (a defined global cannot be bound by f4check, so it is declared extern).
struct hkClass_142b13d10
{
    void hkClass_ctor(const char* name, const hkClass_142b13d10* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern hkClass_142b13d10 hkaAnimationPreviewColorContainerClass_2;     // hkaAnimationPreviewColorContainerClass
extern hkClass_142b13d10 hkReferencedObjectClass_2;     // hkReferencedObjectClass
extern char hkaAnimationPreviewColorContainerClass_Members;                  // its member table

// Static initializer of hkaAnimationPreviewColorContainerClass.
void init_hkaAnimationPreviewColorContainerClass()
{
    hkaAnimationPreviewColorContainerClass_2.hkClass_ctor("hkaAnimationPreviewColorContainer", &hkReferencedObjectClass_2, 0x20,
                                0, 0, 0, 0, &hkaAnimationPreviewColorContainerClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkaAnimationPreviewColorContainerClass

// @f4 0x142b13d80
namespace ns_init_hkaAnimationPreviewColorContainerTypeInfo {
extern const char* hkaAnimationPreviewColorContainerTypeInfo;
extern const char* hkaAnimationPreviewColorContainerTypeInfo_m_scopedName;
extern void* hkaAnimationPreviewColorContainerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaAnimationPreviewColorContainerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaAnimationPreviewColorContainerTypeInfo_m_vtable;
extern unsigned __int64 hkaAnimationPreviewColorContainerTypeInfo_m_size;
void* getVtablehkaAnimationPreviewColorContainer();
void finishLoadedObjecthkaAnimationPreviewColorContainer(void* apObject);
void cleanupLoadedObjecthkaAnimationPreviewColorContainer(void* apObject);

void init_hkaAnimationPreviewColorContainerTypeInfo()
{
	void* pType = getVtablehkaAnimationPreviewColorContainer();
	hkaAnimationPreviewColorContainerTypeInfo = "hkaAnimationPreviewColorContainer";
	hkaAnimationPreviewColorContainerTypeInfo_m_scopedName = "!hkaAnimationPreviewColorContainer";
	hkaAnimationPreviewColorContainerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaAnimationPreviewColorContainer;
	hkaAnimationPreviewColorContainerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaAnimationPreviewColorContainer;
	hkaAnimationPreviewColorContainerTypeInfo_m_vtable = pType;
	hkaAnimationPreviewColorContainerTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkaAnimationPreviewColorContainerTypeInfo
