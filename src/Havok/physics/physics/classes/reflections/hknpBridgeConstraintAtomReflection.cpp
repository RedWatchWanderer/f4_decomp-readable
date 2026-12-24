// Functions of Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e064d0
namespace ns_finishLoadedObjecthknpBridgeConstraintAtom {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpBridgeConstraintAtom() {
}
}   // namespace ns_finishLoadedObjecthknpBridgeConstraintAtom

// @f4 0x141e064e0
namespace ns_cleanupLoadedObjecthknpBridgeConstraintAtom {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpBridgeConstraintAtom() {
}
}   // namespace ns_cleanupLoadedObjecthknpBridgeConstraintAtom

// @f4 0x141e064f0
namespace ns_finishLoadedObjecthknpMalleableConstraintData {
void hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpMalleableConstraintData(void* object)
{
    if (object != 0)
        hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthknpMalleableConstraintData

// @f4 0x141e06510
namespace ns_cleanupLoadedObjecthknpMalleableConstraintData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMalleableConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMalleableConstraintData

// @f4 0x141e06520
namespace ns_getVtablehknpMalleableConstraintData {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehknpMalleableConstraintData()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehknpMalleableConstraintData

// @f4 0x142b110f0
namespace ns_init_hknpBridgeConstraintAtomClass {
extern unsigned char hknpBridgeConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hknpBridgeConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBridgeConstraintAtomClass()
{
    hkClass_ctor(hknpBridgeConstraintAtomClass, "hknpBridgeConstraintAtom", hkpConstraintAtomClass, 24, 0, 0, 0, 0, hknpBridgeConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBridgeConstraintAtomClass

// @f4 0x142b11160
namespace ns_init_hknpMalleableConstraintDataClass {
struct ReflectionClass;
struct ReflectionMember;

extern ReflectionClass hknpMalleableConstraintDataClass;
extern const ReflectionClass hkpWrappedConstraintDataClass;
extern const ReflectionMember hknpMalleableConstraintDataClass_Members[];

void hkClass_ctor(ReflectionClass* type, const char* name,
    const ReflectionClass* base, int32_t objectSize,
    const void* interfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount,
    const ReflectionMember* members, int32_t memberCount,
    const void* defaults, const void* attributes,
    uint32_t flags, int32_t version);

void init_hknpMalleableConstraintDataClass()
{
    hkClass_ctor(&hknpMalleableConstraintDataClass, "hknpMalleableConstraintData",
        &hkpWrappedConstraintDataClass, 0x40, 0, 0, 0, 0, hknpMalleableConstraintDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMalleableConstraintDataClass

// @f4 0x142b111d0
namespace ns_init_hknpMalleableConstraintDataTypeInfo {
extern const char* hknpMalleableConstraintDataTypeInfo;
extern const char* hknpMalleableConstraintDataTypeInfo_m_scopedName;
extern void* hknpMalleableConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpMalleableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpMalleableConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hknpMalleableConstraintDataTypeInfo_m_size;
void* getVtablehknpMalleableConstraintData();
void finishLoadedObjecthknpMalleableConstraintData(void* apObject);
void cleanupLoadedObjecthknpMalleableConstraintData(void* apObject);

void init_hknpMalleableConstraintDataTypeInfo()
{
	void* pType = getVtablehknpMalleableConstraintData();
	hknpMalleableConstraintDataTypeInfo = "hknpMalleableConstraintData";
	hknpMalleableConstraintDataTypeInfo_m_scopedName = "!hknpMalleableConstraintData";
	hknpMalleableConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMalleableConstraintData;
	hknpMalleableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMalleableConstraintData;
	hknpMalleableConstraintDataTypeInfo_m_vtable = pType;
	hknpMalleableConstraintDataTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpMalleableConstraintDataTypeInfo
