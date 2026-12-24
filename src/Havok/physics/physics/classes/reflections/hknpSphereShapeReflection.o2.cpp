// Functions of Havok/physics/physics/classes/reflections/hknpSphereShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b012f0
namespace ns_init_hknpSphereShapeClass {
extern unsigned char hknpSphereShapeClass[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpSphereShapeClass()
{
    hkClass_ctor(hknpSphereShapeClass, "hknpSphereShape", hknpConvexShapeClass, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpSphereShapeClass

// @f4 0x142b01350
namespace ns_init_hknpSphereShapeTypeInfo {
extern const char* hknpSphereShapeTypeInfo;
extern const char* hknpSphereShapeTypeInfo_m_scopedName;
extern void* hknpSphereShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpSphereShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpSphereShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpSphereShapeTypeInfo_m_size;
void* getVtablehknpSphereShape();
void finishLoadedObjecthknpSphereShape(void* apObject);
void cleanupLoadedObjecthknpSphereShape(void* apObject);

void init_hknpSphereShapeTypeInfo()
{
	void* pType = getVtablehknpSphereShape();
	hknpSphereShapeTypeInfo = "hknpSphereShape";
	hknpSphereShapeTypeInfo_m_scopedName = "!hknpSphereShape";
	hknpSphereShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpSphereShape;
	hknpSphereShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpSphereShape;
	hknpSphereShapeTypeInfo_m_vtable = pType;
	hknpSphereShapeTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpSphereShapeTypeInfo
