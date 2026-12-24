// Functions of Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b105d0
namespace ns_init_hknpDestructionShapePropertiesClass {
extern unsigned char hknpDestructionShapePropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpDestructionShapePropertiesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDestructionShapePropertiesClass()
{
    hkClass_ctor(hknpDestructionShapePropertiesClass, "hknpDestructionShapeProperties", hkReferencedObjectClass_2, 96, 0, 0, 0, 0, hknpDestructionShapePropertiesClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDestructionShapePropertiesClass

// @f4 0x142b10640
namespace ns_init_hknpDestructionShapePropertiesTypeInfo {
extern const char* hknpDestructionShapePropertiesTypeInfo;
extern const char* hknpDestructionShapePropertiesTypeInfo_m_scopedName;
extern void* hknpDestructionShapePropertiesTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDestructionShapePropertiesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDestructionShapePropertiesTypeInfo_m_vtable;
extern unsigned __int64 hknpDestructionShapePropertiesTypeInfo_m_size;
void* getVtablehknpDestructionShapeProperties();
void finishLoadedObjecthknpDestructionShapeProperties(void* apObject);
void cleanupLoadedObjecthknpDestructionShapeProperties(void* apObject);

void init_hknpDestructionShapePropertiesTypeInfo()
{
	void* pType = getVtablehknpDestructionShapeProperties();
	hknpDestructionShapePropertiesTypeInfo = "hknpDestructionShapeProperties";
	hknpDestructionShapePropertiesTypeInfo_m_scopedName = "!hknpDestructionShapeProperties";
	hknpDestructionShapePropertiesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDestructionShapeProperties;
	hknpDestructionShapePropertiesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDestructionShapeProperties;
	hknpDestructionShapePropertiesTypeInfo_m_vtable = pType;
	hknpDestructionShapePropertiesTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hknpDestructionShapePropertiesTypeInfo
