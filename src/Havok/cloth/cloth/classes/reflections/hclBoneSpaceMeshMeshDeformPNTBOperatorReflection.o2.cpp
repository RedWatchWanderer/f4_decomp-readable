// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0b4b0
namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass {
extern const char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTBOperatorClass, "hclBoneSpaceMeshMeshDeformPNTBOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass

// @f4 0x142b0b520
namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo {
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size;
extern char string_2194[];
extern char string_2195[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator();

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo = string_2194;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName = string_2195;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size = 0xb8;
}
}   // namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo
