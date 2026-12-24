// Functions of Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b05890
namespace ns_init_hkSkinnedMeshShapeBoneSectionClass {
extern unsigned char hkSkinnedMeshShape_BoneSectionClass_Members[];
extern unsigned char hkSkinnedMeshShapeBoneSectionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSkinnedMeshShapeBoneSectionClass()
{
    hkClass_ctor(hkSkinnedMeshShapeBoneSectionClass, "hkSkinnedMeshShapeBoneSection", 0, 16, 0, 0, 0, 0, hkSkinnedMeshShape_BoneSectionClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkSkinnedMeshShapeBoneSectionClass

// @f4 0x142b05900
namespace ns_init_hkSkinnedMeshShapeBoneSetClass {
extern unsigned char hkSkinnedMeshShape_BoneSetClass_Members[];
extern unsigned char hkSkinnedMeshShapeBoneSetClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSkinnedMeshShapeBoneSetClass()
{
    hkClass_ctor(hkSkinnedMeshShapeBoneSetClass, "hkSkinnedMeshShapeBoneSet", 0, 4, 0, 0, 0, 0, hkSkinnedMeshShape_BoneSetClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSkinnedMeshShapeBoneSetClass

// @f4 0x142b05960
namespace ns_init_hkSkinnedMeshShapeClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkSkinnedMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSkinnedMeshShapeClass()
{
    hkClass_ctor(hkSkinnedMeshShapeClass, "hkSkinnedMeshShape", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSkinnedMeshShapeClass

// @f4 0x142b059c0
namespace ns_init_hkSkinnedMeshShapePartClass {
extern unsigned char hkSkinnedMeshShape_PartClass_Members[];
extern unsigned char hkSkinnedMeshShapePartClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSkinnedMeshShapePartClass()
{
    hkClass_ctor(hkSkinnedMeshShapePartClass, "hkSkinnedMeshShapePart", 0, 48, 0, 0, 0, 0, hkSkinnedMeshShape_PartClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hkSkinnedMeshShapePartClass

// @f4 0x142b05a30
namespace ns_init_hkStorageSkinnedMeshShapeClass {
extern unsigned char hkStorageSkinnedMeshShape_Members[];
extern unsigned char hkSkinnedMeshShapeClass[];
extern unsigned char hkStorageSkinnedMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkStorageSkinnedMeshShapeClass()
{
    hkClass_ctor(hkStorageSkinnedMeshShapeClass, "hkStorageSkinnedMeshShape", hkSkinnedMeshShapeClass, 88, 0, 0, 0, 0, hkStorageSkinnedMeshShape_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkStorageSkinnedMeshShapeClass

// @f4 0x142b05aa0
namespace ns_init_hkStorageSkinnedMeshShapeTypeInfo {
extern const void* hkStorageSkinnedMeshShapeTypeInfo;
extern const void* hkStorageSkinnedMeshShapeTypeInfo_m_scopedName;
extern void (*hkStorageSkinnedMeshShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkStorageSkinnedMeshShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkStorageSkinnedMeshShapeTypeInfo_m_vtable;
extern unsigned __int64 hkStorageSkinnedMeshShapeTypeInfo_m_size;
extern char string_2102[];
extern char string_2103[];
void* getVtablehkStorageSkinnedMeshShape_hkSkinnedMeshShapeReflection();
void finishLoadedObjecthkStorageSkinnedMeshShape();
void cleanupLoadedObjecthkStorageSkinnedMeshShape();

void init_hkStorageSkinnedMeshShapeTypeInfo()
{
	void* pResult = getVtablehkStorageSkinnedMeshShape_hkSkinnedMeshShapeReflection();
	hkStorageSkinnedMeshShapeTypeInfo = string_2102;
	hkStorageSkinnedMeshShapeTypeInfo_m_scopedName = string_2103;
	hkStorageSkinnedMeshShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkStorageSkinnedMeshShape;
	hkStorageSkinnedMeshShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkStorageSkinnedMeshShape;
	hkStorageSkinnedMeshShapeTypeInfo_m_vtable = pResult;
	hkStorageSkinnedMeshShapeTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkStorageSkinnedMeshShapeTypeInfo
