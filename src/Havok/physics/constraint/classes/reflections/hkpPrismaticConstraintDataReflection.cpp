// Functions of Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8760
namespace ns_finishLoadedObjecthkpPrismaticConstraintDataAtoms {
void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkpPrismaticConstraintDataAtoms(void* object)
{
    if (object != 0)
        hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkpPrismaticConstraintDataAtoms

// @f4 0x141de8780
namespace ns_cleanupLoadedObjecthkpPrismaticConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpPrismaticConstraintDataAtoms

// @f4 0x141de8790
namespace ns_finishLoadedObjecthkpPrismaticConstraintData {
extern uint8_t hkpPrismaticConstraintData_vftable[];
extern void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(uint64_t, uint64_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPrismaticConstraintData(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpPrismaticConstraintData_vftable);
    hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpPrismaticConstraintData

// @f4 0x141de87d0
namespace ns_cleanupLoadedObjecthkpPrismaticConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPrismaticConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPrismaticConstraintData

// @f4 0x141de87e0
namespace ns_getVtablehkpPrismaticConstraintData {
extern uint8_t hkpPrismaticConstraintData_vftable;

void hkpConstraintData_ctor(void* object, uint32_t flags);
void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flags);

struct LocalState
{
    void* vtable;
    uint8_t unk08[0x118];
};

void* getVtablehkpPrismaticConstraintData()
{
    LocalState state;
    hkpConstraintData_ctor(&state, 0);
    state.vtable = &hkpPrismaticConstraintData_vftable;
    hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag((uint8_t*)&state + 0x20, 0);
    return state.vtable;
}
}   // namespace ns_getVtablehkpPrismaticConstraintData

// @f4 0x141de8820
namespace ns_hkpPrismaticConstraintData_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag { int v; };

extern "C" {
void hkpConstraintData_ctor(void* self, Flag flag);
void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* self, Flag flag);
extern char hkpPrismaticConstraintData_vftable[];
}

struct Obj {
    char base[0x20];
    char atoms[1];
};

Obj* hkpPrismaticConstraintData_ctor_hkFinishLoadedObjectFlag(Obj* self, Flag flag)
{
    hkpConstraintData_ctor(self, flag);
    *(void**)self = hkpPrismaticConstraintData_vftable;
    hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(self->atoms, flag);
    return self;
}
}   // namespace ns_hkpPrismaticConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b00380
namespace ns_init_hkpPrismaticConstraintDataAtomsClass {
extern unsigned char hkpPrismaticConstraintDataAtomsEnums[];
extern unsigned char hkpPrismaticConstraintData_AtomsClass_Members[];
extern unsigned char hkpPrismaticConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPrismaticConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPrismaticConstraintDataAtomsClass, "hkpPrismaticConstraintDataAtoms", 0, 256, 0, 0, hkpPrismaticConstraintDataAtomsEnums, 1, hkpPrismaticConstraintData_AtomsClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpPrismaticConstraintDataAtomsClass

// @f4 0x142b003f0
namespace ns_init_hkpPrismaticConstraintDataClass {
extern unsigned char hkpPrismaticConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPrismaticConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPrismaticConstraintDataClass()
{
    hkClass_ctor(hkpPrismaticConstraintDataClass, "hkpPrismaticConstraintData", hkpConstraintDataClass, 288, 0, 0, 0, 0, hkpPrismaticConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpPrismaticConstraintDataClass

// @f4 0x142b00460
namespace ns_init_hkpPrismaticConstraintDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkpPrismaticConstraintData();
void finishLoadedObjecthkpPrismaticConstraintData();

extern const char* hkpPrismaticConstraintDataTypeInfo;
extern const char* hkpPrismaticConstraintDataTypeInfo_m_scopedName;
extern void (*hkpPrismaticConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void* hkpPrismaticConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpPrismaticConstraintDataTypeInfo_m_vtable;
extern uint64_t hkpPrismaticConstraintDataTypeInfo_m_size;
extern unsigned char cleanupLoadedObjecthkpPrismaticConstraintData[];

void init_hkpPrismaticConstraintDataTypeInfo()
{
    void* parent = getVtablehkpPrismaticConstraintData();
    hkpPrismaticConstraintDataTypeInfo_m_size = 0x120;
    hkpPrismaticConstraintDataTypeInfo = "hkpPrismaticConstraintData";
    hkpPrismaticConstraintDataTypeInfo_m_scopedName = "!hkpPrismaticConstraintData";
    hkpPrismaticConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPrismaticConstraintData;
    hkpPrismaticConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPrismaticConstraintData;
    hkpPrismaticConstraintDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkpPrismaticConstraintDataTypeInfo
