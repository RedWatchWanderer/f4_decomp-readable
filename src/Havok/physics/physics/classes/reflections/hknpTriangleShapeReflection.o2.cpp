// Functions of Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04620
namespace ns_init_hknpTriangleShapeClass {
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpTriangleShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpTriangleShapeClass()
{
    hkClass_ctor(hknpTriangleShapeClass, "hknpTriangleShape", hknpConvexPolytopeShapeClass, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpTriangleShapeClass

// @f4 0x142b04680
namespace ns_init_hknpTriangleShapeTypeInfo {
extern const void* hknpTriangleShapeTypeInfo;
extern const void* hknpTriangleShapeTypeInfo_m_scopedName;
extern void (*hknpTriangleShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpTriangleShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpTriangleShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpTriangleShapeTypeInfo_m_size;
extern char string_2087[];
extern char string_2088[];
void* getVtablehknpTriangleShape_hknpTriangleShapeReflection();
void finishLoadedObjecthknpTriangleShape();
void cleanupLoadedObjecthknpTriangleShape();

void init_hknpTriangleShapeTypeInfo()
{
	void* pResult = getVtablehknpTriangleShape_hknpTriangleShapeReflection();
	hknpTriangleShapeTypeInfo = string_2087;
	hknpTriangleShapeTypeInfo_m_scopedName = string_2088;
	hknpTriangleShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpTriangleShape;
	hknpTriangleShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpTriangleShape;
	hknpTriangleShapeTypeInfo_m_vtable = pResult;
	hknpTriangleShapeTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hknpTriangleShapeTypeInfo
