// Functions of Havok/behavior/behavior/classes/reflections/hkbNodeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5fa0
namespace ns_init_hkbNodeClass {
extern unsigned char hkbNodeEnums[];
extern unsigned char hkbNode_Members[];
extern unsigned char hkbNodeClass[];
extern unsigned char hkbBindableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbNodeClass()
{
    hkClass_ctor(hkbNodeClass, "hkbNode", hkbBindableClass, 80, 0, 0, hkbNodeEnums, 3, hkbNode_Members, 6, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbNodeClass

// @f4 0x142ae6010
namespace ns_init_hkbNodeTypeInfo {
extern const char* hkbNodeTypeInfo;
extern const char* hkbNodeTypeInfo_m_scopedName;
extern void* hkbNodeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNodeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNodeTypeInfo_m_vtable;
extern unsigned __int64 hkbNodeTypeInfo_m_size;
void* getVtablehkbNode_hkbNodeReflection();
void finishLoadedObjecthkbNode(void* apObject);
void cleanupLoadedObjecthkbNode(void* apObject);

void init_hkbNodeTypeInfo()
{
	void* pType = getVtablehkbNode_hkbNodeReflection();
	hkbNodeTypeInfo = "hkbNode";
	hkbNodeTypeInfo_m_scopedName = "!hkbNode";
	hkbNodeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNode;
	hkbNodeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNode;
	hkbNodeTypeInfo_m_vtable = pType;
	hkbNodeTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbNodeTypeInfo
