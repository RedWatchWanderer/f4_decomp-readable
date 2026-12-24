// Functions of Havok/cloth/cloth/classes/reflections/hclShadowBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0daa0
namespace ns_init_hclShadowBufferDefinitionClass {
extern unsigned char hclShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass_2[];
extern unsigned char hclShadowBufferDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclShadowBufferDefinitionClass()
{
    hkClass_ctor(hclShadowBufferDefinitionClass, "hclShadowBufferDefinition", hclBufferDefinitionClass_2, 96, 0, 0, 0, 0, hclShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclShadowBufferDefinitionClass

// @f4 0x142b0db10
namespace ns_init_hclShadowBufferDefinitionTypeInfo {
typedef void (*Callback)();

extern const char* hclShadowBufferDefinitionTypeInfo;
extern const char* hclShadowBufferDefinitionTypeInfo_m_scopedName;
extern Callback hclShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction;
extern char* hclShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclShadowBufferDefinitionTypeInfo_m_vtable;
extern uint64_t hclShadowBufferDefinitionTypeInfo_m_size;

extern char cleanupLoadedObjecthclShadowBufferDefinition;
void* getVtablehclShadowBufferDefinition();
void finishLoadedObjecthclShadowBufferDefinition();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void init_hclShadowBufferDefinitionTypeInfo() {
    void* parent = getVtablehclShadowBufferDefinition();
    hclShadowBufferDefinitionTypeInfo = "hclShadowBufferDefinition";
    hclShadowBufferDefinitionTypeInfo_m_scopedName = "!hclShadowBufferDefinition";
    hclShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclShadowBufferDefinition;
    hclShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthclShadowBufferDefinition;
    hclShadowBufferDefinitionTypeInfo_m_vtable = parent;
    hclShadowBufferDefinitionTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hclShadowBufferDefinitionTypeInfo
