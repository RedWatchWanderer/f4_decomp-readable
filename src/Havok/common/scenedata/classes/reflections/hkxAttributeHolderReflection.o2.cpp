// Functions of Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9060
namespace ns_init_hkxAttributeHolderClass {
extern unsigned char hkxAttributeHolderClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAttributeHolderClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAttributeHolderClass()
{
    hkClass_ctor(hkxAttributeHolderClass, "hkxAttributeHolder", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkxAttributeHolderClass_Members, 1, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxAttributeHolderClass

// @f4 0x142ae90d0
namespace ns_init_hkxAttributeHolderTypeInfo {
// Reflection type info record of the Havok attribute holder class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hkxAttributeHolderTypeInfo_2;
extern const char string_1571[];  // "hkxAttributeHolder"
extern const char string_1878[];  // "!hkxAttributeHolder"

void** getVtablehkxAttributeHolder_hkxAttributeHolderReflection();          // getVtablehkxAttributeHolder
void finishLoadedObjecthkxAttributeHolder_hkxAttributeHolderReflection(void*, int);  // finishLoadedObjecthkxAttributeHolder
void cleanupLoadedObjecthkxAttributeHolder_hkxAttributeHolderReflection(void*);       // cleanupLoadedObjecthkxAttributeHolder

// dynamic initializer for 'hkxAttributeHolderTypeInfo'  // src: PDB 1.10.155
void init_hkxAttributeHolderTypeInfo()
{
    void** vtable = getVtablehkxAttributeHolder_hkxAttributeHolderReflection();
    hkxAttributeHolderTypeInfo_2.m_typeName = string_1571;
    hkxAttributeHolderTypeInfo_2.m_size = 32;  // sizeof(hkxAttributeHolder)
    hkxAttributeHolderTypeInfo_2.m_scopedName = string_1878;
    hkxAttributeHolderTypeInfo_2.m_finishLoadedObjectFunction = finishLoadedObjecthkxAttributeHolder_hkxAttributeHolderReflection;
    hkxAttributeHolderTypeInfo_2.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAttributeHolder_hkxAttributeHolderReflection;
    hkxAttributeHolderTypeInfo_2.m_vtable = vtable;
}
}   // namespace ns_init_hkxAttributeHolderTypeInfo
