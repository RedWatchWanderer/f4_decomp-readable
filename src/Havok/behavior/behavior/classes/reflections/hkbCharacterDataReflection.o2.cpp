// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae25d0
namespace ns_init_hkbCharacterDataClass {
extern unsigned char hkbCharacterData_Default[];
extern unsigned char hkbCharacterDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbCharacterDataClass()
{
    hkClass_ctor(hkbCharacterDataClass, "hkbCharacterData", hkReferencedObjectClass_2, 240, 0, 0, 0, 0, hkbCharacterDataClass_Members, 17, hkbCharacterData_Default, 0, 0, 10);
}
}   // namespace ns_init_hkbCharacterDataClass

// @f4 0x142ae2640
namespace ns_init_hkbCharacterDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbCharacterData();

extern unsigned char finishLoadedObjecthkbCharacterData[];
extern unsigned char cleanupLoadedObjecthkbCharacterData[];
extern const char* hkbCharacterDataTypeInfo;
extern const char* hkbCharacterDataTypeInfo_m_scopedName;
extern void* hkbCharacterDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterDataTypeInfo_m_vtable;
extern uint64_t hkbCharacterDataTypeInfo_m_size;

void init_hkbCharacterDataTypeInfo()
{
    void* parent = getVtablehkbCharacterData();
    hkbCharacterDataTypeInfo_m_size = 0xf0;
    hkbCharacterDataTypeInfo = "hkbCharacterData";
    hkbCharacterDataTypeInfo_m_scopedName = "!hkbCharacterData";
    hkbCharacterDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterData;
    hkbCharacterDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterData;
    hkbCharacterDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbCharacterDataTypeInfo
