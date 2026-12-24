// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408517b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatChargingSearchData_Setup {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

float NiPoint3_UnitizeGetLength(NiPoint3* apPoint) throw();         // NiPoint3::UnitizeGetLength
float NiPoint3_GetZAngleFromVector(const NiPoint3* apPoint) throw();   // NiPoint3::GetZAngleFromVector
// Tuning constants of the charge search (their names are not in the symbol map).
extern const float fCombatChargingGoalAngleNear_uValue_str;   // 180: the default search angle
extern const float fCombatChargingNearDistance_uValue_str;   // 384: the extra distance before a charge is searched
extern const float fCombatChargingGoalAngleFarMinDistance_uValue_str;   // 384: the distance mapped to the smallest angle
extern const float fCombatChargingGoalAngleFarMaxDistance_uValue_str;   // 1024: the distance mapped to the largest angle
extern const float fCombatChargingGoalAngleFarMin_uValue_str;   // 10: the smallest angle
extern const float fCombatChargingGoalAngleFarMax_uValue_str;   // 30: the largest angle

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

// src: PC_PDB_2019 (CombatChargingSearchData; the member names past the points are reasoned)
class CombatChargingSearchData
{
public:
    void Setup(const NiPoint3& arStart, const NiPoint3& arEnd);

    char cData00[0x10];
    NiPoint3 kStart;            // 0x10
    NiPoint3 kEnd;              // 0x1C
    NiPoint3 kDirection;        // 0x28
    char cData34[0x0C];
    float fHeading;             // 0x40
    float fSearchAngle;         // 0x44
    float fSearchTime;          // 0x48
    float fDistance;            // 0x4C
    float fMinDistance;         // 0x50
    float fMinChargeDistance;   // 0x54
};

// src: PC_PDB_2019 0x1408517b0
void CombatChargingSearchData::Setup(const NiPoint3& arStart, const NiPoint3& arEnd)
{
    kStart = arStart;
    kEnd = arEnd;
    kDirection = kStart - kEnd;
    fDistance = NiPoint3_UnitizeGetLength(&kDirection);
    fHeading = NiPoint3_GetZAngleFromVector(&kDirection);
    fSearchAngle = fCombatChargingGoalAngleNear_uValue_str;
    fSearchTime = 0.0f;
    if (fDistance > fMinChargeDistance + fCombatChargingNearDistance_uValue_str)
    {
        fMinDistance = fMinDistance < fDistance ? fMinDistance : fDistance;
        fSearchAngle = MapRangeClamped(fDistance, fCombatChargingGoalAngleFarMinDistance_uValue_str, fCombatChargingGoalAngleFarMaxDistance_uValue_str, fCombatChargingGoalAngleFarMin_uValue_str, fCombatChargingGoalAngleFarMax_uValue_str);
    }
}
}   // namespace ns_CombatChargingSearchData_Setup
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
