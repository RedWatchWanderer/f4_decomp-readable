// Functions of Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c490
namespace ns_init_hclConvexPlanesShapeClass {
extern unsigned char hclConvexPlanesShape_Members[];
extern unsigned char hclShapeClass[];
extern unsigned char hclConvexPlanesShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclConvexPlanesShapeClass()
{
    hkClass_ctor(hclConvexPlanesShapeClass, "hclConvexPlanesShape", hclShapeClass, 224, 0, 0, 0, 0, hclConvexPlanesShape_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclConvexPlanesShapeClass

// @f4 0x142b0c500
namespace ns_init_hclConvexPlanesShapeTypeInfo {
extern const void* hclConvexPlanesShapeTypeInfo;
extern const void* hclConvexPlanesShapeTypeInfo_m_scopedName;
extern void (*hclConvexPlanesShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclConvexPlanesShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclConvexPlanesShapeTypeInfo_m_vtable;
extern unsigned __int64 hclConvexPlanesShapeTypeInfo_m_size;
extern char string_2212[];
extern char string_2213[];
void* getVtablehclConvexPlanesShape();
void finishLoadedObjecthclConvexPlanesShape();
void cleanupLoadedObjecthclConvexPlanesShape();

void init_hclConvexPlanesShapeTypeInfo()
{
	void* pResult = getVtablehclConvexPlanesShape();
	hclConvexPlanesShapeTypeInfo = string_2212;
	hclConvexPlanesShapeTypeInfo_m_scopedName = string_2213;
	hclConvexPlanesShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_vtable = pResult;
	hclConvexPlanesShapeTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hclConvexPlanesShapeTypeInfo
