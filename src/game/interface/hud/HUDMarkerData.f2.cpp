// Functions of game/interface/hud/HUDMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cmath>

// @f4 0x140a38a20
namespace ns_HUDMarkerData_GetMinorFrame {
class BSFixedStringCS {
public:
    BSFixedStringCS(const char*) throw();

private:
    void* entry;
};

class PowerArmorGeometry {
public:
    bool GetPowerArmorShouldBeVisible() const;
};

namespace nsHUDMarkerData {
const BSFixedStringCS& QCSTargeted();
const BSFixedStringCS& QCSDiscovered();
const BSFixedStringCS& QCSUndiscovered();
const BSFixedStringCS& QCSAbovePlayer();
const BSFixedStringCS& QCSBelowPlayer();
const BSFixedStringCS& QCSLevelWithPlayer();
}

extern unsigned BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern const char string_2[];
extern const float real_42c80000;
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_127;
extern void atexit_BSFixedStringCS_QEmptyString_empty();
extern "C" int atexit(void (*)());

class HUDMarkerData {
public:
    const BSFixedStringCS& GetMinorFrame() const;

private:
    uint32_t hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarkerHeight;
    int eMapMarkerSubCategories;
};

// src: PC_PDB_2019 0x140a38a20
const BSFixedStringCS& HUDMarkerData::GetMinorFrame() const
{
    using namespace nsHUDMarkerData;
    const int icon = eMarkerIconType;
    switch (icon) {
    default:
    empty:
        if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(string_2);
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        return BSFixedStringCS_QEmptyString_empty;
    case 5:
        switch (eMapMarkerSubCategories) {
        case 1: return QCSUndiscovered();
        case 2: return QCSDiscovered();
        case 3: return QCSTargeted();
        default: goto empty;
        }
    case 1: case 2: case 3: case 4:
    case 6: case 7: case 8: case 9: case 10:
        if (static_cast<unsigned>(icon - 1) <= 1 && real_42c80000 <= fMarkerDisplayDistance)
            return QCSLevelWithPlayer();
        if (BSTSingletonSDMBase_pinstanceS_127->GetPowerArmorShouldBeVisible())
            return QCSLevelWithPlayer();
        switch (eRelativeMarkerHeight) {
        case 1: return QCSBelowPlayer();
        case 2: return QCSLevelWithPlayer();
        case 3: return QCSAbovePlayer();
        default: goto empty;
        }
    }
}
}   // namespace ns_HUDMarkerData_GetMinorFrame

// @f4 0x140a39060
namespace ns_HUDMarkerData_CalculateLocationMarkerScale {
// addr: 0x140a39060
// src: Fallout 4 PC_PDB_2019 0x140a39060 HUDMarkerData::CalculateLocationMarkerScale

extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float fMapMarkerMaxPercentSize_uValue_str;
extern float fMapMarkerMinPercentSize_uValue_str;
extern float fCompMarkerHeight_uValue_str;
extern float real_3c23d70a;

struct HUDMarkerData_140a39060 {
    uint32_t hRef;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarker;
    char pad[12];
};

float HUDMarkerData_CalculateLocationMarkerScale(const HUDMarkerData_140a39060* self)
{
    float maxDist = HUDMarkerData_fMarkerRevealDistSqr;
    float scale;
    if (maxDist != 0.0f) {
        float dist = self->fDistanceToPlayerSqr;
        if (dist >= maxDist)
            dist = maxDist;
        float t = (dist - maxDist) / (0.0f - maxDist);
        scale = (fMapMarkerMaxPercentSize_uValue_str - fMapMarkerMinPercentSize_uValue_str) * t + fMapMarkerMinPercentSize_uValue_str;
    } else {
        scale = fMapMarkerMaxPercentSize_uValue_str;
    }
    return real_3c23d70a * fCompMarkerHeight_uValue_str * scale;
}
}   // namespace ns_HUDMarkerData_CalculateLocationMarkerScale

// @f4 0x140a390d0
namespace ns_HUDMarkerData_CalculateLocationMarkerAlpha {
extern float fMapMarkerMinFadeAlpha_uValue_str;
extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

// src: PDB 1.10.155 HUDMarkerData::CalculateLocationMarkerAlpha
struct HUDMarkerData
{
    int hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;

    float CalculateLocationMarkerAlpha();
};

float HUDMarkerData::CalculateLocationMarkerAlpha()
{
    float reveal = HUDMarkerData_fMarkerRevealDistSqr;
    float full = HUDMarkerData_fMarkerFullAlphaDistanceSqr;
    if (reveal != full)
    {
        float distance = fDistanceToPlayerSqr;
        if (distance >= reveal)
            distance = reveal;

        float alpha = (distance - reveal) / (full - reveal) * (100.0f - fMapMarkerMinFadeAlpha_uValue_str) + fMapMarkerMinFadeAlpha_uValue_str;
        if (alpha > 100.0f)
            return 100.0f;
        if (alpha < 0.0f)
            return 0.0f;
        return alpha;
    }
    return 100.0f;
}
}   // namespace ns_HUDMarkerData_CalculateLocationMarkerAlpha

// @f4 0x140a392c0
namespace ns_HUDMarkerData_CalculateFloatingQuestMarkerAlpha {
extern const float real_42c80000;
extern float fFloatQuestMarkerMinDistance_uValue_str;
extern float fFloatQuestMarkerMaxDistance_uValue_str;

class HUDMarkerData {
public:
    float CalculateFloatingQuestMarkerAlpha() const;

private:
    enum MarkerIconTypes {
        kQuestMarker = 1,
        kDoorQuestMarker = 2,
    };

    unsigned int hMarkerTarget;
    float tMarkerLocation[3];
    float movieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
};

// src: PC_PDB_2019 0x140a392c0
float HUDMarkerData::CalculateFloatingQuestMarkerAlpha() const {
    const float fullAlpha = real_42c80000;
    if (eMarkerIconType == kQuestMarker || eMarkerIconType == kDoorQuestMarker) {
        const float alpha = (std::sqrt(fDistanceToPlayerSqr) - fFloatQuestMarkerMaxDistance_uValue_str) /
                            (fFloatQuestMarkerMinDistance_uValue_str - fFloatQuestMarkerMaxDistance_uValue_str) * fullAlpha;
        if (!(alpha > fullAlpha)) {
            if (alpha < 0.0f) {
                return 0.0f;
            }
            return alpha;
        }
    }
    return fullAlpha;
}
}   // namespace ns_HUDMarkerData_CalculateFloatingQuestMarkerAlpha
