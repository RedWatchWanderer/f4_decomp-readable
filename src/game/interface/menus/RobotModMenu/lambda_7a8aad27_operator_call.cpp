#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BGSConstructibleObject;
struct ConditionCheckParams;
class ExtraDataList;
class TESCondition;
class TESForm;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
void lambda_7a8aad27_operator_call(uint64_t *a1,uint8_t *a2);
namespace BGSMod {
namespace Attachment {
class Mod {
public:
    bool CanBeUsedOnForm(::TESForm *, ::ExtraDataList const &) const;
};
}
}
class BGSConstructibleObject {
public:
    static ::BGSConstructibleObject * FindRecipe(::TESForm const *);
};
class TESCondition {
public:
    bool IsTrueForAllButFunction(::ConditionCheckParams &, unsigned int) const;
};

extern int BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern uint8_t * BuildABot_SelectionDirectionalExcludedMods_pTerminator;
extern int64_t BuildABot_SelectionDirectionalExcludedMods_pTable;
extern uint8_t * pPlayer_2;
extern uint64_t nsUIUtils_pModdedObject;
extern uint64_t nsUIUtils_pModdedInstanceData;

uint8_t ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void lambda_7a8aad27_operator_call(uint64_t *a1,uint8_t *a2)
{
    uint8_t *v1;
    bool v2;
    uint8_t *v3;
    int64_t *v4;
    uint8_t *v5;
    uint32_t home_10 [2];
    uint8_t se8[112];
    uint8_t s78[112];

    if (a2 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(::BGSConstructibleObject::FindRecipe((::TESForm const *)(a2))));
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)*a1 + 0x218)))(*a1);
        ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm(se8,pPlayer_2,pPlayer_2,(uint8_t *)0x0);
        v2 = ((::TESCondition *)((uint8_t *)(v3 + 0x58)))->IsTrueForAllButFunction(*(::ConditionCheckParams *)(se8), 0x11c0);
        if (v2) {
            ::BSCRC32::GenerateCRC(*(unsigned int *)(home_10), (uint64_t)a2, 0);
            if (((BuildABot_SelectionDirectionalExcludedMods_pTable != 0) && (v4 = (int64_t *)((uint64_t)(BuildABot_SelectionDirectionalExcludedMods_uiSize - 1U & home_10[0]) * 0x10 + BuildABot_SelectionDirectionalExcludedMods_pTable), v4 != (int64_t *)0x0)) && (v4[1] != 0)) {
                do {
                    if ((uint8_t *)*v4 == a2) goto LAB_140bae71f;
                    v4 = (int64_t *)v4[1];
                } while ((v4 != (int64_t *)0x0) && (v4 != (int64_t *)BuildABot_SelectionDirectionalExcludedMods_pTerminator));
            }
            v2 = true;
        }
        else {
LAB_140bae71f:
            v2 = false;
        }
        ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm (s78,*(uint8_t **)a1[1],*(uint8_t **)a1[1],(uint8_t *)0x0);
        if ((v2) && (v2 = ((::TESCondition *)((uint8_t *)(v3 + 0x58)))->IsTrueForAllButFunction(*(::ConditionCheckParams *)(s78), 0x11c0), v2)) {
            v2 = true;
        }
        else {
            v2 = false;
        }
        nsUIUtils_pModdedObject = 0;
        nsUIUtils_pModdedInstanceData = 0;
        if (((v2) || ((*(uint8_t **)a1[2] != (uint8_t *)0x0 && (*(uint8_t **)a1[2] == a2)))) && (v3 = ((uint8_t *)(::BGSConstructibleObject::FindRecipe((::TESForm const *)(a2)))), v3 != (uint8_t *)0x0)) {
            v1 = *(uint8_t **)(*(int64_t *)a1[1] + 0x100);
            v5 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)*a1 + 0xf0)))(*a1);
            v2 = ((::BGSMod::Attachment::Mod *)((uint8_t *)a2))->CanBeUsedOnForm((::TESForm *)(v5), *(::ExtraDataList const *)(v1));
            if (v2) {
                *(uint8_t *)a1[3] = 1;
            }
        }
    }
    return;
}
