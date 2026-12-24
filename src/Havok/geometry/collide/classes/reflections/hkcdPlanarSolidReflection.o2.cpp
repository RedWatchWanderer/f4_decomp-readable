// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarSolidReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b01a90
namespace ns_init_hkcdPlanarSolidClass {
extern unsigned char hkcdPlanarSolidEnums[];
extern unsigned char hkcdPlanarSolid_Members[];
extern unsigned char hkcdPlanarEntityClass[];
extern unsigned char hkcdPlanarSolidClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarSolidClass()
{
    hkClass_ctor(hkcdPlanarSolidClass, "hkcdPlanarSolid", hkcdPlanarEntityClass, 48, 0, 0, hkcdPlanarSolidEnums, 1, hkcdPlanarSolid_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarSolidClass

// @f4 0x142b01b00
namespace ns_init_hkcdPlanarSolidNodeClass {
extern unsigned char hkcdPlanarSolid_NodeClass_Members[];
extern unsigned char hkcdPlanarSolidNodeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarSolidNodeClass()
{
    hkClass_ctor(hkcdPlanarSolidNodeClass, "hkcdPlanarSolidNode", 0, 28, 0, 0, 0, 0, hkcdPlanarSolid_NodeClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarSolidNodeClass

// @f4 0x142b01b60
namespace ns_init_hkcdPlanarSolidNodeStorageClass {
extern unsigned char hkcdPlanarSolid_NodeStorage_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarSolidNodeStorageClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarSolidNodeStorageClass()
{
    hkClass_ctor(hkcdPlanarSolidNodeStorageClass, "hkcdPlanarSolidNodeStorage", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkcdPlanarSolid_NodeStorage_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarSolidNodeStorageClass

// @f4 0x142b01bd0
namespace ns_init_hkcdPlanarSolidNodeStorageTypeInfo {
// Havok's run-time type information for one class: names, the post-load and clean-up callbacks, the vtable and the
// object size.
struct hkTypeInfo
{
	const char* m_typeName;
	const char* m_scopedName;
	void (*m_finishLoadedObjectFunction)();
	void (*m_cleanupLoadedObjectFunction)();
	const void* m_vtable;
	unsigned long long m_size;
};

extern hkTypeInfo hkcdPlanarSolidNodeStorageTypeInfo;

const void* getVtablehkcdPlanarSolidNodeStorage();
void finishLoadedObjecthkcdPlanarSolidNodeStorage();
void cleanupLoadedObjecthkcdPlanarSolidNodeStorage();

// Dynamic initialiser of the type information of hkcdPlanarSolid::NodeStorage.
void init_hkcdPlanarSolidNodeStorageTypeInfo()
{
	const void* vtable = getVtablehkcdPlanarSolidNodeStorage();
	hkcdPlanarSolidNodeStorageTypeInfo.m_typeName = "hkcdPlanarSolidNodeStorage";
	hkcdPlanarSolidNodeStorageTypeInfo.m_scopedName = "!hkcdPlanarSolid::NodeStorage";
	hkcdPlanarSolidNodeStorageTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarSolidNodeStorage;
	hkcdPlanarSolidNodeStorageTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarSolidNodeStorage;
	hkcdPlanarSolidNodeStorageTypeInfo.m_vtable = vtable;
	hkcdPlanarSolidNodeStorageTypeInfo.m_size = 0x28;
}
}   // namespace ns_init_hkcdPlanarSolidNodeStorageTypeInfo

// @f4 0x142b01c30
namespace ns_init_hkcdPlanarSolidTypeInfo {
extern const char* hkcdPlanarSolidTypeInfo;
extern const char* hkcdPlanarSolidTypeInfo_m_scopedName;
extern void* hkcdPlanarSolidTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarSolidTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarSolidTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarSolidTypeInfo_m_size;
void* getVtablehkcdPlanarSolid();
void finishLoadedObjecthkcdPlanarSolid(void* apObject);
void cleanupLoadedObjecthkcdPlanarSolid(void* apObject);

void init_hkcdPlanarSolidTypeInfo()
{
	void* pType = getVtablehkcdPlanarSolid();
	hkcdPlanarSolidTypeInfo = "hkcdPlanarSolid";
	hkcdPlanarSolidTypeInfo_m_scopedName = "!hkcdPlanarSolid";
	hkcdPlanarSolidTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarSolid;
	hkcdPlanarSolidTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarSolid;
	hkcdPlanarSolidTypeInfo_m_vtable = pType;
	hkcdPlanarSolidTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkcdPlanarSolidTypeInfo
