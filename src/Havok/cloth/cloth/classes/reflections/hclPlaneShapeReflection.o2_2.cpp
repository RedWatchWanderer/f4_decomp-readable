// Functions of Havok/cloth/cloth/classes/reflections/hclPlaneShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0d740
namespace ns_init_hclPlaneShapeClass {
extern unsigned char hclPlaneShape_Members[];
extern unsigned char hclPlaneShapeClass[];
extern unsigned char hclShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclPlaneShapeClass()
{
    hkClass_ctor(hclPlaneShapeClass, "hclPlaneShape", hclShapeClass, 48, 0, 0, 0, 0, hclPlaneShape_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclPlaneShapeClass

// @f4 0x142b0d7b0
namespace ns_init_hclPlaneShapeTypeInfo {
extern const char* hclPlaneShapeTypeInfo;
extern const char* hclPlaneShapeTypeInfo_m_scopedName;
extern void* hclPlaneShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hclPlaneShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclPlaneShapeTypeInfo_m_vtable;
extern unsigned __int64 hclPlaneShapeTypeInfo_m_size;
void* getVtablehclPlaneShape();
void finishLoadedObjecthclPlaneShape(void* apObject);
void cleanupLoadedObjecthclPlaneShape(void* apObject);

void init_hclPlaneShapeTypeInfo()
{
	void* pType = getVtablehclPlaneShape();
	hclPlaneShapeTypeInfo = "hclPlaneShape";
	hclPlaneShapeTypeInfo_m_scopedName = "!hclPlaneShape";
	hclPlaneShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclPlaneShape;
	hclPlaneShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclPlaneShape;
	hclPlaneShapeTypeInfo_m_vtable = pType;
	hclPlaneShapeTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hclPlaneShapeTypeInfo
