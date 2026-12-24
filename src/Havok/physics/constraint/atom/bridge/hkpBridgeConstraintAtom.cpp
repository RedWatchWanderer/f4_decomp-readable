// Functions of Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419e7d40
namespace ns_hkpBridgeConstraintAtom_init {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpConstraintData;

class hkpBridgeConstraintAtom
{
public:
    uint8_t unknown000[8];
    void* callData;
    hkpConstraintData* constraintData;
};

void hkBridgeConstraintAtom_callData(class hkpConstraintData*, class hkpConstraintQueryIn const&, class hkpConstraintQueryOut&);

void hkpBridgeConstraintAtom_init(hkpBridgeConstraintAtom* object, hkpConstraintData* constraintData)
{
    object->callData = &hkBridgeConstraintAtom_callData;
    object->constraintData = constraintData;
}
}   // namespace ns_hkpBridgeConstraintAtom_init

// @f4 0x1419e7d60
namespace ns_hkBridgeConstraintAtom_callData {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void hkBridgeConstraintAtom_callData_hkpConstraintData_hkpConstraintQueryIn_hkpConstraintQueryOut(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace ns_hkBridgeConstraintAtom_callData
