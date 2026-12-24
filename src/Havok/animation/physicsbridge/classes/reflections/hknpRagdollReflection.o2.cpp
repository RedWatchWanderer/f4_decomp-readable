// Functions of Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae26a0
namespace ns_init_hknpRagdollDataClass {
extern unsigned char hknpRagdollDataClass_Members[];
extern unsigned char hknpRagdollDataClass_2[];
extern unsigned char hknpPhysicsSystemDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRagdollDataClass()
{
    hkClass_ctor(hknpRagdollDataClass_2, "hknpRagdollData", hknpPhysicsSystemDataClass, 144, 0, 0, 0, 0, hknpRagdollDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpRagdollDataClass

// @f4 0x142ae2710
namespace ns_init_hknpRagdollDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpRagdollData_hknpRagdollReflection();
void finishLoadedObjecthknpRagdollData();
void cleanupLoadedObjecthknpRagdollData();

extern const char* hknpRagdollDataTypeInfo;
extern const char* hknpRagdollDataTypeInfo_m_scopedName;
extern void (*hknpRagdollDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpRagdollDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpRagdollDataTypeInfo_m_vtable;
extern uint64_t hknpRagdollDataTypeInfo_m_size;

void init_hknpRagdollDataTypeInfo()
{
    void* parent = getVtablehknpRagdollData_hknpRagdollReflection();
    hknpRagdollDataTypeInfo_m_size = 0x90;
    hknpRagdollDataTypeInfo = "hknpRagdollData";
    hknpRagdollDataTypeInfo_m_scopedName = "!hknpRagdollData";
    hknpRagdollDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpRagdollData;
    hknpRagdollDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpRagdollData;
    hknpRagdollDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpRagdollDataTypeInfo
