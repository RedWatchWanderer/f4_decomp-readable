// Functions of game/ai/combat/CombatAIFormulas_Cover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14123cc10
namespace ns_CombatAIFormulas_CalcActiveCoverRanges {
extern const float fCombatCoverActiveRangeMultMax_uValue_str;
extern const float fCombatCoverActiveRangeOffsetMax_uValue_str;
extern const float fCombatCoverActiveRangeMultMin_uValue_str;
extern const float fCombatCoverActiveRangeOffsetMin_uValue_str;
extern const float fCombatCoverMinimumActiveRange_uValue_str;

struct LimitData
{
    uint8_t unk000[0x1b0];
    float limit;  // 0x1b0
};

struct LimitOwner
{
    uint8_t unk00[0x50];
    LimitData* data;  // 0x50
};

// A pair of floats (x, y).
struct FloatPair
{
    float x;
    float y;
};

struct RangeSource
{
    uint8_t unk000[0x328];
    LimitOwner* limits;  // 0x328
};

void CombatAIFormulas_CalcActiveOptimalRanges(RangeSource* source, void* context, FloatPair* values);

// Maps the source's two values to a range: the upper end is clamped to [0, limit], the lower end to [minimum, upper].
void CombatAIFormulas_CalcActiveCoverRanges(RangeSource* source, void* context, FloatPair* range)
{
    if (source->limits) {
        FloatPair values = {0.0f, 0.0f};
        CombatAIFormulas_CalcActiveOptimalRanges(source, context, &values);
        float limit = source->limits->data->limit;
        float upper = values.y * fCombatCoverActiveRangeMultMax_uValue_str + fCombatCoverActiveRangeOffsetMax_uValue_str;
        upper = upper > 0.0f ? upper : 0.0f;
        upper = upper < limit ? upper : limit;
        range->y = upper;
        float lower = values.x * fCombatCoverActiveRangeMultMin_uValue_str + fCombatCoverActiveRangeOffsetMin_uValue_str;
        lower = lower > fCombatCoverMinimumActiveRange_uValue_str ? lower : fCombatCoverMinimumActiveRange_uValue_str;
        lower = lower < upper ? lower : upper;
        range->x = lower;
    }
}
}   // namespace ns_CombatAIFormulas_CalcActiveCoverRanges

// @f4 0x14123cea0
namespace ns_CombatAIFormulas_CalcCoverBlindFireChance {
// Computes a value from CombatAIFormulas_CalcDefensiveMultOffset, reshapes it with CombatAIFormulas_Interpolate_float_float_float_float and three settings, and scales it down when
// the linked record's timestamp (+0x328 -> +0x48 -> +0x5c) is more recent than a settings window. Real name unknown.

extern float fCombatCoverBlindFireChanceMin_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceMid_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceMax_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceBonusLastAttackedTime_uValue_str;   // recent window
extern float fCombatCoverBlindFireChanceBonusMult_uValue_str;   // recent multiplier
extern float AITimer_fTimer;   // current game time

struct TimeStamp
{
    float time;
};

struct TimedRecord
{
    char unk00[0x5c];
    TimeStamp stamp;      // 5c
};

struct TimedLink
{
    char unk00[0x48];
    TimedRecord* record;  // 48
};

float CombatAIFormulas_Interpolate_float_float_float_float(float value, float a, float b, float c);

struct Scored
{
    float CombatAIFormulas_CalcDefensiveMultOffset();
    float CombatAIFormulas_CalcCoverBlindFireChance();

    char unk000[0x328];
    TimedLink* link;      // 328
};

float Scored::CombatAIFormulas_CalcCoverBlindFireChance()
{
    float result = CombatAIFormulas_Interpolate_float_float_float_float(CombatAIFormulas_CalcDefensiveMultOffset(), fCombatCoverBlindFireChanceMin_uValue_str, fCombatCoverBlindFireChanceMid_uValue_str, fCombatCoverBlindFireChanceMax_uValue_str);
    if (link) {
        TimeStamp stamp = link->record->stamp;
        if (AITimer_fTimer - stamp.time < fCombatCoverBlindFireChanceBonusLastAttackedTime_uValue_str)
            result *= fCombatCoverBlindFireChanceBonusMult_uValue_str;
    }
    return result;
}
}   // namespace ns_CombatAIFormulas_CalcCoverBlindFireChance
