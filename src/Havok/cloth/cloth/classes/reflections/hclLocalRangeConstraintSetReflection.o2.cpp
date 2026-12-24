// Functions of Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141dfbfd0
namespace ns_cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint()
{
}
}   // namespace ns_cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint

// @f4 0x141dfbfe0
namespace ns_finishLoadedObjecthclLocalRangeConstraintSet {
struct Sub10 { int unk00; int unk04; }; // +0x10 subobject
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(Sub10* p);

// hclConstraintSet: Havok constraint container base (// src: RTTI ??_R0?AVhclConstraintSet@@@8)
struct hclConstraintSet
{
    virtual void vf();
    int unk08;
    int unk0c;
    Sub10 sub10; // +0x10
    hclConstraintSet() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(&sub10); }
};

// hclLocalRangeConstraintSet: local-range constraint set (// src: RTTI ??_R0?AVhclLocalRangeConstraintSet@@@8)
struct hclLocalRangeConstraintSet : hclConstraintSet
{
    int field18; // +0x18
    hclLocalRangeConstraintSet() : field18(5) {}
};

void finishLoadedObjecthclLocalRangeConstraintSet(hclLocalRangeConstraintSet* p)
{
    if (p)
        new (p) hclLocalRangeConstraintSet();
}
}   // namespace ns_finishLoadedObjecthclLocalRangeConstraintSet
