// Functions of Havok/cloth/cloth/classes/reflections/hclScratchBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0d9d0
namespace ns_init_hclScratchBufferDefinitionClass {
extern unsigned char hclScratchBufferDefinitionClass_Members[];
extern unsigned char hclScratchBufferDefinition_Default[];
extern unsigned char hclBufferDefinitionClass_2[];
extern unsigned char hclScratchBufferDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclScratchBufferDefinitionClass()
{
    hkClass_ctor(hclScratchBufferDefinitionClass, "hclScratchBufferDefinition", hclBufferDefinitionClass_2, 96, 0, 0, 0, 0, hclScratchBufferDefinitionClass_Members, 3, hclScratchBufferDefinition_Default, 0, 0, 0);
}
}   // namespace ns_init_hclScratchBufferDefinitionClass

// @f4 0x142b0da40
namespace ns_init_hclScratchBufferDefinitionTypeInfo {
extern const char* hclScratchBufferDefinitionTypeInfo;
extern const char* hclScratchBufferDefinitionTypeInfo_m_scopedName;
extern void* hclScratchBufferDefinitionTypeInfo_m_finishLoadedObjectFunction;
extern void* hclScratchBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclScratchBufferDefinitionTypeInfo_m_vtable;
extern unsigned __int64 hclScratchBufferDefinitionTypeInfo_m_size;
void* getVtablehclScratchBufferDefinition();
void finishLoadedObjecthclScratchBufferDefinition(void* apObject);
void cleanupLoadedObjecthclScratchBufferDefinition(void* apObject);

void init_hclScratchBufferDefinitionTypeInfo()
{
	void* pType = getVtablehclScratchBufferDefinition();
	hclScratchBufferDefinitionTypeInfo = "hclScratchBufferDefinition";
	hclScratchBufferDefinitionTypeInfo_m_scopedName = "!hclScratchBufferDefinition";
	hclScratchBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclScratchBufferDefinition;
	hclScratchBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclScratchBufferDefinition;
	hclScratchBufferDefinitionTypeInfo_m_vtable = pType;
	hclScratchBufferDefinitionTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hclScratchBufferDefinitionTypeInfo
