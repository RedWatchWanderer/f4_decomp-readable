// Functions of shared/regions/TESRegionNoiseFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x140293340
namespace ns_TESRegionNoiseFunction_CosineInterpolate {
class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();
    unsigned short sPersistence;
    unsigned short sOctaves;

private:
    static float CosineInterpolate(float afVal1, float afVal2, float afFrac);
};

// src: PC_PDB_2019 0x140293340
float TESRegionNoiseFunction::CosineInterpolate(float afVal1, float afVal2, float afFrac)
{
    if (afFrac <= 0.0f)
        return afVal1;
    if (afFrac >= 1.0f)
        return afVal2;
    float fFactor = (1.0f - cosf(afFrac * 3.1415927f)) * 0.5f;
    return afVal1 * (1.0f - fFactor) + afVal2 * fFactor;
}
}   // namespace ns_TESRegionNoiseFunction_CosineInterpolate

// @f4 0x1402937a0
namespace ns_TESRegionNoiseFunction_GetValue_NiPoint3_bool_bool {
extern const float real_3f800000;
struct HomogeneousPoint {
  float x;
  float y;
  float z;
};
extern void TESRegionNoiseFunction_GetValue_float_float_bool_bool(void *owner, float x, float y, bool first,
                          bool second);
// src: reasoned — normalizes a homogeneous point before forwarding its planar
// coordinates.
void ForwardNormalizedPoint(void *owner, const HomogeneousPoint *point,
                            bool first, bool second) {
  if (point->z != 0.0f) {
    float inverse = real_3f800000 / point->z;
    TESRegionNoiseFunction_GetValue_float_float_bool_bool(owner, inverse * point->x, inverse * point->y, first, second);
  } else {
    TESRegionNoiseFunction_GetValue_float_float_bool_bool(owner, point->x, point->y, first, second);
  }
}
}   // namespace ns_TESRegionNoiseFunction_GetValue_NiPoint3_bool_bool
