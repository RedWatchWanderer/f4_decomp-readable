// Functions of game/ai/combat/CombatAIFormulas_Cover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14123cc10
extern const float fCombatCoverActiveRangeMultMax_uValue_str;
extern const float fCombatCoverActiveRangeOffsetMax_uValue_str;
extern const float fCombatCoverActiveRangeMultMin_uValue_str;
extern const float fCombatCoverActiveRangeOffsetMin_uValue_str;
extern const float fCombatCoverMinimumActiveRange_uValue_str;

struct CombatInventory
{
    uint8_t unk000[0x1b0];
    float fMaxRange;  // 0x1b0
};

struct CombatController
{
    uint8_t unk00[0x50];
    CombatInventory* pCombatInventory;  // 0x50
};

// A pair of floats (x, y).
struct CombatRange
{
    float fMinRange;
    float fMaxRange;
};

struct Actor
{
    uint8_t unk000[0x328];
    CombatController* pCombatController;  // 0x328
};

void CombatAIFormulas_CalcActiveOptimalRanges(Actor* source, void* context, CombatRange* values);

// Maps the source's two values to a range: the upper end is clamped to [0, limit], the lower end to [minimum, upper].
void CombatAIFormulas_CalcActiveCoverRanges(Actor* source, void* context, CombatRange* range)
{
    if (source->pCombatController) {
        CombatRange values = {0.0f, 0.0f};
        CombatAIFormulas_CalcActiveOptimalRanges(source, context, &values);
        float limit = source->pCombatController->pCombatInventory->fMaxRange;
        float upper = values.fMaxRange * fCombatCoverActiveRangeMultMax_uValue_str + fCombatCoverActiveRangeOffsetMax_uValue_str;
        upper = upper > 0.0f ? upper : 0.0f;
        upper = upper < limit ? upper : limit;
        range->fMaxRange = upper;
        float lower = values.fMinRange * fCombatCoverActiveRangeMultMin_uValue_str + fCombatCoverActiveRangeOffsetMin_uValue_str;
        lower = lower > fCombatCoverMinimumActiveRange_uValue_str ? lower : fCombatCoverMinimumActiveRange_uValue_str;
        lower = lower < upper ? lower : upper;
        range->fMinRange = lower;
    }
}

// @f4 0x14123cea0
// Computes a value from CombatAIFormulas_CalcDefensiveMultOffset, reshapes it with CombatAIFormulas_Interpolate_3 and three settings, and scales it down when
// the linked record's timestamp (+0x328 -> +0x48 -> +0x5c) is more recent than a settings window. Real name unknown.

extern float fCombatCoverBlindFireChanceMin_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceMid_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceMax_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceBonusLastAttackedTime_uValue_str;   // recent window
extern float fCombatCoverBlindFireChanceBonusMult_uValue_str;   // recent multiplier
extern float AITimer_fTimer;   // current game time

struct AITimeStamp
{
    float fTimeStamp;
};

struct CombatState
{
    char unk00[0x5c];
    AITimeStamp fLastAttackedTimeStamp;      // 5c
};

struct TimedLink
{
    char unk00[0x48];
    CombatState* record;  // 48
};

float CombatAIFormulas_Interpolate_3(float value, float a, float b, float c);

struct Scored
{
    float CombatAIFormulas_CalcDefensiveMultOffset();
    float CombatAIFormulas_CalcCoverBlindFireChance();

    char unk000[0x328];
    TimedLink* link;      // 328
};

float Scored::CombatAIFormulas_CalcCoverBlindFireChance()
{
    float result = CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcDefensiveMultOffset(), fCombatCoverBlindFireChanceMin_uValue_str, fCombatCoverBlindFireChanceMid_uValue_str, fCombatCoverBlindFireChanceMax_uValue_str);
    if (link) {
        AITimeStamp stamp = link->record->fLastAttackedTimeStamp;
        if (AITimer_fTimer - stamp.fTimeStamp < fCombatCoverBlindFireChanceBonusLastAttackedTime_uValue_str)
            result *= fCombatCoverBlindFireChanceBonusMult_uValue_str;
    }
    return result;
}
