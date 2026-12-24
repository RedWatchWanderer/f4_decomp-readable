// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aea440
namespace ns_init_hkMemoryMeshBodyClass {
extern unsigned char hkMemoryMeshBody_Members[];
extern unsigned char hkMemoryMeshBodyClass[];
extern unsigned char hkMeshBodyClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshBodyClass()
{
    hkClass_ctor(hkMemoryMeshBodyClass, "hkMemoryMeshBody", hkMeshBodyClass, 128, 0, 0, 0, 0, hkMemoryMeshBody_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMemoryMeshBodyClass

// @f4 0x142aea4b0
namespace ns_init_hkMemoryMeshBodyTypeInfo {
extern const char* hkMemoryMeshBodyTypeInfo;
extern const char* hkMemoryMeshBodyTypeInfo_m_scopedName;
extern void* hkMemoryMeshBodyTypeInfo_m_finishLoadedObjectFunction;
extern void* hkMemoryMeshBodyTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkMemoryMeshBodyTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshBodyTypeInfo_m_size;
void* getVtablehkMemoryMeshBody_hkMemoryMeshBodyReflection();
void finishLoadedObjecthkMemoryMeshBody(void* apObject);
void cleanupLoadedObjecthkMemoryMeshBody(void* apObject);

void init_hkMemoryMeshBodyTypeInfo()
{
	void* pType = getVtablehkMemoryMeshBody_hkMemoryMeshBodyReflection();
	hkMemoryMeshBodyTypeInfo = "hkMemoryMeshBody";
	hkMemoryMeshBodyTypeInfo_m_scopedName = "!hkMemoryMeshBody";
	hkMemoryMeshBodyTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshBody;
	hkMemoryMeshBodyTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshBody;
	hkMemoryMeshBodyTypeInfo_m_vtable = pType;
	hkMemoryMeshBodyTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hkMemoryMeshBodyTypeInfo
