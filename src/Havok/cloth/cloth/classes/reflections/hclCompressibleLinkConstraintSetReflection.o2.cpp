// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c030
namespace ns_init_hclCompressibleLinkConstraintSetClass {
extern unsigned char hclCompressibleLinkConstraintSetClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetClass, "hclCompressibleLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclCompressibleLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetClass

// @f4 0x142b0c0a0
namespace ns_init_hclCompressibleLinkConstraintSetLinkClass {
extern unsigned char hclCompressibleLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetLinkClass, "hclCompressibleLinkConstraintSetLink", 0, 16, 0, 0, 0, 0, hclCompressibleLinkConstraintSet_LinkClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetLinkClass

// @f4 0x142b0c100
namespace ns_init_hclCompressibleLinkConstraintSetTypeInfo {
extern const char* hclCompressibleLinkConstraintSetTypeInfo;
extern const char* hclCompressibleLinkConstraintSetTypeInfo_m_scopedName;
extern void* hclCompressibleLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclCompressibleLinkConstraintSetTypeInfo_m_size;
void* getVtablehclCompressibleLinkConstraintSet();
void finishLoadedObjecthclCompressibleLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSet(void* apObject);

void init_hclCompressibleLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSet();
	hclCompressibleLinkConstraintSetTypeInfo = "hclCompressibleLinkConstraintSet";
	hclCompressibleLinkConstraintSetTypeInfo_m_scopedName = "!hclCompressibleLinkConstraintSet";
	hclCompressibleLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCompressibleLinkConstraintSet;
	hclCompressibleLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCompressibleLinkConstraintSet;
	hclCompressibleLinkConstraintSetTypeInfo_m_vtable = pType;
	hclCompressibleLinkConstraintSetTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetTypeInfo
