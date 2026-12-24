// Functions of Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc520
namespace ns_init_hknpConvexPolytopeShapeClass {
extern unsigned char hknpConvexPolytopeShape_Members[];
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpConvexPolytopeShapeClass()
{
    hkClass_ctor(hknpConvexPolytopeShapeClass, "hknpConvexPolytopeShape", hknpConvexShapeClass, 80, 0, 0, 0, 0, hknpConvexPolytopeShape_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpConvexPolytopeShapeClass

// @f4 0x142afc590
namespace ns_init_hknpConvexPolytopeShapeFaceClass {
extern unsigned char hknpConvexPolytopeShape_FaceClass_Members[];
extern unsigned char hknpConvexPolytopeShapeFaceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConvexPolytopeShapeFaceClass()
{
    hkClass_ctor(hknpConvexPolytopeShapeFaceClass, "hknpConvexPolytopeShapeFace", 0, 4, 0, 0, 0, 0, hknpConvexPolytopeShape_FaceClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpConvexPolytopeShapeFaceClass

// @f4 0x142afc5f0
namespace ns_init_hknpConvexPolytopeShapeTypeInfo {
extern const void* hknpConvexPolytopeShapeTypeInfo;
extern const void* hknpConvexPolytopeShapeTypeInfo_m_scopedName;
extern void (*hknpConvexPolytopeShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpConvexPolytopeShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpConvexPolytopeShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpConvexPolytopeShapeTypeInfo_m_size;
extern char string_2028[];
extern char string_2029[];
void* getVtablehknpConvexPolytopeShape_hknpConvexPolytopeShapeReflection();
void finishLoadedObjecthknpConvexPolytopeShape();
void cleanupLoadedObjecthknpConvexPolytopeShape();

void init_hknpConvexPolytopeShapeTypeInfo()
{
	void* pResult = getVtablehknpConvexPolytopeShape_hknpConvexPolytopeShapeReflection();
	hknpConvexPolytopeShapeTypeInfo = string_2028;
	hknpConvexPolytopeShapeTypeInfo_m_scopedName = string_2029;
	hknpConvexPolytopeShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpConvexPolytopeShape;
	hknpConvexPolytopeShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpConvexPolytopeShape;
	hknpConvexPolytopeShapeTypeInfo_m_vtable = pResult;
	hknpConvexPolytopeShapeTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hknpConvexPolytopeShapeTypeInfo
