// Functions of Havok/physics/internal/classes/reflections/InternalhknpExternMeshShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b136b0
namespace ns_init_hknpExternMeshShapeDataClass {
extern unsigned char hknpExternMeshShapeDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpExternMeshShapeDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpExternMeshShapeDataClass()
{
    hkClass_ctor(hknpExternMeshShapeDataClass, "hknpExternMeshShapeData", hkReferencedObjectClass_2, 96, 0, 0, 0, 0, hknpExternMeshShapeDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpExternMeshShapeDataClass

// @f4 0x142b13720
namespace ns_init_hknpExternMeshShapeDataTypeInfo {
extern const char* hknpExternMeshShapeDataTypeInfo;
extern const char* hknpExternMeshShapeDataTypeInfo_m_scopedName;
extern void* hknpExternMeshShapeDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpExternMeshShapeDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpExternMeshShapeDataTypeInfo_m_vtable;
extern unsigned __int64 hknpExternMeshShapeDataTypeInfo_m_size;
void* getVtablehknpExternMeshShapeData_InternalhknpExternMeshShapeInternalsRefl();
void finishLoadedObjecthknpExternMeshShapeData(void* apObject);
void cleanupLoadedObjecthknpExternMeshShapeData(void* apObject);

void init_hknpExternMeshShapeDataTypeInfo()
{
	void* pType = getVtablehknpExternMeshShapeData_InternalhknpExternMeshShapeInternalsRefl();
	hknpExternMeshShapeDataTypeInfo = "hknpExternMeshShapeData";
	hknpExternMeshShapeDataTypeInfo_m_scopedName = "!hknpExternMeshShapeData";
	hknpExternMeshShapeDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpExternMeshShapeData;
	hknpExternMeshShapeDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpExternMeshShapeData;
	hknpExternMeshShapeDataTypeInfo_m_vtable = pType;
	hknpExternMeshShapeDataTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hknpExternMeshShapeDataTypeInfo
