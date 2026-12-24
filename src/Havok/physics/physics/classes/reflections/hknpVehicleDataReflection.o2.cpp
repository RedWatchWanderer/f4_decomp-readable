// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b11d60
namespace ns_init_hknpVehicleDataClass {
extern unsigned char hknpVehicleDataClass_Members[];
extern unsigned char hknpVehicleData_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hknpVehicleDataClass()
{
    hkClass_ctor(hknpVehicleDataClass, "hknpVehicleData", hkReferencedObjectClass_2, 432, 0, 0, 0, 0, hknpVehicleDataClass_Members, 19, hknpVehicleData_Default, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDataClass

// @f4 0x142b11dd0
namespace ns_init_hknpVehicleDataTypeInfo {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hknpVehicleDataTypeInfo;

void finishLoadedObjecthknpVehicleData(void* object, int finishing);
void cleanupLoadedObjecthknpVehicleData(void* object);
const void* getVtablehknpVehicleData();

// Start-up construction of the type description of hknpVehicleData.
// src: STRING "hknpVehicleData"
void init_hknpVehicleDataTypeInfo()
{
    const void* vtable = getVtablehknpVehicleData();
    hknpVehicleDataTypeInfo.m_typeName = "hknpVehicleData";
    hknpVehicleDataTypeInfo.m_scopedName = "!hknpVehicleData";
    hknpVehicleDataTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleData;
    hknpVehicleDataTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleData;
    hknpVehicleDataTypeInfo.m_vtable = vtable;
    hknpVehicleDataTypeInfo.m_size = 0x1B0;
}
}   // namespace ns_init_hknpVehicleDataTypeInfo

// @f4 0x142b11e30
namespace ns_init_hknpVehicleDataWheelComponentParamsClass {
extern unsigned char hknpVehicleData_WheelComponentParamsClass_Members[];
extern unsigned char hknpVehicleDataWheelComponentParamsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDataWheelComponentParamsClass()
{
    hkClass_ctor(hknpVehicleDataWheelComponentParamsClass, "hknpVehicleDataWheelComponentParams", 0, 40, 0, 0, 0, 0, hknpVehicleData_WheelComponentParamsClass_Members, 10, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDataWheelComponentParamsClass
