// Functions of Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1900
namespace ns_finishLoadedObjecthkpBallAndSocketConstraintDataAtoms {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms()
{
}
}   // namespace ns_finishLoadedObjecthkpBallAndSocketConstraintDataAtoms

// @f4 0x141df1910
namespace ns_cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms()
{
}
}   // namespace ns_cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms

// @f4 0x141df1920
namespace ns_finishLoadedObjecthkpBallAndSocketConstraintData {
uint64_t hkpConstraintData_ctor(uint64_t);

extern unsigned char hkpBallAndSocketConstraintData_vftable[];

void finishLoadedObjecthkpBallAndSocketConstraintData(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        hkpConstraintData_ctor(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkpBallAndSocketConstraintData_vftable);
    }
}
}   // namespace ns_finishLoadedObjecthkpBallAndSocketConstraintData

// @f4 0x141df1950
namespace ns_cleanupLoadedObjecthkpBallAndSocketConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpBallAndSocketConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpBallAndSocketConstraintData

// @f4 0x141df1960
namespace ns_getVtablehkpBallAndSocketConstraintData {
struct Localm78;

struct Localm78
{
	char pad00[0x68];
};

extern void* hkpBallAndSocketConstraintData_vftable[];
void hkpConstraintData_ctor(void*, unsigned int);

void* getVtablehkpBallAndSocketConstraintData()
{
	Localm78 kLocalm78;
	hkpConstraintData_ctor(&kLocalm78, 0);
	return hkpBallAndSocketConstraintData_vftable;
}
}   // namespace ns_getVtablehkpBallAndSocketConstraintData

// @f4 0x141df19a0
namespace ns_hkpBallAndSocketConstraintData_ctor_hkFinishLoadedObjectFlag {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkpConstraintData_ctor(ConstructedObject* object);

extern const char hkpBallAndSocketConstraintData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkpBallAndSocketConstraintData_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hkpConstraintData_ctor(object);
    object->vtable = &hkpBallAndSocketConstraintData_vftable;
    return object;
}
}   // namespace ns_hkpBallAndSocketConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b07b00
namespace ns_init_hkpBallAndSocketConstraintDataAtomsClass {
extern unsigned char hkpBallAndSocketConstraintData_AtomsClass_Members[];
extern unsigned char hkpBallAndSocketConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpBallAndSocketConstraintDataAtomsClass()
{
    hkClass_ctor(hkpBallAndSocketConstraintDataAtomsClass, "hkpBallAndSocketConstraintDataAtoms", 0, 80, 0, 0, 0, 0, hkpBallAndSocketConstraintData_AtomsClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpBallAndSocketConstraintDataAtomsClass

// @f4 0x142b07b70
namespace ns_init_hkpBallAndSocketConstraintDataClass {
extern unsigned char hkpBallAndSocketConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpBallAndSocketConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBallAndSocketConstraintDataClass()
{
    hkClass_ctor(hkpBallAndSocketConstraintDataClass, "hkpBallAndSocketConstraintData", hkpConstraintDataClass, 112, 0, 0, 0, 0, hkpBallAndSocketConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpBallAndSocketConstraintDataClass

// @f4 0x142b07be0
namespace ns_init_hkpBallAndSocketConstraintDataTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkpBallAndSocketConstraintDataTypeInfo;
const void* getVtablehkpBallAndSocketConstraintData();
void finishLoadedObjecthkpBallAndSocketConstraintData(void* object, int finishing);
void cleanupLoadedObjecthkpBallAndSocketConstraintData(void* object);

// src: string ("hkpBallAndSocketConstraintData" type info registration)
void InitTypeInfo_hkpBallAndSocketConstraintData()
{
    const void* vtable = getVtablehkpBallAndSocketConstraintData();
    hkpBallAndSocketConstraintDataTypeInfo.typeName = "hkpBallAndSocketConstraintData";
    hkpBallAndSocketConstraintDataTypeInfo.scopedName = "!hkpBallAndSocketConstraintData";
    hkpBallAndSocketConstraintDataTypeInfo.finishLoadedObject = finishLoadedObjecthkpBallAndSocketConstraintData;
    hkpBallAndSocketConstraintDataTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkpBallAndSocketConstraintData;
    hkpBallAndSocketConstraintDataTypeInfo.vtable = vtable;
    hkpBallAndSocketConstraintDataTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkpBallAndSocketConstraintDataTypeInfo
