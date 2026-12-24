#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BGSConstructibleObject;
struct ConditionCheckParams;
class ExtraDataList;
class TESBoundObject;
class TESCondition;
class TESForm;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
void lambda_6541e57d_operator_call(int64_t *a1,uint8_t *a2);
namespace BGSMod {
namespace Attachment {
class Mod {
public:
    bool CanBeUsedOnForm(::TESForm *, ::ExtraDataList const &) const;
    static unsigned char CalculateRankForPlayerMadeMod(::TESBoundObject const &, ::BGSMod::Attachment::Mod const &);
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
extern int64_t BuildABot_pCurrentModNode;
extern uint8_t * pPlayer_2;
extern uint64_t nsUIUtils_pModdedObject;
extern uint64_t nsUIUtils_pModdedInstanceData;

inline uint8_t *GetExtra(uint8_t *r) { return *(uint8_t **)(r + 0x100); }

uint8_t ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

uint32_t BSTArray_Add_BGSConstructibleObject_BGSMod_Attachment_Mod_u_char_u_char(uint8_t *, uint8_t *, uint8_t *, uint8_t, uint8_t);

void lambda_6541e57d_operator_call(int64_t *a1,uint8_t *a2)
{
    bool v1;
    uint8_t v2;
    uint8_t *v3;
    int64_t *v4;
    uint8_t *v5;
    uint32_t home_10 [2];
    uint8_t sf8[112];
    uint8_t s88[112];

    if (a2 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(::BGSConstructibleObject::FindRecipe((::TESForm const *)(a2))));
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)*a1 + 0x218)))(*a1);
        ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm(sf8,pPlayer_2,pPlayer_2,(uint8_t *)0x0);
        v1 = ((::TESCondition *)((uint8_t *)(v3 + 0x58)))->IsTrueForAllButFunction(*(::ConditionCheckParams *)(sf8), 0x11c0);
        if (v1) {
            ::BSCRC32::GenerateCRC(*(unsigned int *)(home_10), (uint64_t)a2, 0);
            if (((BuildABot_SelectionDirectionalExcludedMods_pTable != 0) && (v4 = (int64_t *)((uint64_t)(BuildABot_SelectionDirectionalExcludedMods_uiSize - 1U & home_10[0]) * 0x10 + BuildABot_SelectionDirectionalExcludedMods_pTable), v4 != (int64_t *)0x0)) && (v4[1] != 0)) {
                do {
                    if ((uint8_t *)*v4 == a2) goto LAB_140baeb5e;
                    v4 = (int64_t *)v4[1];
                } while ((v4 != (int64_t *)0x0) && (v4 != (int64_t *)BuildABot_SelectionDirectionalExcludedMods_pTerminator));
            }
            v1 = true;
        }
        else {
LAB_140baeb5e:
            v1 = false;
        }
        ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm (s88,*(uint8_t **)a1[1],*(uint8_t **)a1[1],(uint8_t *)0x0);
        if ((v1) && (v1 = ((::TESCondition *)((uint8_t *)(v3 + 0x58)))->IsTrueForAllButFunction(*(::ConditionCheckParams *)(s88), 0x11c0), v1)) {
            v1 = true;
        }
        else {
            v1 = false;
        }
        nsUIUtils_pModdedObject = 0;
        nsUIUtils_pModdedInstanceData = 0;
        if ((((v1) || ((*(uint8_t **)a1[2] != (uint8_t *)0x0 && (*(uint8_t **)a1[2] == a2)))) && (v5 = ((uint8_t *)(::BGSConstructibleObject::FindRecipe((::TESForm const *)(a2)))), v5 != (uint8_t *)0x0)) && (v1 = ((::BGSMod::Attachment::Mod *)((uint8_t *)a2))->CanBeUsedOnForm((::TESForm *)(*(uint8_t **)a1[3]), *(::ExtraDataList const *)(GetExtra(*(uint8_t **)a1[1]))), v1)) {
            if (!((v3 == (uint8_t *)0x0) || (*(int64_t *)(v3 + 0x50) == 0))) {
                v2 = ::BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*(::TESBoundObject const *)(*(uint8_t **)a1[3]), *(::BGSMod::Attachment::Mod const *)((uint8_t *)a2));
                do {
                    BSTArray_Add_BGSConstructibleObject_BGSMod_Attachment_Mod_u_char_u_char ((uint8_t *)(*a1 + 0x2d0),v3,(uint8_t *)a2,'\x01', *(uint8_t *)(BuildABot_pCurrentModNode + 0x4c));
                    v2 = v2 + 0xff;
                } while (v2 != '\0');
            }
            else {
                BSTArray_Add_BGSConstructibleObject_BGSMod_Attachment_Mod_u_char_u_char ((uint8_t *)(*a1 + 0x2d0),v3,(uint8_t *)a2,'\x01',*(uint8_t *)(BuildABot_pCurrentModNode + 0x4c)) ;
            }
        }
    }
    return;
}
