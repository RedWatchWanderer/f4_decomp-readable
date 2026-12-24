// Functions of Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141df5110
namespace ns_finishLoadedObjecthclBendStiffnessConstraintSetMx {
// finishLoadedObjecthclBendStiffnessConstraintSetMx: finishes a loaded hclBendStiffnessConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 16; }
    virtual ~hclBendStiffnessConstraintSetMx();
};

void finishLoadedObjecthclBendStiffnessConstraintSetMx(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendStiffnessConstraintSetMx(a_flag);
}
}   // namespace ns_finishLoadedObjecthclBendStiffnessConstraintSetMx

// @f4 0x141df5160
namespace ns_getVtablehclBendStiffnessConstraintSetMx {
// getVtablehclBendStiffnessConstraintSetMx: returns the vtable of hclBendStiffnessConstraintSetMx (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBendStiffnessConstraintSetMx();
};

const void* getVtablehclBendStiffnessConstraintSetMx()
{
    uint64_t buffer[10];
    hclBendStiffnessConstraintSetMx* object = ::new (buffer) hclBendStiffnessConstraintSetMx(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBendStiffnessConstraintSetMx
