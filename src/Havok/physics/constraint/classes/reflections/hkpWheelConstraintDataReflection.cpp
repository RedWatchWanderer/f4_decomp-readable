// Functions of Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141dedab0
namespace ns_finishLoadedObjecthkpWheelConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpWheelConstraintDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpWheelConstraintDataAtoms

// @f4 0x141dedac0
namespace ns_cleanupLoadedObjecthkpWheelConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpWheelConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpWheelConstraintDataAtoms

// @f4 0x141dedad0
namespace ns_finishLoadedObjecthkpWheelConstraintData {
extern uint8_t hkpWheelConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpWheelConstraintData(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpWheelConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpWheelConstraintData

// @f4 0x141dedb00
namespace ns_cleanupLoadedObjecthkpWheelConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpWheelConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpWheelConstraintData

// @f4 0x141dedb10
namespace ns_getVtablehkpWheelConstraintData {
// src: PC_PDB_2019 0x141dedb10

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

// A wheel constraint's data block, 0x188 bytes.
class hkpWheelConstraintData : public hkpConstraintData
{
public:
    hkpWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dedb10
const void* getVtablehkpWheelConstraintData()
{
    hkpWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpWheelConstraintData

// @f4 0x141dedb70
namespace ns_hkpWheelConstraintData_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpWheelConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpWheelConstraintData_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpWheelConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpWheelConstraintData_ctor_hkFinishLoadedObjectFlag
