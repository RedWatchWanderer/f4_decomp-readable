#include "f4_common.h"
#include "Actor.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowMinimumRange;

struct CombatInventory
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint32_t fActorCollisionExtents;
    float fEffectiveDistanceMin;   // 0x1c4
    uint32_t fEffectiveDistanceMax;
    float fMaximumOffensiveRange;   // 0x1cc
};

class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    CombatInventory* ranges;   // 0x50
};

bool IsActorAdvancing(Actor* attacker)
{
    const CombatInventory* const ranges = attacker->pCombatController->ranges;
    const float minimumRange = fCombatRangedGrenadeThrowMinimumRange.Float();
    const float range = ranges->fMaximumOffensiveRange > minimumRange ? ranges->fMaximumOffensiveRange : minimumRange;
    return !(range >= ranges->fEffectiveDistanceMin);
}
