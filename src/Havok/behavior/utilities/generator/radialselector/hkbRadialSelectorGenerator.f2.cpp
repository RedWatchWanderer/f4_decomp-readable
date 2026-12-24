// Functions of Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141f53f80
namespace ns_hkbRadialSelectorGenerator_computeFractionOfInterval {
extern float real_bf800000;
extern float real_40c90fdb;

float hkbRadialSelectorGenerator_computeFractionOfInterval(float value, float start, float end)
{
    if (start == end)
    {
        if (value == start)
            return 0.0f;
        return real_bf800000;
    }
    if (start > end)
    {
        end += real_40c90fdb;
        if (value < start)
            value += real_40c90fdb;
    }
    return (value - start) / (end - start);
}
}   // namespace ns_hkbRadialSelectorGenerator_computeFractionOfInterval
