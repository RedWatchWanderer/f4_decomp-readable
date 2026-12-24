// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aeaa20
namespace ns_init_hkxSparselyAnimatedStringClass {
extern unsigned char hkxSparselyAnimatedStringClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxSparselyAnimatedStringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedStringClass()
{
    hkClass_ctor(hkxSparselyAnimatedStringClass, "hkxSparselyAnimatedString", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkxSparselyAnimatedStringClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxSparselyAnimatedStringClass

// @f4 0x142aeaa90
namespace ns_init_hkxSparselyAnimatedStringTypeInfo {
extern const char* hkxSparselyAnimatedStringTypeInfo;
extern const char* hkxSparselyAnimatedStringTypeInfo_m_scopedName;
extern void* hkxSparselyAnimatedStringTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxSparselyAnimatedStringTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxSparselyAnimatedStringTypeInfo_m_vtable;
extern unsigned __int64 hkxSparselyAnimatedStringTypeInfo_m_size;
void* getVtablehkxSparselyAnimatedString();
void finishLoadedObjecthkxSparselyAnimatedString(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedString(void* apObject);

void init_hkxSparselyAnimatedStringTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedString();
	hkxSparselyAnimatedStringTypeInfo = "hkxSparselyAnimatedString";
	hkxSparselyAnimatedStringTypeInfo_m_scopedName = "!hkxSparselyAnimatedString";
	hkxSparselyAnimatedStringTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxSparselyAnimatedString;
	hkxSparselyAnimatedStringTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxSparselyAnimatedString;
	hkxSparselyAnimatedStringTypeInfo_m_vtable = pType;
	hkxSparselyAnimatedStringTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkxSparselyAnimatedStringTypeInfo
