// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c160
namespace ns_init_hclCompressibleLinkConstraintSetMxBatchClass {
extern unsigned char hclCompressibleLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxBatchClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxBatchClass, "hclCompressibleLinkConstraintSetMxBatch", 0, 320, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_BatchClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxBatchClass

// @f4 0x142b0c1c0
namespace ns_init_hclCompressibleLinkConstraintSetMxClass {
extern unsigned char hclCompressibleLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclCompressibleLinkConstraintSetMxClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxClass, "hclCompressibleLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxClass

// @f4 0x142b0c230
namespace ns_init_hclCompressibleLinkConstraintSetMxSingleClass {
extern unsigned char hclCompressibleLinkConstraintSetMx_SingleClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxSingleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxSingleClass, "hclCompressibleLinkConstraintSetMxSingle", 0, 20, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_SingleClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxSingleClass

// @f4 0x142b0c290
namespace ns_init_hclCompressibleLinkConstraintSetMxTypeInfo {
extern const char* hclCompressibleLinkConstraintSetMxTypeInfo;
extern const char* hclCompressibleLinkConstraintSetMxTypeInfo_m_scopedName;
extern void* hclCompressibleLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetMxTypeInfo_m_vtable;
extern unsigned __int64 hclCompressibleLinkConstraintSetMxTypeInfo_m_size;
void* getVtablehclCompressibleLinkConstraintSetMx();
void finishLoadedObjecthclCompressibleLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx(void* apObject);

void init_hclCompressibleLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSetMx();
	hclCompressibleLinkConstraintSetMxTypeInfo = "hclCompressibleLinkConstraintSetMx";
	hclCompressibleLinkConstraintSetMxTypeInfo_m_scopedName = "!hclCompressibleLinkConstraintSetMx";
	hclCompressibleLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCompressibleLinkConstraintSetMx;
	hclCompressibleLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCompressibleLinkConstraintSetMx;
	hclCompressibleLinkConstraintSetMxTypeInfo_m_vtable = pType;
	hclCompressibleLinkConstraintSetMxTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxTypeInfo
