// Functions of bsmain/BSBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141cd77f0  bsmain/BSBound.cpp:109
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
    NiPoint3 Center;  // 18
    NiPoint3 Extents;  // 24
};

bool NiExtraData_IsEqual(BSBound* bound, BSBound* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSBound) and RTTI. Equal when the base part is
// equal and the bound's geometry matches.
bool IsEqual(BSBound* bound, BSBound* apObject)
{
    bool bres = NiExtraData_IsEqual(bound, apObject);
    if (bres) {
        bres = SamePoint(bound->Center, apObject->Center);
        bres &= SamePoint(bound->Extents, apObject->Extents);
    }
    return bres;
}
