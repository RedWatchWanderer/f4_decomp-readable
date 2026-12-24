// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0d5a0
namespace ns_init_hclObjectSpaceSkinPOperatorClass {
extern unsigned char hclObjectSpaceSkinPOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPOperatorClass, "hclObjectSpaceSkinPOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceSkinPOperatorClass

// @f4 0x142b0d610
namespace ns_init_hclObjectSpaceSkinPOperatorTypeInfo {
extern const void* hclObjectSpaceSkinPOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPOperatorTypeInfo_m_size;
extern char string_2233[];
extern char string_2234[];
void* getVtablehclObjectSpaceSkinPOperator();
void finishLoadedObjecthclObjectSpaceSkinPOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPOperator();

void init_hclObjectSpaceSkinPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPOperator();
	hclObjectSpaceSkinPOperatorTypeInfo = string_2233;
	hclObjectSpaceSkinPOperatorTypeInfo_m_scopedName = string_2234;
	hclObjectSpaceSkinPOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPOperatorTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hclObjectSpaceSkinPOperatorTypeInfo
