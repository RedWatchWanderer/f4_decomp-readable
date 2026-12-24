// Functions of Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e810
namespace ns_init_hclSkinOperatorBoneInfluenceClass {
extern unsigned char hclSkinOperator_BoneInfluenceClass_Members[];
extern unsigned char hclSkinOperatorBoneInfluenceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSkinOperatorBoneInfluenceClass()
{
    hkClass_ctor(hclSkinOperatorBoneInfluenceClass, "hclSkinOperatorBoneInfluence", 0, 2, 0, 0, 0, 0, hclSkinOperator_BoneInfluenceClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hclSkinOperatorBoneInfluenceClass

// @f4 0x142b0e880
namespace ns_init_hclSkinOperatorClass {
extern unsigned char hclSkinOperatorEnums[];
extern unsigned char hclSkinOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSkinOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSkinOperatorClass()
{
    hkClass_ctor(hclSkinOperatorClass, "hclSkinOperator", hclOperatorClass, 120, 0, 0, hclSkinOperatorEnums, 1, hclSkinOperatorClass_Members, 16, 0, 0, 0, 4);
}
}   // namespace ns_init_hclSkinOperatorClass

// @f4 0x142b0e8f0
namespace ns_init_hclSkinOperatorTypeInfo {
extern const void* hclSkinOperatorTypeInfo;
extern const void* hclSkinOperatorTypeInfo_m_scopedName;
extern void (*hclSkinOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSkinOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSkinOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclSkinOperatorTypeInfo_m_size;
extern char string_1607[];
extern char string_2242[];
void* getVtablehclSkinOperator();
void finishLoadedObjecthclSkinOperator();
void cleanupLoadedObjecthclSkinOperator();

void init_hclSkinOperatorTypeInfo()
{
	void* pResult = getVtablehclSkinOperator();
	hclSkinOperatorTypeInfo = string_1607;
	hclSkinOperatorTypeInfo_m_scopedName = string_2242;
	hclSkinOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSkinOperator;
	hclSkinOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSkinOperator;
	hclSkinOperatorTypeInfo_m_vtable = pResult;
	hclSkinOperatorTypeInfo_m_size = 0x78;
}
}   // namespace ns_init_hclSkinOperatorTypeInfo
