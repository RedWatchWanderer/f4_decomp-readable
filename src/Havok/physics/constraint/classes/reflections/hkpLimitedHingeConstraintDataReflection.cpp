// Functions of Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2330
namespace ns_finishLoadedObjecthkpLimitedHingeConstraintDataAtoms {
void hkpLimitedHingeConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms(void* object)
{
    if (object != 0)
        hkpLimitedHingeConstraintData_Atoms_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkpLimitedHingeConstraintDataAtoms

// @f4 0x141df2350
namespace ns_cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms

// @f4 0x141df2360
namespace ns_finishLoadedObjecthkpLimitedHingeConstraintData {
extern uint8_t hkpLimitedHingeConstraintData_vftable[];
extern void hkpLimitedHingeConstraintData_Atoms_ctor(uint64_t, uint64_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpLimitedHingeConstraintData(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpLimitedHingeConstraintData_vftable);
    hkpLimitedHingeConstraintData_Atoms_ctor((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpLimitedHingeConstraintData

// @f4 0x141df23a0
namespace ns_cleanupLoadedObjecthkpLimitedHingeConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpLimitedHingeConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpLimitedHingeConstraintData

// @f4 0x141df23b0
namespace ns_getVtablehkpLimitedHingeConstraintData {
extern unsigned char hkpLimitedHingeConstraintData_vftable[];
void hkpLimitedHingeConstraintData_Atoms_ctor(void*, int);
void hkpConstraintData_ctor(void*, int);

void* getVtablehkpLimitedHingeConstraintData(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[280];
    hkpConstraintData_ctor(&tmp, 0);
    tmp = hkpLimitedHingeConstraintData_vftable;
    hkpLimitedHingeConstraintData_Atoms_ctor(&tmp2[0x10], 0);
    return tmp;
}
}   // namespace ns_getVtablehkpLimitedHingeConstraintData

// @f4 0x141df23f0
namespace ns_hkpLimitedHingeConstraintData_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag { int v; };

extern "C" {
void hkpConstraintData_ctor(void* self, Flag flag);
void hkpLimitedHingeConstraintData_Atoms_ctor(void* self, Flag flag);
extern char hkpLimitedHingeConstraintData_vftable[];
}

struct Obj {
    char base[0x20];
    char atoms[1];
};

Obj* hkpLimitedHingeConstraintData_ctor_hkFinishLoadedObjectFlag(Obj* self, Flag flag)
{
    hkpConstraintData_ctor(self, flag);
    *(void**)self = hkpLimitedHingeConstraintData_vftable;
    hkpLimitedHingeConstraintData_Atoms_ctor(self->atoms, flag);
    return self;
}
}   // namespace ns_hkpLimitedHingeConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b086e0
namespace ns_init_hkpLimitedHingeConstraintDataAtomsClass {
extern unsigned char hkpLimitedHingeConstraintDataAtomsEnums[];
extern unsigned char hkpLimitedHingeConstraintData_AtomsClass_Members[];
extern unsigned char hkpLimitedHingeConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpLimitedHingeConstraintDataAtomsClass()
{
    hkClass_ctor(hkpLimitedHingeConstraintDataAtomsClass, "hkpLimitedHingeConstraintDataAtoms", 0, 272, 0, 0, hkpLimitedHingeConstraintDataAtomsEnums, 1, hkpLimitedHingeConstraintData_AtomsClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpLimitedHingeConstraintDataAtomsClass

// @f4 0x142b08750
namespace ns_init_hkpLimitedHingeConstraintDataClass {
extern unsigned char hkpLimitedHingeConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpLimitedHingeConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLimitedHingeConstraintDataClass()
{
    hkClass_ctor(hkpLimitedHingeConstraintDataClass, "hkpLimitedHingeConstraintData", hkpConstraintDataClass, 304, 0, 0, 0, 0, hkpLimitedHingeConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLimitedHingeConstraintDataClass

// @f4 0x142b087c0
namespace ns_init_hkpLimitedHingeConstraintDataTypeInfo {
extern const char* hkpLimitedHingeConstraintDataTypeInfo;
extern const char* hkpLimitedHingeConstraintDataTypeInfo_m_scopedName;
extern void* hkpLimitedHingeConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpLimitedHingeConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpLimitedHingeConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpLimitedHingeConstraintDataTypeInfo_m_size;
void* getVtablehkpLimitedHingeConstraintData();
void finishLoadedObjecthkpLimitedHingeConstraintData(void* apObject);
void cleanupLoadedObjecthkpLimitedHingeConstraintData(void* apObject);

void init_hkpLimitedHingeConstraintDataTypeInfo()
{
	void* pType = getVtablehkpLimitedHingeConstraintData();
	hkpLimitedHingeConstraintDataTypeInfo = "hkpLimitedHingeConstraintData";
	hkpLimitedHingeConstraintDataTypeInfo_m_scopedName = "!hkpLimitedHingeConstraintData";
	hkpLimitedHingeConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpLimitedHingeConstraintData;
	hkpLimitedHingeConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpLimitedHingeConstraintData;
	hkpLimitedHingeConstraintDataTypeInfo_m_vtable = pType;
	hkpLimitedHingeConstraintDataTypeInfo_m_size = 0x130;
}
}   // namespace ns_init_hkpLimitedHingeConstraintDataTypeInfo
