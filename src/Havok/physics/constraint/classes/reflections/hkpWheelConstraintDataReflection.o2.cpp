// Functions of Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03970
namespace ns_init_hkpWheelConstraintDataAtomsClass {
extern unsigned char hkpWheelConstraintDataAtomsEnums[];
extern unsigned char hkpWheelConstraintData_AtomsClass_Members[];
extern unsigned char hkpWheelConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelConstraintDataAtomsClass()
{
    hkClass_ctor(hkpWheelConstraintDataAtomsClass, "hkpWheelConstraintDataAtoms", 0, 336, 0, 0, hkpWheelConstraintDataAtomsEnums, 1, hkpWheelConstraintData_AtomsClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpWheelConstraintDataAtomsClass

// @f4 0x142b039e0
namespace ns_init_hkpWheelConstraintDataClass {
extern "C" char hkpWheelConstraintDataClass_Members[];
extern "C" char hkpConstraintDataClass[];
extern "C" char hkpWheelConstraintDataClass[];
// src: the "hkpWheelConstraintData" type-name string in the executable.
extern "C" void hkClass_ctor(void* registry, const char* typeName, const void* typeData, uint32_t typeSize,
    void* a, uint32_t b, void* c, uint32_t d, void* e, uint32_t f, void* g, void* h, uint32_t i, uint32_t j);
void RegisterWheelConstraintDataType()
{
    hkClass_ctor(&hkpWheelConstraintDataClass, "hkpWheelConstraintData", &hkpConstraintDataClass, 0x190,
        nullptr, 0, nullptr, 0, &hkpWheelConstraintDataClass_Members, 3, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkpWheelConstraintDataClass

// @f4 0x142b03a50
namespace ns_init_hkpWheelConstraintDataTypeInfo {
extern const char* hkpWheelConstraintDataTypeInfo;
extern const char* hkpWheelConstraintDataTypeInfo_m_scopedName;
extern void* hkpWheelConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpWheelConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpWheelConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpWheelConstraintDataTypeInfo_m_size;
void* getVtablehkpWheelConstraintData();
void finishLoadedObjecthkpWheelConstraintData(void* apObject);
void cleanupLoadedObjecthkpWheelConstraintData(void* apObject);

void init_hkpWheelConstraintDataTypeInfo()
{
	void* pType = getVtablehkpWheelConstraintData();
	hkpWheelConstraintDataTypeInfo = "hkpWheelConstraintData";
	hkpWheelConstraintDataTypeInfo_m_scopedName = "!hkpWheelConstraintData";
	hkpWheelConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpWheelConstraintData;
	hkpWheelConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpWheelConstraintData;
	hkpWheelConstraintDataTypeInfo_m_vtable = pType;
	hkpWheelConstraintDataTypeInfo_m_size = 0x190;
}
}   // namespace ns_init_hkpWheelConstraintDataTypeInfo
