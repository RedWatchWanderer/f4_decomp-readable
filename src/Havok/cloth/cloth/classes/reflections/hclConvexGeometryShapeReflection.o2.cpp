// Functions of Havok/cloth/cloth/classes/reflections/hclConvexGeometryShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c2f0
namespace ns_init_hclConvexGeometryShapeClass {
extern unsigned char hclConvexGeometryShape_Members[];
extern unsigned char hclShapeClass[];
extern unsigned char hclConvexGeometryShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclConvexGeometryShapeClass()
{
    hkClass_ctor(hclConvexGeometryShapeClass, "hclConvexGeometryShape", hclShapeClass, 288, 0, 0, 0, 0, hclConvexGeometryShape_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hclConvexGeometryShapeClass

// @f4 0x142b0c360
namespace ns_init_hclConvexGeometryShapeTypeInfo {
extern const void* hclConvexGeometryShapeTypeInfo;
extern const void* hclConvexGeometryShapeTypeInfo_m_scopedName;
extern void (*hclConvexGeometryShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclConvexGeometryShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclConvexGeometryShapeTypeInfo_m_vtable;
extern unsigned __int64 hclConvexGeometryShapeTypeInfo_m_size;
extern char string_2210[];
extern char string_2211[];
void* getVtablehclConvexGeometryShape();
void finishLoadedObjecthclConvexGeometryShape();
void cleanupLoadedObjecthclConvexGeometryShape();

void init_hclConvexGeometryShapeTypeInfo()
{
	void* pResult = getVtablehclConvexGeometryShape();
	hclConvexGeometryShapeTypeInfo = string_2210;
	hclConvexGeometryShapeTypeInfo_m_scopedName = string_2211;
	hclConvexGeometryShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclConvexGeometryShape;
	hclConvexGeometryShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclConvexGeometryShape;
	hclConvexGeometryShapeTypeInfo_m_vtable = pResult;
	hclConvexGeometryShapeTypeInfo_m_size = 0x120;
}
}   // namespace ns_init_hclConvexGeometryShapeTypeInfo
