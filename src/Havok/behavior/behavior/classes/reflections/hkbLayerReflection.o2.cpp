// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd540
namespace ns_init_hkbLayerClass {
extern unsigned char hkbLayer_Default[];
extern unsigned char hkbLayerClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbLayerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbLayerClass()
{
    hkClass_ctor(hkbLayerClass, "hkbLayer", hkbBindableClass, 96, 0, 0, 0, 0, hkbLayerClass_Members, 10, hkbLayer_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbLayerClass

// @f4 0x142afd5b0
namespace ns_init_hkbLayerTypeInfo {
extern const char* hkbLayerTypeInfo;
extern const char* hkbLayerTypeInfo_m_scopedName;
extern void* hkbLayerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbLayerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbLayerTypeInfo_m_vtable;
extern unsigned __int64 hkbLayerTypeInfo_m_size;
void* getVtablehkbLayer();
void finishLoadedObjecthkbLayer(void* apObject);
void cleanupLoadedObjecthkbLayer(void* apObject);

void init_hkbLayerTypeInfo()
{
	void* pType = getVtablehkbLayer();
	hkbLayerTypeInfo = "hkbLayer";
	hkbLayerTypeInfo_m_scopedName = "!hkbLayer";
	hkbLayerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLayer;
	hkbLayerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLayer;
	hkbLayerTypeInfo_m_vtable = pType;
	hkbLayerTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkbLayerTypeInfo
