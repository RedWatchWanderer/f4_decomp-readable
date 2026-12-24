// Functions of Havok/physics/constraint/classes/reflections/hkpStiffSpringConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc030
namespace ns_init_hkpStiffSpringConstraintDataAtomsClass {
extern unsigned char hkpStiffSpringConstraintData_AtomsClass_Members[];
extern unsigned char hkpStiffSpringConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpStiffSpringConstraintDataAtomsClass()
{
    hkClass_ctor(hkpStiffSpringConstraintDataAtomsClass, "hkpStiffSpringConstraintDataAtoms", 0, 80, 0, 0, 0, 0, hkpStiffSpringConstraintData_AtomsClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpStiffSpringConstraintDataAtomsClass

// @f4 0x142afc0a0
namespace ns_init_hkpStiffSpringConstraintDataClass {
extern unsigned char hkpStiffSpringConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpStiffSpringConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpStiffSpringConstraintDataClass()
{
    hkClass_ctor(hkpStiffSpringConstraintDataClass, "hkpStiffSpringConstraintData", hkpConstraintDataClass, 112, 0, 0, 0, 0, hkpStiffSpringConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpStiffSpringConstraintDataClass

// @f4 0x142afc110
namespace ns_init_hkpStiffSpringConstraintDataTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkpStiffSpringConstraintDataTypeInfo;
void finishLoadedObjecthkpStiffSpringConstraintData(void* object, int32_t finishing);
void cleanupLoadedObjecthkpStiffSpringConstraintData(void* object);
const void* getVtablehkpStiffSpringConstraintData();

void init_hkpStiffSpringConstraintDataTypeInfo()
{
    const void* vtable = getVtablehkpStiffSpringConstraintData();
    hkpStiffSpringConstraintDataTypeInfo.name = "hkpStiffSpringConstraintData";
    hkpStiffSpringConstraintDataTypeInfo.signature = "!hkpStiffSpringConstraintData";
    hkpStiffSpringConstraintDataTypeInfo.finishLoadedObject = finishLoadedObjecthkpStiffSpringConstraintData;
    hkpStiffSpringConstraintDataTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkpStiffSpringConstraintData;
    hkpStiffSpringConstraintDataTypeInfo.vtable = vtable;
    hkpStiffSpringConstraintDataTypeInfo.objectSize = 0x70;
}
}   // namespace ns_init_hkpStiffSpringConstraintDataTypeInfo
