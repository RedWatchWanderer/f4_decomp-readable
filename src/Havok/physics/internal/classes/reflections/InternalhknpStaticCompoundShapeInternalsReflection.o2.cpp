// Functions of Havok/physics/internal/classes/reflections/InternalhknpStaticCompoundShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13780
namespace ns_init_hknpStaticCompoundShapeInternalsClass {
extern unsigned char hknpStaticCompoundShapeClass[];
extern unsigned char hknpStaticCompoundShapeInternalsClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpStaticCompoundShapeInternalsClass()
{
    hkClass_ctor(hknpStaticCompoundShapeInternalsClass, "hknpStaticCompoundShapeInternals", hknpStaticCompoundShapeClass, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpStaticCompoundShapeInternalsClass

// @f4 0x142b137e0
namespace ns_init_hknpStaticCompoundShapeInternalsTypeInfo {
extern const void* hknpStaticCompoundShapeInternalsTypeInfo;
extern const void* hknpStaticCompoundShapeInternalsTypeInfo_m_scopedName;
extern void (*hknpStaticCompoundShapeInternalsTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpStaticCompoundShapeInternalsTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpStaticCompoundShapeInternalsTypeInfo_m_vtable;
extern unsigned __int64 hknpStaticCompoundShapeInternalsTypeInfo_m_size;
extern char string_2278[];
extern char string_2279[];
void* getVtablehknpStaticCompoundShapeInternals_InternalhknpStaticCompoundShapeInternals();
void finishLoadedObjecthknpStaticCompoundShapeInternals();
void cleanupLoadedObjecthknpStaticCompoundShapeInternals();

void init_hknpStaticCompoundShapeInternalsTypeInfo()
{
	void* pResult = getVtablehknpStaticCompoundShapeInternals_InternalhknpStaticCompoundShapeInternals();
	hknpStaticCompoundShapeInternalsTypeInfo = string_2278;
	hknpStaticCompoundShapeInternalsTypeInfo_m_scopedName = string_2279;
	hknpStaticCompoundShapeInternalsTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpStaticCompoundShapeInternals;
	hknpStaticCompoundShapeInternalsTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpStaticCompoundShapeInternals;
	hknpStaticCompoundShapeInternalsTypeInfo_m_vtable = pResult;
	hknpStaticCompoundShapeInternalsTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hknpStaticCompoundShapeInternalsTypeInfo

// @f4 0x142b13840
namespace ns_init_hknpStaticCompoundShapeKeyMaskClass {
extern unsigned char hknpStaticCompoundShapeKeyMaskClass[];
extern unsigned char hknpCompoundShapeInternalsKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpStaticCompoundShapeKeyMaskClass()
{
    hkClass_ctor(hknpStaticCompoundShapeKeyMaskClass, "hknpStaticCompoundShapeKeyMask", hknpCompoundShapeInternalsKeyMaskClass, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpStaticCompoundShapeKeyMaskClass

// @f4 0x142b138a0
namespace ns_init_hknpStaticCompoundShapeKeyMaskTypeInfo {
extern const char* hknpStaticCompoundShapeKeyMaskTypeInfo;
extern const char* hknpStaticCompoundShapeKeyMaskTypeInfo_m_scopedName;
extern void* hknpStaticCompoundShapeKeyMaskTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpStaticCompoundShapeKeyMaskTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpStaticCompoundShapeKeyMaskTypeInfo_m_vtable;
extern unsigned __int64 hknpStaticCompoundShapeKeyMaskTypeInfo_m_size;
void* getVtablehknpStaticCompoundShapeKeyMask();
void finishLoadedObjecthknpStaticCompoundShapeKeyMask(void* apObject);
void cleanupLoadedObjecthknpStaticCompoundShapeKeyMask(void* apObject);

void init_hknpStaticCompoundShapeKeyMaskTypeInfo()
{
	void* pType = getVtablehknpStaticCompoundShapeKeyMask();
	hknpStaticCompoundShapeKeyMaskTypeInfo = "hknpStaticCompoundShapeKeyMask";
	hknpStaticCompoundShapeKeyMaskTypeInfo_m_scopedName = "!hknpStaticCompoundShapeKeyMask";
	hknpStaticCompoundShapeKeyMaskTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpStaticCompoundShapeKeyMask;
	hknpStaticCompoundShapeKeyMaskTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpStaticCompoundShapeKeyMask;
	hknpStaticCompoundShapeKeyMaskTypeInfo_m_vtable = pType;
	hknpStaticCompoundShapeKeyMaskTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hknpStaticCompoundShapeKeyMaskTypeInfo
