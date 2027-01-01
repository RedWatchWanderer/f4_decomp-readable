// Functions of game/interface/QuestMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "types/QuestMenuUtils.h"
#include "enums/BSContainer.h"

// @f4 0x140c4b790  shared/tesforms/character/BGSBaseAlias.h:166
struct BGSBaseAlias {
    virtual void Slot0() = 0;
    virtual void Load() = 0;
    virtual void InitItem() = 0;
    virtual void QType() = 0;
    virtual void QExternalQuest() = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() = 0;
};

// QuestMenuUtils_lambda_e73b3edf_operator_call: notify the optional object, then report success.
int QuestMenuUtils_lambda_e73b3edf_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias) apAlias->UpdateFromExternalAlias();
    return BSContainer::Continue;
}

// @f4 0x140c4b7c0  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t QuestMenuUtils_lambda_e73b3edf_helper_func_cdecl(char* apAlias)
{
    if (apAlias != 0) {
        reinterpret_cast<BGSBaseAlias*>(apAlias)->UpdateFromExternalAlias();
    }
    return BSContainer::Continue;
}

// @f4 0x140c4b7f0  game/interface/QuestMenuUtils.cpp:21
// Does nothing (an empty override or callback).
void QuestMenuUtils_SetDisplayingMiscObjectives(bool)
{
}

// @f4 0x140c4b800  game/interface/QuestMenuUtils.cpp:32
struct RaceData {
    uint8_t unk00[0xf7];
    uint8_t data_ucQuestType;
};

struct BGSQuestObjective {
    void* strDisplayText;
    RaceData* pOwnerQuest;
};

struct BGSInstancedQuestObjective {
    bool QuestMenuUtils_IsValidForJournal();

    BGSQuestObjective* pObjective;
    uint32_t uiInstanceID;
    uint32_t eInstanceState;
};

// True for the odd states the actor's race allows.
bool BGSInstancedQuestObjective::QuestMenuUtils_IsValidForJournal() {
    uint32_t current = eInstanceState;
    if ((current == 1 || current == 3 || current == 5 || current == 7) && current != 7) {
        if (pObjective->pOwnerQuest->data_ucQuestType == 6 && current - 2 <= 3) {
            return false;
        }
        return true;
    }
    return false;
}

// @f4 0x140c4b840  game/interface/QuestMenuUtils.cpp:41
typedef int QUEST_TYPE;

struct TESQuest {
    char pad_0000[0x50];
    unsigned int uiCurrentInstanceID;   // +0x50
    char pad_0054[0xf4 - 0x54];
    unsigned short data_usFlags;      // +0xf4
    bool IsEnabled() const { return (data_usFlags & 1) != 0; }
    bool IsCompleted() const { return (data_usFlags >> 1) & 1; }
};

bool TESQuest_GetActive(TESQuest* quest);                  // TESQuest::GetActive
void TESQuest_SetActive(TESQuest* quest, bool active);     // TESQuest::SetActive
TESQuest* PipboyQuestData_GetQuestFromInfo(unsigned int questId);        // PipboyQuestData::GetQuestFromInfo


// src: PC_PDB_2019 0x140c4b840
void QuestMenuUtils::ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType)
{
    TESQuest* pquest = PipboyQuestData_GetQuestFromInfo(auiQuestId);
    if (pquest && pquest->uiCurrentInstanceID == auiInstanceId && pquest->IsEnabled() && !pquest->IsCompleted()) {
        TESQuest_SetActive(pquest, !TESQuest_GetActive(pquest));
    }
}
