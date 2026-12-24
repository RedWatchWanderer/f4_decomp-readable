// Functions of Havok/cloth/cloth/classes/reflections/hclCopyVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c560
namespace ns_init_hclCopyVerticesOperatorClass {
extern unsigned char hclCopyVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclCopyVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCopyVerticesOperatorClass()
{
    hkClass_ctor(hclCopyVerticesOperatorClass, "hclCopyVerticesOperator", hclOperatorClass, 56, 0, 0, 0, 0, hclCopyVerticesOperatorClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCopyVerticesOperatorClass

// @f4 0x142b0c5d0
namespace ns_init_hclCopyVerticesOperatorTypeInfo {
extern const void* hclCopyVerticesOperatorTypeInfo;
extern const void* hclCopyVerticesOperatorTypeInfo_m_scopedName;
extern void (*hclCopyVerticesOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclCopyVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclCopyVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclCopyVerticesOperatorTypeInfo_m_size;
extern char string_1599[];
extern char string_2214[];
void* getVtablehclCopyVerticesOperator();
void finishLoadedObjecthclCopyVerticesOperator();
void cleanupLoadedObjecthclCopyVerticesOperator();

void init_hclCopyVerticesOperatorTypeInfo()
{
	void* pResult = getVtablehclCopyVerticesOperator();
	hclCopyVerticesOperatorTypeInfo = string_1599;
	hclCopyVerticesOperatorTypeInfo_m_scopedName = string_2214;
	hclCopyVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCopyVerticesOperator;
	hclCopyVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCopyVerticesOperator;
	hclCopyVerticesOperatorTypeInfo_m_vtable = pResult;
	hclCopyVerticesOperatorTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hclCopyVerticesOperatorTypeInfo
