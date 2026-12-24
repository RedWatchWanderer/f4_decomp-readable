// Functions of bsmain/BSNonUniformScaleExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141cff680
namespace ns_BSNonUniformScaleExtraData_IsEqual {
// src: modding community (Gamebryo NiRTTI)
struct ScaleExtraDataRTTI {
    const char* name;
    const ScaleExtraDataRTTI* base;
};

extern ScaleExtraDataRTTI BSNonUniformScaleExtraData_ms_RTTI;  // BSNonUniformScaleExtraData::ms_RTTI

// src: modding community (Gamebryo NiPoint3 with its inline equality)
struct ScalePoint3 {
    float x;
    float y;
    float z;

    bool operator==(const ScalePoint3& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

// src: RTTI (.?AVBSNonUniformScaleExtraData@@, a NiExtraData); fields from this function. GetRTTI is vtable slot 2.
class NonUniformScaleExtraDataView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ScaleExtraDataRTTI* GetRTTI();  // slot 2

    void* unk08;
    void* unk10;
    ScalePoint3 scale;  // 18
};

bool NiExtraData_IsEqual(NonUniformScaleExtraDataView* data, NonUniformScaleExtraDataView* other);  // NiExtraData::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSNonUniformScaleExtraData) and RTTI. Equal when
// the base part is, the other object is exactly this class, and the scales match.
bool IsEqual(NonUniformScaleExtraDataView* data, NonUniformScaleExtraDataView* other)
{
    bool equal = NiExtraData_IsEqual(data, other);
    NonUniformScaleExtraDataView* scaleData = 0;
    if (other && other->GetRTTI() == &BSNonUniformScaleExtraData_ms_RTTI) {
        scaleData = other;
    }
    return equal && scaleData && scaleData->scale == data->scale;
}
}   // namespace ns_BSNonUniformScaleExtraData_IsEqual
