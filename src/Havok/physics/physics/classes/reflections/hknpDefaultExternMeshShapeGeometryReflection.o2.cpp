// Functions of Havok/physics/physics/classes/reflections/hknpDefaultExternMeshShapeGeometryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b10500
namespace ns_init_hknpDefaultExternMeshShapeGeometryClass {
extern unsigned char hknpDefaultExternMeshShapeGeometryClass_Members[];
extern unsigned char hknpExternMeshShapeGeometryClass[];
extern unsigned char hknpDefaultExternMeshShapeGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDefaultExternMeshShapeGeometryClass()
{
    hkClass_ctor(hknpDefaultExternMeshShapeGeometryClass, "hknpDefaultExternMeshShapeGeometry", hknpExternMeshShapeGeometryClass, 32, 0, 0, 0, 0, hknpDefaultExternMeshShapeGeometryClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDefaultExternMeshShapeGeometryClass

// @f4 0x142b10570
namespace ns_init_hknpDefaultExternMeshShapeGeometryTypeInfo {
extern const char* hknpDefaultExternMeshShapeGeometryTypeInfo;
extern const char* hknpDefaultExternMeshShapeGeometryTypeInfo_m_scopedName;
extern void* hknpDefaultExternMeshShapeGeometryTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDefaultExternMeshShapeGeometryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDefaultExternMeshShapeGeometryTypeInfo_m_vtable;
extern unsigned __int64 hknpDefaultExternMeshShapeGeometryTypeInfo_m_size;
void* getVtablehknpDefaultExternMeshShapeGeometry();
void finishLoadedObjecthknpDefaultExternMeshShapeGeometry(void* apObject);
void cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry(void* apObject);

void init_hknpDefaultExternMeshShapeGeometryTypeInfo()
{
	void* pType = getVtablehknpDefaultExternMeshShapeGeometry();
	hknpDefaultExternMeshShapeGeometryTypeInfo = "hknpDefaultExternMeshShapeGeometry";
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_scopedName = "!hknpDefaultExternMeshShapeGeometry";
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDefaultExternMeshShapeGeometry;
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry;
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_vtable = pType;
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpDefaultExternMeshShapeGeometryTypeInfo
