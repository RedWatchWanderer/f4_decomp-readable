// Functions of Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0d670
namespace ns_init_hclOutputConvertOperatorClass {
extern unsigned char hclOutputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclOutputConvertOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclOutputConvertOperatorClass()
{
    hkClass_ctor(hclOutputConvertOperatorClass, "hclOutputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclOutputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclOutputConvertOperatorClass

// @f4 0x142b0d6e0
namespace ns_init_hclOutputConvertOperatorTypeInfo {
extern const void* hclOutputConvertOperatorTypeInfo;
extern const void* hclOutputConvertOperatorTypeInfo_m_scopedName;
extern void (*hclOutputConvertOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclOutputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclOutputConvertOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclOutputConvertOperatorTypeInfo_m_size;
extern char string_2235[];
extern char string_2236[];
void* getVtablehclOutputConvertOperator();
void finishLoadedObjecthclOutputConvertOperator();
void cleanupLoadedObjecthclOutputConvertOperator();

void init_hclOutputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclOutputConvertOperator();
	hclOutputConvertOperatorTypeInfo = string_2235;
	hclOutputConvertOperatorTypeInfo_m_scopedName = string_2236;
	hclOutputConvertOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_vtable = pResult;
	hclOutputConvertOperatorTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hclOutputConvertOperatorTypeInfo
