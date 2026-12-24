// Functions of Havok/physics/constraint/classes/reflections/hkpStiffSpringConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3400
namespace ns_finishLoadedObjecthkpStiffSpringConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpStiffSpringConstraintDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpStiffSpringConstraintDataAtoms

// @f4 0x141de3410
namespace ns_cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms

// @f4 0x141de3420
namespace ns_finishLoadedObjecthkpStiffSpringConstraintData {
extern uint8_t hkpStiffSpringConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpStiffSpringConstraintData(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpStiffSpringConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpStiffSpringConstraintData

// @f4 0x141de3450
namespace ns_cleanupLoadedObjecthkpStiffSpringConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpStiffSpringConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpStiffSpringConstraintData

// @f4 0x141de3460
namespace ns_getVtablehkpStiffSpringConstraintData {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    hkpStiffSpringConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x68];  // 0x08
};

void* getVtablehkpStiffSpringConstraintData()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpStiffSpringConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace ns_getVtablehkpStiffSpringConstraintData

// @f4 0x141de34c0
namespace ns_hkpStiffSpringConstraintData_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpStiffSpringConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpStiffSpringConstraintData_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpStiffSpringConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpStiffSpringConstraintData_ctor_hkFinishLoadedObjectFlag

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
