// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aea820
namespace ns_init_hkxEnumClass {
extern unsigned char hkxEnumClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxEnumClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumClass()
{
    hkClass_ctor(hkxEnumClass, "hkxEnum", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkxEnumClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkxEnumClass

// @f4 0x142aea890
namespace ns_init_hkxEnumItemClass {
extern unsigned char hkxEnum_ItemClass_Members[];
extern unsigned char hkxEnumItemClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumItemClass()
{
    hkClass_ctor(hkxEnumItemClass, "hkxEnumItem", 0, 16, 0, 0, 0, 0, hkxEnum_ItemClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkxEnumItemClass

// @f4 0x142aea8f0
namespace ns_init_hkxEnumTypeInfo {
extern const char* hkxEnumTypeInfo;
extern const char* hkxEnumTypeInfo_m_scopedName;
extern void* hkxEnumTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxEnumTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxEnumTypeInfo_m_vtable;
extern unsigned __int64 hkxEnumTypeInfo_m_size;
void* getVtablehkxEnum();
void finishLoadedObjecthkxEnum(void* apObject);
void cleanupLoadedObjecthkxEnum(void* apObject);

void init_hkxEnumTypeInfo()
{
	void* pType = getVtablehkxEnum();
	hkxEnumTypeInfo = "hkxEnum";
	hkxEnumTypeInfo_m_scopedName = "!hkxEnum";
	hkxEnumTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxEnum;
	hkxEnumTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxEnum;
	hkxEnumTypeInfo_m_vtable = pType;
	hkxEnumTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkxEnumTypeInfo

// @f4 0x142aea950
namespace ns_init_hkxSparselyAnimatedEnumClass {
extern unsigned char hkxSparselyAnimatedEnumClass_Members[];
extern unsigned char hkxSparselyAnimatedIntClass[];
extern unsigned char hkxSparselyAnimatedEnumClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedEnumClass()
{
    hkClass_ctor(hkxSparselyAnimatedEnumClass_2, "hkxSparselyAnimatedEnum", hkxSparselyAnimatedIntClass, 56, 0, 0, 0, 0, hkxSparselyAnimatedEnumClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxSparselyAnimatedEnumClass

// @f4 0x142aea9c0
namespace ns_init_hkxSparselyAnimatedEnumTypeInfo {
extern const char* hkxSparselyAnimatedEnumTypeInfo;
extern const char* hkxSparselyAnimatedEnumTypeInfo_m_scopedName;
extern void* hkxSparselyAnimatedEnumTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxSparselyAnimatedEnumTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxSparselyAnimatedEnumTypeInfo_m_vtable;
extern unsigned __int64 hkxSparselyAnimatedEnumTypeInfo_m_size;
void* getVtablehkxSparselyAnimatedEnum();
void finishLoadedObjecthkxSparselyAnimatedEnum(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedEnum(void* apObject);

void init_hkxSparselyAnimatedEnumTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedEnum();
	hkxSparselyAnimatedEnumTypeInfo = "hkxSparselyAnimatedEnum";
	hkxSparselyAnimatedEnumTypeInfo_m_scopedName = "!hkxSparselyAnimatedEnum";
	hkxSparselyAnimatedEnumTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxSparselyAnimatedEnum;
	hkxSparselyAnimatedEnumTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxSparselyAnimatedEnum;
	hkxSparselyAnimatedEnumTypeInfo_m_vtable = pType;
	hkxSparselyAnimatedEnumTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hkxSparselyAnimatedEnumTypeInfo
