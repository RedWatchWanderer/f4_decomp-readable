// Functions of Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0f070
namespace ns_init_hclStaticShadowBufferDefinitionClass {
extern unsigned char hclStaticShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass_2[];
extern unsigned char hclStaticShadowBufferDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStaticShadowBufferDefinitionClass()
{
    hkClass_ctor(hclStaticShadowBufferDefinitionClass, "hclStaticShadowBufferDefinition", hclBufferDefinitionClass_2, 152, 0, 0, 0, 0, hclStaticShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStaticShadowBufferDefinitionClass

// @f4 0x142b0f0e0
namespace ns_init_hclStaticShadowBufferDefinitionTypeInfo {
extern const void* hclStaticShadowBufferDefinitionTypeInfo;
extern const void* hclStaticShadowBufferDefinitionTypeInfo_m_scopedName;
extern void (*hclStaticShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclStaticShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclStaticShadowBufferDefinitionTypeInfo_m_vtable;
extern unsigned __int64 hclStaticShadowBufferDefinitionTypeInfo_m_size;
extern char string_2243[];
extern char string_2244[];
void* getVtablehclStaticShadowBufferDefinition();
void finishLoadedObjecthclStaticShadowBufferDefinition();
void cleanupLoadedObjecthclStaticShadowBufferDefinition();

void init_hclStaticShadowBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclStaticShadowBufferDefinition();
	hclStaticShadowBufferDefinitionTypeInfo = string_2243;
	hclStaticShadowBufferDefinitionTypeInfo_m_scopedName = string_2244;
	hclStaticShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStaticShadowBufferDefinition;
	hclStaticShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStaticShadowBufferDefinition;
	hclStaticShadowBufferDefinitionTypeInfo_m_vtable = pResult;
	hclStaticShadowBufferDefinitionTypeInfo_m_size = 0x98;
}
}   // namespace ns_init_hclStaticShadowBufferDefinitionTypeInfo
