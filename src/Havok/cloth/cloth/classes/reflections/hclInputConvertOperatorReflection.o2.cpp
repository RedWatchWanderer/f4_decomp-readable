// Functions of Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c830
namespace ns_init_hclInputConvertOperatorClass {
extern unsigned char hclInputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclInputConvertOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclInputConvertOperatorClass()
{
    hkClass_ctor(hclInputConvertOperatorClass, "hclInputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclInputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclInputConvertOperatorClass

// @f4 0x142b0c8a0
namespace ns_init_hclInputConvertOperatorTypeInfo {
extern const void* hclInputConvertOperatorTypeInfo;
extern const void* hclInputConvertOperatorTypeInfo_m_scopedName;
extern void (*hclInputConvertOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclInputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclInputConvertOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclInputConvertOperatorTypeInfo_m_size;
extern char string_2215[];
extern char string_2216[];
void* getVtablehclInputConvertOperator();
void finishLoadedObjecthclInputConvertOperator();
void cleanupLoadedObjecthclInputConvertOperator();

void init_hclInputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclInputConvertOperator();
	hclInputConvertOperatorTypeInfo = string_2215;
	hclInputConvertOperatorTypeInfo_m_scopedName = string_2216;
	hclInputConvertOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclInputConvertOperator;
	hclInputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclInputConvertOperator;
	hclInputConvertOperatorTypeInfo_m_vtable = pResult;
	hclInputConvertOperatorTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hclInputConvertOperatorTypeInfo
