// Functions of shared/formcomponents/TESWeightForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/TESWeightForm.h"
#include "ENUM_FORM_ID.h"

// @f4 0x14016a290  shared/formcomponents/TESWeightForm.cpp:103
extern "C" {
extern unsigned __int64 pPlayer_2;

char MenuGameSettings_IsStimpak(__int64);  // MenuGameSettings::IsStimpak
char MenuGameSettings_IsRepairKit(__int64);  // MenuGameSettings::IsRepairKit
int  PlayerCharacter_GetDifficultyLevel(__int64);  // PlayerCharacter::GetDifficultyLevel
}

struct TBO_InstanceData  // src: PDB 1.10.155
{
    const void* vtable;
};

struct TESForm  // src: PDB 1.10.155
{
    void* vtable;                    // 0x00 BaseFormComponent
    float sourceWeight;              // 0x08 SourceFiles.pArray
    unsigned int sourcePad;          // 0x0c
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a
};

struct FloatField
{
    float value;
};


float TESWeightForm::GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apData) // src: PC_PDB_2019 0x14016a290
{
    typedef float (*GetWeightProc)(const TBO_InstanceData*);

    float fweight = -1.0f;
    if (apData != nullptr)
    {
        fweight = ((GetWeightProc)((const void**)apData->vtable)[13])(apData);
        if (fweight != -1.0f)
            goto done;
    }
    else
    {
        fweight = -1.0f;
    }

    if (apForm == nullptr)
        goto done;

    const TESForm* sub = nullptr;

    switch (apForm->cFormType)
    {
    case NOTE_ID:
        fweight = ((const FloatField*)((const char*)apForm + 0x70))->value;
        break;
    case INGR_ID:
        sub = (const TESForm*)((const char*)apForm + 0x120);
        break;
    case ALCH_ID:
        if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) != 6 &&
            (MenuGameSettings_IsStimpak((__int64)apForm) || MenuGameSettings_IsRepairKit((__int64)apForm)))
        {
            fweight = 0.0f;
            break;
        }
        sub = (const TESForm*)((const char*)apForm + 0x138);
        break;
    case WEAP_ID:
        fweight = ((const FloatField*)((const char*)apForm + 0x284))->value;
        break;
    case ARMO_ID:
        fweight = ((const FloatField*)((const char*)apForm + 0x290))->value;
        break;
    case SCRL_ID:
        sub = (const TESForm*)((const char*)apForm + 0x198);
        break;
    case BOOK_ID:
    case MISC_ID:
    case KEYM_ID:
    case SLGM_ID:
        sub = (const TESForm*)((const char*)apForm + 0xd8);
        break;
    case CONT_ID:
    case LIGH_ID:
        sub = (const TESForm*)((const char*)apForm + 0xd0);
        break;
    case AMMO_ID:
        if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) != 6)
        {
            fweight = 0.0f;
            break;
        }
        sub = (const TESForm*)((const char*)apForm + 0x150);
        break;
    }
    if (sub != nullptr)
        fweight = sub->sourceWeight;
done:
    return fweight;
}
