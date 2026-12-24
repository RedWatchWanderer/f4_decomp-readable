// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df5e80
namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator

// @f4 0x142b0b3e0
namespace ns_init_hclBoneSpaceMeshMeshDeformPNOperatorClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNOperatorClass, "hclBoneSpaceMeshMeshDeformPNOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 0xb8,
                  0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclBoneSpaceMeshMeshDeformPNOperatorClass

// @f4 0x142b0b450
namespace ns_init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo {
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_size;
extern char string_2192[];
extern char string_2193[];
void* getVtablehclBoneSpaceMeshMeshDeformPNOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();

void init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNOperator();
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo = string_2192;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName = string_2193;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_size = 0xb8;
}
}   // namespace ns_init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo
