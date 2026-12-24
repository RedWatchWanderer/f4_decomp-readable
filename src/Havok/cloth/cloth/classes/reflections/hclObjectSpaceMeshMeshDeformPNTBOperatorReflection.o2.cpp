// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0ced0
namespace ns_init_hclObjectSpaceMeshMeshDeformPNTBOperatorClass {
extern const char hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTBOperatorClass, "hclObjectSpaceMeshMeshDeformPNTBOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceMeshMeshDeformPNTBOperatorClass

// @f4 0x142b0cf40
namespace ns_init_hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo {
extern const char* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo;
extern const char* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName;
extern void* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size;
void* getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* apObject);
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* apObject);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pType = getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo = "hclObjectSpaceMeshMeshDeformPNTBOperator";
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName = "!hclObjectSpaceMeshMeshDeformPNTBOperator";
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator;
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator;
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable = pType;
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size = 0xc8;
}
}   // namespace ns_init_hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo
