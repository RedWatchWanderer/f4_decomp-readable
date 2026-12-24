// Functions of Havok/physics/constraint/classes/reflections/hkpHingeConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1140
namespace ns_finishLoadedObjecthkpHingeConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpHingeConstraintDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpHingeConstraintDataAtoms

// @f4 0x141de1150
namespace ns_cleanupLoadedObjecthkpHingeConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpHingeConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpHingeConstraintDataAtoms

// @f4 0x141de1160
namespace ns_finishLoadedObjecthkpHingeConstraintData {
extern uint8_t hkpHingeConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpHingeConstraintData(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpHingeConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpHingeConstraintData

// @f4 0x141de1190
namespace ns_cleanupLoadedObjecthkpHingeConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpHingeConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpHingeConstraintData

// @f4 0x141de11a0
namespace ns_getVtablehkpHingeConstraintData {
// src: PC_PDB_2019 0x141de11a0

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    hkpHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd8];
};

// src: PC_PDB_2019 0x141de11a0
const void* getVtablehkpHingeConstraintData()
{
    hkpHingeConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpHingeConstraintData

// @f4 0x141de11e0
namespace ns_hkpHingeConstraintData_ctor_hkFinishLoadedObjectFlag {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkpConstraintData_ctor(ConstructedObject* object);

extern const char hkpHingeConstraintData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkpHingeConstraintData_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hkpConstraintData_ctor(object);
    object->vtable = &hkpHingeConstraintData_vftable;
    return object;
}
}   // namespace ns_hkpHingeConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142afaa90
namespace ns_init_hkpHingeConstraintDataAtomsClass {
extern unsigned char hkpHingeConstraintDataAtomsEnums[];
extern unsigned char hkpHingeConstraintData_AtomsClass_Members[];
extern unsigned char hkpHingeConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpHingeConstraintDataAtomsClass()
{
    hkClass_ctor(hkpHingeConstraintDataAtomsClass, "hkpHingeConstraintDataAtoms", 0, 192, 0, 0, hkpHingeConstraintDataAtomsEnums, 1, hkpHingeConstraintData_AtomsClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpHingeConstraintDataAtomsClass

// @f4 0x142afab00
namespace ns_init_hkpHingeConstraintDataClass {
extern unsigned char hkpHingeConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpHingeConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeConstraintDataClass()
{
    hkClass_ctor(hkpHingeConstraintDataClass, "hkpHingeConstraintData", hkpConstraintDataClass, 224, 0, 0, 0, 0, hkpHingeConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpHingeConstraintDataClass

// @f4 0x142afab70
namespace ns_init_hkpHingeConstraintDataTypeInfo {
typedef void (*FinishLoadedObject)(void* object, int finishing);
typedef void (*CleanupLoadedObject)(void* object);

struct TypeInfo
{
    const char* name;
    const char* scopedName;
    FinishLoadedObject finish;
    CleanupLoadedObject cleanup;
    const void* vtable;
    size_t objectSize;

    TypeInfo(const char* typeName, const char* typeScopedName,
             FinishLoadedObject finishObject, CleanupLoadedObject cleanupObject,
             const void* typeVtable, size_t size)
        : name(typeName), scopedName(typeScopedName), finish(finishObject),
          cleanup(cleanupObject), vtable(typeVtable), objectSize(size)
    {
    }
};

extern TypeInfo hkpHingeConstraintDataTypeInfo;
void finishLoadedObjecthkpHingeConstraintData(void* object, int finishing);
void cleanupLoadedObjecthkpHingeConstraintData(void* object);
const void* getVtablehkpHingeConstraintData();

void init_hkpHingeConstraintDataTypeInfo()
{
    hkpHingeConstraintDataTypeInfo.TypeInfo::TypeInfo("hkpHingeConstraintData", "!hkpHingeConstraintData",
                                    finishLoadedObjecthkpHingeConstraintData, cleanupLoadedObjecthkpHingeConstraintData, getVtablehkpHingeConstraintData(), 0xe0);
}
}   // namespace ns_init_hkpHingeConstraintDataTypeInfo
