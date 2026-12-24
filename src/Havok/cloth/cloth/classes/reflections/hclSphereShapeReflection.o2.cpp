// Functions of Havok/cloth/cloth/classes/reflections/hclSphereShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e9b0
namespace ns_init_hclSphereShapeClass {
extern unsigned char hclSphereShape_Members[];
extern unsigned char hclSphereShapeClass[];
extern unsigned char hclShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSphereShapeClass()
{
    hkClass_ctor(hclSphereShapeClass, "hclSphereShape", hclShapeClass, 48, 0, 0, 0, 0, hclSphereShape_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclSphereShapeClass

// @f4 0x142b0ea20
namespace ns_init_hclSphereShapeTypeInfo {
extern const char* hclSphereShapeTypeInfo;
extern const char* hclSphereShapeTypeInfo_m_scopedName;
extern void* hclSphereShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hclSphereShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclSphereShapeTypeInfo_m_vtable;
extern unsigned __int64 hclSphereShapeTypeInfo_m_size;
void* getVtablehclSphereShape();
void finishLoadedObjecthclSphereShape(void* apObject);
void cleanupLoadedObjecthclSphereShape(void* apObject);

void init_hclSphereShapeTypeInfo()
{
	void* pType = getVtablehclSphereShape();
	hclSphereShapeTypeInfo = "hclSphereShape";
	hclSphereShapeTypeInfo_m_scopedName = "!hclSphereShape";
	hclSphereShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSphereShape;
	hclSphereShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSphereShape;
	hclSphereShapeTypeInfo_m_vtable = pType;
	hclSphereShapeTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hclSphereShapeTypeInfo
