// Functions of Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5840
namespace ns_init_hknpPhysicsSystemDataClass {
extern unsigned char hknpPhysicsSystemDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpPhysicsSystemDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpPhysicsSystemDataClass()
{
    hkClass_ctor(hknpPhysicsSystemDataClass, "hknpPhysicsSystemData", hkReferencedObjectClass_2, 120, 0, 0, 0, 0, hknpPhysicsSystemDataClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpPhysicsSystemDataClass

// @f4 0x142ae58b0
namespace ns_init_hknpPhysicsSystemDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpPhysicsSystemData_hknpPhysicsSystemReflection();
void finishLoadedObjecthknpPhysicsSystemData();
void cleanupLoadedObjecthknpPhysicsSystemData();

extern const char* hknpPhysicsSystemDataTypeInfo;
extern const char* hknpPhysicsSystemDataTypeInfo_m_scopedName;
extern void (*hknpPhysicsSystemDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpPhysicsSystemDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpPhysicsSystemDataTypeInfo_m_vtable;
extern uint64_t hknpPhysicsSystemDataTypeInfo_m_size;

void init_hknpPhysicsSystemDataTypeInfo()
{
    void* parent = getVtablehknpPhysicsSystemData_hknpPhysicsSystemReflection();
    hknpPhysicsSystemDataTypeInfo_m_size = 0x78;
    hknpPhysicsSystemDataTypeInfo = "hknpPhysicsSystemData";
    hknpPhysicsSystemDataTypeInfo_m_scopedName = "!hknpPhysicsSystemData";
    hknpPhysicsSystemDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpPhysicsSystemData;
    hknpPhysicsSystemDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpPhysicsSystemData;
    hknpPhysicsSystemDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpPhysicsSystemDataTypeInfo
