// Functions of Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e4f0
namespace ns_init_hclSimpleWindActionClass {
extern unsigned char hclSimpleWindAction_Members[];
extern unsigned char hclActionClass[];
extern unsigned char hclSimpleWindActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleWindActionClass()
{
    hkClass_ctor(hclSimpleWindActionClass, "hclSimpleWindAction", hclActionClass, 80, 0, 0, 0, 0, hclSimpleWindAction_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hclSimpleWindActionClass

// @f4 0x142b0e560
namespace ns_init_hclSimpleWindActionTypeInfo {
extern const void* hclSimpleWindActionTypeInfo;
extern const void* hclSimpleWindActionTypeInfo_m_scopedName;
extern void (*hclSimpleWindActionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSimpleWindActionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSimpleWindActionTypeInfo_m_vtable;
extern unsigned __int64 hclSimpleWindActionTypeInfo_m_size;
extern char string_2239[];
extern char string_2240[];
void* getVtablehclSimpleWindAction();
void finishLoadedObjecthclSimpleWindAction();
void cleanupLoadedObjecthclSimpleWindAction();

void init_hclSimpleWindActionTypeInfo()
{
	void* pResult = getVtablehclSimpleWindAction();
	hclSimpleWindActionTypeInfo = string_2239;
	hclSimpleWindActionTypeInfo_m_scopedName = string_2240;
	hclSimpleWindActionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_vtable = pResult;
	hclSimpleWindActionTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hclSimpleWindActionTypeInfo
