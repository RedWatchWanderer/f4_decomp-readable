// Functions of Havok/cloth/cloth/classes/reflections/hclClothDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8eb0
namespace ns_hclClothData_staticClass {
extern char hclClothDataClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclClothData_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclClothData_staticClass() const
{
    return &hclClothDataClass;
}
}   // namespace ns_hclClothData_staticClass

// @f4 0x141df8ec0
namespace ns_finishLoadedObjecthclClothData {
uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclClothData_vftable[];

void finishLoadedObjecthclClothData(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclClothData_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclClothData

// @f4 0x141df8ef0
namespace ns_cleanupLoadedObjecthclClothData {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothData();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthclClothData()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclClothData

// @f4 0x141df8f00
namespace ns_getVtablehclClothData {
// src: PC_PDB_2019 0x141df8f00
extern uint8_t hclClothData_vftable[];
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, uint32_t flag);

struct Obj
{
    uint64_t vtablePtr;   // 0x00 -> rsp+0x20
    uint8_t pad[0x10];    // 0x08..0x17
    uint8_t tail[0x60];   // 0x18..0x77
};

uint64_t getVtablehclClothData()
{
    Obj o;
    o.vtablePtr = (uint64_t)hclClothData_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&o.pad[8], 0);
    return o.vtablePtr;
}
}   // namespace ns_getVtablehclClothData
