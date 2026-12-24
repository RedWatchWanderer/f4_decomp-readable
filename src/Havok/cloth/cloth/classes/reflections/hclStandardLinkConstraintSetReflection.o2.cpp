// Functions of Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0ebb0
namespace ns_init_hclStandardLinkConstraintSetClass {
extern unsigned char hclStandardLinkConstraintSetClass_Members[];
extern unsigned char hclStandardLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetClass, "hclStandardLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclStandardLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetClass

// @f4 0x142b0ec20
namespace ns_init_hclStandardLinkConstraintSetLinkClass {
extern unsigned char hclStandardLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclStandardLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetLinkClass, "hclStandardLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, hclStandardLinkConstraintSet_LinkClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetLinkClass

// @f4 0x142b0ec80
namespace ns_init_hclStandardLinkConstraintSetTypeInfo {
extern const char* hclStandardLinkConstraintSetTypeInfo;
extern const char* hclStandardLinkConstraintSetTypeInfo_m_scopedName;
extern void* hclStandardLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclStandardLinkConstraintSetTypeInfo_m_size;
void* getVtablehclStandardLinkConstraintSet();
void finishLoadedObjecthclStandardLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclStandardLinkConstraintSet(void* apObject);

void init_hclStandardLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclStandardLinkConstraintSet();
	hclStandardLinkConstraintSetTypeInfo = "hclStandardLinkConstraintSet";
	hclStandardLinkConstraintSetTypeInfo_m_scopedName = "!hclStandardLinkConstraintSet";
	hclStandardLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStandardLinkConstraintSet;
	hclStandardLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStandardLinkConstraintSet;
	hclStandardLinkConstraintSetTypeInfo_m_vtable = pType;
	hclStandardLinkConstraintSetTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hclStandardLinkConstraintSetTypeInfo
