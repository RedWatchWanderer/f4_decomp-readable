// Functions of game/interface/hud/HUDTargetHealthModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140adc170
namespace ns_lambda_41816e3c_operator_call {
struct Closure
{
    float operator()() const;
};

struct CachedPercentFloat
{
    float value;
    uint8_t initialized;
    uint8_t pad05[3];
    Closure evaluator;

    float Get()
    {
        if (!initialized)
        {
            value = evaluator();
            if (!initialized)
                initialized = 1;
        }
        return value;
    }
};

// src: PC_PDB_2019 0x140adc170 (<lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator())
struct ClampedPercentLambda
{
    CachedPercentFloat* cachedValue;

    float operator()() const;
};

// src: PC_PDB_2019 0x140adc170
float ClampedPercentLambda::operator()() const
{
    if (0.0f == cachedValue->Get())
        return 0.0f;
    float result = cachedValue->Get() * 100.0f;
    if (result > 100.0f)
        return 100.0f;
    return result >= 1.0f ? result : 1.0f;
}
}   // namespace ns_lambda_41816e3c_operator_call

// @f4 0x140adfe90
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_SetValueIfDifferent {
// BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent
// src: PC_PDB_2019 0x140adfe90
// Original unit: Game/Interface/HUD/HUDTargetHealthModel.cpp (HUDTargetHealthModel.obj)

// ---------------------------------------------------------------------------
// Support types.  None of these live in the shared include/ headers yet, so they are
// declared here with the layouts the 2019-10-20 PC development build reports.
// ---------------------------------------------------------------------------

// A reference-counted, interned string handle.  src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString {
public:
    // Two handles compare by their interned pointer, not by the characters they spell.
    bool operator==(const BSFixedString& arOther) const { return m_psz == arOther.m_psz; }

    const char* m_psz;
};

// The payload the enemy health bar displays.  src: PC_PDB_2019 (struct HUDEnemyHealthDisplayData, 24 bytes)
struct HUDEnemyHealthDisplayData {
    // Field-by-field equality, in the order the engine weighs them: the warning colour
    // decides the bar's look, the two health values drive its fill, and the three
    // icons sit on top of it.
    int operator==(const HUDEnemyHealthDisplayData& arOther) const
    {
        return UseHUDWarningColor == arOther.UseHUDWarningColor &&
               BackgroundHealth == arOther.BackgroundHealth &&
               EnemyHealth == arOther.EnemyHealth &&
               TargetName == arOther.TargetName &&
               ShowLegendaryIcon == arOther.ShowLegendaryIcon &&
               ShowSkullIcon == arOther.ShowSkullIcon;
    }

    BSFixedString TargetName;
    float EnemyHealth;
    float BackgroundHealth;
    bool UseHUDWarningColor;
    bool ShowLegendaryIcon;
    bool ShowSkullIcon;
};

// A value that may or may not be present.  src: PC_PDB_2019 (class BSTOptional<T>, 32 bytes:
// the aligned value storage at +0, the presence flag at +24)
template <class T>
class BSTOptional {
public:
    void SetValue(const T& arValue);  // 0x140a2dc30

    bool SetValueIfDifferent(const T& arValue);

    T value;
    bool hasValue;
};

// ---------------------------------------------------------------------------

// Publish the payload only when it actually changed, so the HUD is not rebuilt on every
// frame that reports the same enemy.  Returns whether a new value was stored.
bool BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent(const HUDEnemyHealthDisplayData& arValue)
{
    // An absent value never matches, so the first report always publishes.
    const int nSame = hasValue && (value == arValue);
    const unsigned char cSame = static_cast<unsigned char>(nSame);
    const bool bDifferent = (cSame == 0);
    if (bDifferent) {
        SetValue(arValue);
    }
    return bDifferent;
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_SetValueIfDifferent

// @f4 0x140adff50
namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_SetValueIfDifferent {
struct Data_adff50 {
    uint64_t q00;
    float f08;
    float f0c;
    uint8_t b10;
    uint8_t b11;
    uint8_t b12;
    uint8_t unk13[5];
    uint8_t b18;
    uint8_t unk19[7];

    bool Equals(const Data_adff50* rhs) const {
        return b18 &&
               b10 == rhs->b10 &&
               f0c == rhs->f0c &&
               f08 == rhs->f08 &&
               q00 == rhs->q00 &&
               b11 == rhs->b11 &&
               b12 == rhs->b12;
    }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0x8];
    Data_adff50 opt8;
    BSSpinLock lock28;

    bool TargetFunc(const Data_adff50* rhs);
};

extern "C" void BSTOptional_HUDEnemyHealthDisplayData_SetValue(Data_adff50*, const Data_adff50*);
extern "C" void BSTValueEventSource_HUDEnemyHealthDisplayEvent_BroadcastEvent(void*);

bool Obj::TargetFunc(const Data_adff50* rhs) {
    LockGuard guard(&lock28);
    bool diff = !opt8.Equals(rhs);
    if (diff) {
        BSTOptional_HUDEnemyHealthDisplayData_SetValue(&opt8, rhs);
        BSTValueEventSource_HUDEnemyHealthDisplayEvent_BroadcastEvent(this);
    }
    return diff;
}
}   // namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_SetValueIfDifferent
