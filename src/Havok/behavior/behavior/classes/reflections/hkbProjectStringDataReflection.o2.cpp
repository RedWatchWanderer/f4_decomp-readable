// Functions of Havok/behavior/behavior/classes/reflections/hkbProjectStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2ea0
namespace ns_init_hkbProjectStringDataClass {
extern unsigned char hkbProjectStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbProjectStringDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbProjectStringDataClass()
{
    hkClass_ctor(hkbProjectStringDataClass, "hkbProjectStringData", hkReferencedObjectClass_2, 128, 0, 0, 0, 0, hkbProjectStringDataClass_Members, 10, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbProjectStringDataClass

// @f4 0x142ae2f10
namespace ns_init_hkbProjectStringDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbProjectStringData();
void finishLoadedObjecthkbProjectStringData();
void cleanupLoadedObjecthkbProjectStringData();

extern const char* hkbProjectStringDataTypeInfo;
extern const char* hkbProjectStringDataTypeInfo_m_scopedName;
extern void (*hkbProjectStringDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbProjectStringDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbProjectStringDataTypeInfo_m_vtable;
extern uint64_t hkbProjectStringDataTypeInfo_m_size;

void init_hkbProjectStringDataTypeInfo()
{
    void* parent = getVtablehkbProjectStringData();
    hkbProjectStringDataTypeInfo_m_size = 0x80;
    hkbProjectStringDataTypeInfo = "hkbProjectStringData";
    hkbProjectStringDataTypeInfo_m_scopedName = "!hkbProjectStringData";
    hkbProjectStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbProjectStringData;
    hkbProjectStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbProjectStringData;
    hkbProjectStringDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbProjectStringDataTypeInfo
