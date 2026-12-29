// Functions of bsmain/BSBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141cd77f0
namespace ns_BSBound_IsEqual {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSBound@@); compared fields from this function
class BSBound {
public:
    virtual ~BSBound();

    uint32_t m_uiRefCount;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    NiPoint3 center;  // 18
    NiPoint3 extents;  // 24
};

bool NiExtraData_IsEqual(BSBound* bound, BSBound* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSBound) and RTTI. Equal when the base part is
// equal and the bound's geometry matches.
bool IsEqual(BSBound* bound, BSBound* other)
{
    bool equal = NiExtraData_IsEqual(bound, other);
    if (equal) {
        equal = SamePoint(bound->center, other->center);
        equal &= SamePoint(bound->extents, other->extents);
    }
    return equal;
}
}   // namespace ns_BSBound_IsEqual
