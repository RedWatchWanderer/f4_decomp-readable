// Functions of shared/tesforms/objects/BGSMod_Bridge in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1402f08e0
namespace ns_BGSMod_Property_CompareEQ_float {
struct FloatHolder
{
    int unk00;
    int unk04;
    float component;
};

bool BGSMod_Property_CompareEQ_float(FloatHolder* a, FloatHolder* b)
{
    return b->component == a->component;
}
}   // namespace ns_BGSMod_Property_CompareEQ_float

// @f4 0x1402f0900
namespace ns_BGSMod_Property_CompareNE_float {
struct FloatHolder
{
    int unk00;
    int unk04;
    float component;
};

bool BGSMod_Property_CompareNE_float(FloatHolder* a, FloatHolder* b)
{
    return b->component != a->component;
}
}   // namespace ns_BGSMod_Property_CompareNE_float

// @f4 0x1402f0960
namespace ns_BGSMod_Property_CompareWithin_float {
// src: reasoned — tests the point's third coordinate against an inclusive
// interval.
bool IsPointHeightInRange(const float *point, const void *bounds) {
  const uint8_t *data = static_cast<const uint8_t *>(bounds);
  return point[2] >= *reinterpret_cast<const float *>(data + 8) &&
         point[2] <= *reinterpret_cast<const float *>(data + 0x28);
}
}   // namespace ns_BGSMod_Property_CompareWithin_float
