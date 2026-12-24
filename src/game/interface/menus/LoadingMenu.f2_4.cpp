// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14129b060
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BinarySearch_lambda_bb8dd456 {
// BinarySearch_lambda_bb8dd456: BinarySearch for the loading-screen preview offset whose projected point reaches the right screen edge.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float fLoadingModel_MinScreenThresholdX_uValue_str;
struct LoadingScreenRightEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= fLoadingModel_MinScreenThresholdX_uValue_str ? int(screenX > fLoadingModel_MinScreenThresholdX_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129b060 (sibling of 0x14129ad90)
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenRightEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_bb8dd456
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
