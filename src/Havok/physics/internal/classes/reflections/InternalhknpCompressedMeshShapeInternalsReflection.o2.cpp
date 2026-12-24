// Functions of Havok/physics/internal/classes/reflections/InternalhknpCompressedMeshShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b133f0
namespace ns_init_hknpCompressedMeshShapeDataClass {
extern unsigned char hknpCompressedMeshShapeDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpCompressedMeshShapeDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompressedMeshShapeDataClass()
{
    hkClass_ctor(hknpCompressedMeshShapeDataClass, "hknpCompressedMeshShapeData", hkReferencedObjectClass_2, 208, 0, 0, 0, 0, hknpCompressedMeshShapeDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompressedMeshShapeDataClass

// @f4 0x142b13460
namespace ns_init_hknpCompressedMeshShapeDataTypeInfo {
extern const void* hknpCompressedMeshShapeDataTypeInfo;
extern const void* hknpCompressedMeshShapeDataTypeInfo_m_scopedName;
extern void (*hknpCompressedMeshShapeDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpCompressedMeshShapeDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpCompressedMeshShapeDataTypeInfo_m_vtable;
extern unsigned __int64 hknpCompressedMeshShapeDataTypeInfo_m_size;
extern char string_2276[];
extern char string_2277[];
void* getVtablehknpCompressedMeshShapeData();
void finishLoadedObjecthknpCompressedMeshShapeData();
void cleanupLoadedObjecthknpCompressedMeshShapeData();

void init_hknpCompressedMeshShapeDataTypeInfo()
{
	void* pResult = getVtablehknpCompressedMeshShapeData();
	hknpCompressedMeshShapeDataTypeInfo = string_2276;
	hknpCompressedMeshShapeDataTypeInfo_m_scopedName = string_2277;
	hknpCompressedMeshShapeDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompressedMeshShapeData;
	hknpCompressedMeshShapeDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCompressedMeshShapeData;
	hknpCompressedMeshShapeDataTypeInfo_m_vtable = pResult;
	hknpCompressedMeshShapeDataTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hknpCompressedMeshShapeDataTypeInfo

// @f4 0x142b134c0
namespace ns_init_hknpCompressedMeshShapeInternalsKeyMaskClass {
extern unsigned char hknpCompressedMeshShapeInternals_KeyMaskClass_Members[];
extern unsigned char hknpShapeKeyMaskClass[];
extern unsigned char hknpCompressedMeshShapeInternalsKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompressedMeshShapeInternalsKeyMaskClass()
{
    hkClass_ctor(hknpCompressedMeshShapeInternalsKeyMaskClass, "hknpCompressedMeshShapeInternalsKeyMask", hknpShapeKeyMaskClass, 32, 0, 0, 0, 0, hknpCompressedMeshShapeInternals_KeyMaskClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompressedMeshShapeInternalsKeyMaskClass

// @f4 0x142b13530
namespace ns_init_hknpCompressedMeshShapeInternalsKeyMaskTypeInfo {
extern const char* hknpCompressedMeshShapeInternalsKeyMaskTypeInfo;
extern const char* hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_scopedName;
extern void* hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_vtable;
extern unsigned __int64 hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_size;
void* getVtablehknpCompressedMeshShapeInternalsKeyMask();
void finishLoadedObjecthknpCompressedMeshShapeInternalsKeyMask(void* apObject);
void cleanupLoadedObjecthknpCompressedMeshShapeInternalsKeyMask(void* apObject);

void init_hknpCompressedMeshShapeInternalsKeyMaskTypeInfo()
{
	void* pType = getVtablehknpCompressedMeshShapeInternalsKeyMask();
	hknpCompressedMeshShapeInternalsKeyMaskTypeInfo = "hknpCompressedMeshShapeInternalsKeyMask";
	hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_scopedName = "!hknpCompressedMeshShapeInternals::KeyMask";
	hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompressedMeshShapeInternalsKeyMask;
	hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCompressedMeshShapeInternalsKeyMask;
	hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_vtable = pType;
	hknpCompressedMeshShapeInternalsKeyMaskTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpCompressedMeshShapeInternalsKeyMaskTypeInfo

// @f4 0x142b13590
namespace ns_init_hknpCompressedMeshShapeTreeClass {
extern unsigned char hknpCompressedMeshShapeTreeClass[];
extern unsigned char hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpCompressedMeshShapeTreeClass()
{
    hkClass_ctor(hknpCompressedMeshShapeTreeClass, "hknpCompressedMeshShapeTree", hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha, 160, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompressedMeshShapeTreeClass

// @f4 0x142b135f0
namespace ns_init_hknpCompressedMeshShapeTreeDataRunClass {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass_2[];
extern unsigned char hknpCompressedMeshShapeTreeDataRunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpCompressedMeshShapeTreeDataRunClass()
{
    hkClass_ctor(hknpCompressedMeshShapeTreeDataRunClass, "hknpCompressedMeshShapeTreeDataRun", hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass_2, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompressedMeshShapeTreeDataRunClass

// @f4 0x142b13650
namespace ns_init_hknpCompressedMeshShapeTreeDataRunDataClass {
extern unsigned char hknpCompressedMeshShapeTreeDataRunDataClass_Members[];
extern unsigned char hknpCompressedMeshShapeTreeDataRunDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompressedMeshShapeTreeDataRunDataClass()
{
    hkClass_ctor(hknpCompressedMeshShapeTreeDataRunDataClass, "hknpCompressedMeshShapeTreeDataRunData", 0, 2, 0, 0, 0, 0, hknpCompressedMeshShapeTreeDataRunDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompressedMeshShapeTreeDataRunDataClass
