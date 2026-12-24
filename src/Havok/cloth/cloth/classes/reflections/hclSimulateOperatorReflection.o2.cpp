// Functions of Havok/cloth/cloth/classes/reflections/hclSimulateOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e620
namespace ns_init_hclSimulateOperatorClass {
extern unsigned char hclSimulateOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSimulateOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimulateOperatorClass()
{
    hkClass_ctor(hclSimulateOperatorClass, "hclSimulateOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclSimulateOperatorClass_Members, 5, 0, 0, 0, 3);
}
}   // namespace ns_init_hclSimulateOperatorClass

// @f4 0x142b0e690
namespace ns_init_hclSimulateOperatorTypeInfo {
extern const void* hclSimulateOperatorTypeInfo;
extern const void* hclSimulateOperatorTypeInfo_m_scopedName;
extern void (*hclSimulateOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSimulateOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSimulateOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclSimulateOperatorTypeInfo_m_size;
extern char string_1606[];
extern char string_2241[];
void* getVtablehclSimulateOperator();
void finishLoadedObjecthclSimulateOperator();
void cleanupLoadedObjecthclSimulateOperator();

void init_hclSimulateOperatorTypeInfo()
{
	void* pResult = getVtablehclSimulateOperator();
	hclSimulateOperatorTypeInfo = string_1606;
	hclSimulateOperatorTypeInfo_m_scopedName = string_2241;
	hclSimulateOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSimulateOperator;
	hclSimulateOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSimulateOperator;
	hclSimulateOperatorTypeInfo_m_vtable = pResult;
	hclSimulateOperatorTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hclSimulateOperatorTypeInfo
