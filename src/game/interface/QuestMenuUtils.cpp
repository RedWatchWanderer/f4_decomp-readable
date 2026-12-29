// Functions of game/interface/QuestMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x140c4b790
namespace ns_QuestMenuUtils_lambda_e73b3edf_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// QuestMenuUtils_lambda_e73b3edf_operator_call: notify the optional object, then report success.
int QuestMenuUtils_lambda_e73b3edf_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_QuestMenuUtils_lambda_e73b3edf_operator_call

// @f4 0x140c4b7c0
namespace ns_QuestMenuUtils_lambda_e73b3edf_helper_func_cdecl {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t QuestMenuUtils_lambda_e73b3edf_helper_func_cdecl(char* apAlias)
{
    if (apAlias != 0) {
        char* value1 = *reinterpret_cast<char**>(apAlias);
        (*reinterpret_cast<void (***)(char*)>(apAlias))[6](apAlias);
    }
    return 1;
}
}   // namespace ns_QuestMenuUtils_lambda_e73b3edf_helper_func_cdecl

// @f4 0x140c4b7f0
namespace ns_QuestMenuUtils_SetDisplayingMiscObjectives {
// Does nothing (an empty override or callback).
void QuestMenuUtils_SetDisplayingMiscObjectives()
{
}
}   // namespace ns_QuestMenuUtils_SetDisplayingMiscObjectives

// @f4 0x140c4b800
namespace ns_QuestMenuUtils_IsValidForJournal {
struct RaceData {
    uint8_t unk00[0xf7];
    uint8_t type;
};

struct ActorData {
    void* unk00;
    RaceData* race;
};

struct StateCheck {
    bool QuestMenuUtils_IsValidForJournal();

    ActorData* actor;
    uint32_t unk08;
    uint32_t state;
};

// True for the odd states the actor's race allows.
bool StateCheck::QuestMenuUtils_IsValidForJournal() {
    uint32_t current = state;
    if ((current == 1 || current == 3 || current == 5 || current == 7) && current != 7) {
        if (actor->race->type == 6 && current - 2 <= 3) {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_QuestMenuUtils_IsValidForJournal

// @f4 0x140c4b840
namespace ns_QuestMenuUtils_ToggleQuestActiveStatus {
typedef int QUEST_TYPE;

struct TESQuest {
    char pad_0000[0x50];
    unsigned int instanceId;   // +0x50
    char pad_0054[0xf4 - 0x54];
    unsigned short flags;      // +0xf4
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsCompleted() const { return (flags >> 1) & 1; }
};

bool TESQuest_GetActive(TESQuest* quest);                  // TESQuest::GetActive
void TESQuest_SetActive(TESQuest* quest, bool active);     // TESQuest::SetActive
TESQuest* PipboyQuestData_GetQuestFromInfo(unsigned int questId);        // PipboyQuestData::GetQuestFromInfo

class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType);
};

// src: PC_PDB_2019 0x140c4b840
void QuestMenuUtils::ToggleQuestActiveStatus(unsigned int auiQuestId, unsigned int auiInstanceId, QUEST_TYPE aeQuestType)
{
    TESQuest* quest = PipboyQuestData_GetQuestFromInfo(auiQuestId);
    if (quest && quest->instanceId == auiInstanceId && quest->IsEnabled() && !quest->IsCompleted()) {
        TESQuest_SetActive(quest, !TESQuest_GetActive(quest));
    }
}
}   // namespace ns_QuestMenuUtils_ToggleQuestActiveStatus
