// Functions of Havok/cloth/cloth/classes/reflections/hclCapsuleShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0bb30
namespace ns_init_hclCapsuleShapeClass {
extern unsigned char hclCapsuleShape_Members[];
extern unsigned char hclShapeClass[];
extern unsigned char hclCapsuleShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclCapsuleShapeClass()
{
    hkClass_ctor(hclCapsuleShapeClass, "hclCapsuleShape", hclShapeClass, 96, 0, 0, 0, 0, hclCapsuleShape_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hclCapsuleShapeClass

// @f4 0x142b0bba0
namespace ns_init_hclCapsuleShapeTypeInfo {
extern const char* hclCapsuleShapeTypeInfo;
extern const char* hclCapsuleShapeTypeInfo_m_scopedName;
extern void* hclCapsuleShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hclCapsuleShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclCapsuleShapeTypeInfo_m_vtable;
extern unsigned __int64 hclCapsuleShapeTypeInfo_m_size;
void* getVtablehclCapsuleShape();
void finishLoadedObjecthclCapsuleShape(void* apObject);
void cleanupLoadedObjecthclCapsuleShape(void* apObject);

void init_hclCapsuleShapeTypeInfo()
{
	void* pType = getVtablehclCapsuleShape();
	hclCapsuleShapeTypeInfo = "hclCapsuleShape";
	hclCapsuleShapeTypeInfo_m_scopedName = "!hclCapsuleShape";
	hclCapsuleShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCapsuleShape;
	hclCapsuleShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCapsuleShape;
	hclCapsuleShapeTypeInfo_m_vtable = pType;
	hclCapsuleShapeTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hclCapsuleShapeTypeInfo
