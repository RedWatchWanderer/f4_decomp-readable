// Functions of Havok/cloth/cloth/classes/reflections/hclAntiPinchConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141df3f00
namespace ns_finishLoadedObjecthclAntiPinchConstraintSet {
// finishLoadedObjecthclAntiPinchConstraintSet: finishes a loaded hclAntiPinchConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 19; }
    virtual ~hclAntiPinchConstraintSet();
};

void finishLoadedObjecthclAntiPinchConstraintSet(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclAntiPinchConstraintSet(a_flag);
}
}   // namespace ns_finishLoadedObjecthclAntiPinchConstraintSet
