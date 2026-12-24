// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141290a50
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BinarySearch_lambda_a2d81d79 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};

class TESForm;
class TESBoundObject;
class NiAVObject;

namespace BGSCreatedObjectManager { struct BSTCreatedObjectSmartPointerPolicy; }
template<class T, class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> struct NiPointer { T* ptr; };
class NiPoint2 {
public:
    float x, y;
};

struct BaseLoadedInventoryModel {
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima, PanMaxima;
    float fInitialDistance, fBoundRadius, HorizontalBound;
    float VerticalBound, VerticalBoundOffset;
};

struct LoadedInventoryModel : BaseLoadedInventoryModel {};

struct ScreenHeightEval {
    NiPoint3& testPt;
    LoadedInventoryModel& rmodel;
    NiCamera*& pcamera;
};

extern float fInventory3DMinScreenThreshold_uValue_str;

template<class Eval>
float BinarySearch(float aMin, float aMax, float aGranularity, const Eval& arEval);

// src: PC_PDB_2019 0x141290a50
template<>
float BinarySearch(float aMin, float aMax, float aGranularity, const ScreenHeightEval& arEval)
{
    while (aMax - aMin > aGranularity) {
        const float mid = (aMin + aMax) * 0.5f;
        const NiPoint3 world = arEval.testPt + NiPoint3(0, 0, mid + arEval.rmodel.VerticalBound + arEval.rmodel.VerticalBoundOffset);
        float x = 0.0f, y = 0.0f;
        arEval.pcamera->WorldPtToScreenPtNoClip(world, x, y, 1e-5f);
        int comparison = y < fInventory3DMinScreenThreshold_uValue_str ? -1 : (y > fInventory3DMinScreenThreshold_uValue_str);
        if (comparison < 0)
            aMin = mid;
        else if (comparison > 0)
            aMax = mid;
        else
            aMin = aMax = mid;
    }
    return (aMin + aMax) * 0.5f;
}

}   // namespace ns_BinarySearch_lambda_a2d81d79
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
