// Functions of Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0eda0
namespace ns_init_hclStandardLinkConstraintSetMxBatchClass {
extern unsigned char hclStandardLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclStandardLinkConstraintSetMxBatchClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetMxBatchClass, "hclStandardLinkConstraintSetMxBatch", 0, 256, 0, 0, 0, 0, hclStandardLinkConstraintSetMx_BatchClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetMxBatchClass

// @f4 0x142b0ee00
namespace ns_init_hclStandardLinkConstraintSetMxClass {
extern unsigned char hclStandardLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclStandardLinkConstraintSetMxClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetMxClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetMxClass, "hclStandardLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclStandardLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetMxClass

// @f4 0x142b0ee70
namespace ns_init_hclStandardLinkConstraintSetMxSingleClass {
extern "C" {
    extern char hclStandardLinkConstraintSetMxSingleClass;
    extern char hclStandardLinkConstraintSetMx_SingleClass_Members;
    void hkClass_ctor(void* dst, const char* name, void* p, int a,
                       unsigned long long a5, unsigned int a6,
                       unsigned long long a7, unsigned int a8,
                       void* a9, unsigned int a10,
                       unsigned long long a11, unsigned long long a12,
                       unsigned int a13, unsigned int a14);
}

void init_hclStandardLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(&hclStandardLinkConstraintSetMxSingleClass, "hclStandardLinkConstraintSetMxSingle", 0, 0x10,
                  0ULL, 0U, 0ULL, 0U, &hclStandardLinkConstraintSetMx_SingleClass_Members, 5U, 0ULL, 0ULL, 0U, 0U);
}
}   // namespace ns_init_hclStandardLinkConstraintSetMxSingleClass

// @f4 0x142b0eed0
namespace ns_init_hclStandardLinkConstraintSetMxTypeInfo {
extern const char* hclStandardLinkConstraintSetMxTypeInfo;
extern const char* hclStandardLinkConstraintSetMxTypeInfo_m_scopedName;
extern void* hclStandardLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetMxTypeInfo_m_vtable;
extern unsigned __int64 hclStandardLinkConstraintSetMxTypeInfo_m_size;
void* getVtablehclStandardLinkConstraintSetMx();
void finishLoadedObjecthclStandardLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclStandardLinkConstraintSetMx(void* apObject);

void init_hclStandardLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclStandardLinkConstraintSetMx();
	hclStandardLinkConstraintSetMxTypeInfo = "hclStandardLinkConstraintSetMx";
	hclStandardLinkConstraintSetMxTypeInfo_m_scopedName = "!hclStandardLinkConstraintSetMx";
	hclStandardLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStandardLinkConstraintSetMx;
	hclStandardLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStandardLinkConstraintSetMx;
	hclStandardLinkConstraintSetMxTypeInfo_m_vtable = pType;
	hclStandardLinkConstraintSetMxTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclStandardLinkConstraintSetMxTypeInfo
