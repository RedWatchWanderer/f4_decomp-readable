// Functions of game/script/bindings/BGSTESQuestBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include <utility>
#include <cstdint>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"
#include "shared/BSScriptStackFrame.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PapyrusVariable.h"
#include "shared/Sink.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "enums/QUEST_OBJECTIVE_STATE.h"
#include "BSScript_ErrorLogger.h"
#include "enums/BSScript_TypeInfo_RawType.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x141448cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESQuestBindings_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESQuestBindings_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_BGSTESQuestBindings_lambda_3917b636_operator_call

// @f4 0x141448d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESQuestBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESQuestBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTESQuestBindings_lambda_4b841932_operator_call

// @f4 0x141448d50  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSTESQuestBindings_lambda_3aa5d32d_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x141448d80  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSTESQuestBindings_lambda_3aa5d32d_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x141448db0  game/script/bindings/BGSTESQuestBindings.cpp:31
namespace ns_GameScript_mem_Quest_CompleteQuest {
struct TESQuest;

struct TESQuest
{
	char pad00[0x14];
	unsigned int iFormID;
};

void TESQuest_SetCompleted(TESQuest*, unsigned char);
unsigned int GameScript_GetQuestFormIDToTrack(unsigned __int64);
void GameScript_LogFormError_TESForm(TESQuest*, void*, unsigned __int64, unsigned int, unsigned int);

void GameScript_mem_Quest_CompleteQuest(unsigned __int64 apVM, unsigned int auiStackID, TESQuest* apSelf)
{
	TESQuest_SetCompleted(apSelf, 1);
	unsigned int u142 = apSelf->iFormID;
	unsigned int questFormIDToTrack = GameScript_GetQuestFormIDToTrack(apVM);
	if ((unsigned int)questFormIDToTrack == u142)
	{
	GameScript_LogFormError_TESForm(apSelf, "Quest completed", apVM, (unsigned int)auiStackID, BSScript::ErrorLogger::ERR_INFO);
	}
}
}   // namespace ns_GameScript_mem_Quest_CompleteQuest

// @f4 0x141448e20  game/script/bindings/BGSTESQuestBindings.cpp:52
namespace ns_GameScript_mem_Quest_HasObjective {
void* TESQuest_GetObjective(void* object, unsigned int index);

// src: reasoned; true when TESQuest_GetObjective finds something for the last two arguments. Name unknown.
bool GameScript_mem_Quest_HasObjective(void* apVM, void* auiStackID, void* apSelf, unsigned int arg1)
{
    return TESQuest_GetObjective(apSelf, arg1) != 0;
}
}   // namespace ns_GameScript_mem_Quest_HasObjective

// @f4 0x141448e40  game/script/bindings/BGSTESQuestBindings.cpp:65
namespace ns_GameScript_mem_Quest_IsStageDone {
// src: PC_PDB_2019 0x141448e40
// GameScript::`anonymous namespace'::mem_Quest_IsStageDone (Game/Script/Bindings/BGSTESQuestBindings.cpp): the
// Papyrus Quest.IsStageDone native; stage indices past 16 bits are reported as an error.

// src: PC_PDB_2019 (TESQuest, reduced)
class TESQuest : public TESForm
{
public:
    bool IsStageDone(unsigned short ausStage);
};

namespace BSScript
{
    class IVirtualMachine;

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity);
}

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace GameScript
{
    namespace
    {
        bool mem_Quest_IsStageDone(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf,
                                   unsigned int arg1)
        {
            if (arg1 <= 0xffff)
                return apSelf->IsStageDone((unsigned short)arg1);

            char serrorBuffer[260];
            FormatTextBuffer(serrorBuffer, sizeof(serrorBuffer), "stage index %u is out of range", arg1);
            LogFormError(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
            return false;
        }
    }
}
}   // namespace ns_GameScript_mem_Quest_IsStageDone

// @f4 0x141448ec0  game/script/bindings/BGSTESQuestBindings.cpp:85
namespace ns_GameScript_mem_Quest_IsObjectiveCompleted {
// Engine text formatter, bound to the symbol in the executable.
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

struct QuestObjective
{
    uint64_t strDisplayText;
    uint64_t pOwnerQuest;
    uint64_t pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    uint8_t bInitialized;
    uint8_t cState; // 0x1F
};

extern QuestObjective* TESQuest_GetObjective(void* context, unsigned int objectiveId);
extern void GameScript_LogFormError_TESForm(void* context, const char* message, void* source, unsigned int objectiveId, int severity);

// Returns whether a quest objective is in a valid reporting state; an unknown id is logged instead.
// src: reasoned name from the format string "unknown quest objective %u" in the executable.
bool IsQuestObjectiveStateValid(void* apVM, unsigned int auiStackID, void* apSelf, unsigned int arg1)
{
    QuestObjective* pobjective = TESQuest_GetObjective(apSelf, arg1);
    if (pobjective)
    {
        switch (pobjective->cState)
        {
        case 2:
        case 3:
            return true;
        default:
            return false;
        }
    }

    char serrorBuffer[0x104];
    FormatTextBuffer(serrorBuffer, sizeof(serrorBuffer), "unknown quest objective %u", arg1);
    GameScript_LogFormError_TESForm(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}
}   // namespace ns_GameScript_mem_Quest_IsObjectiveCompleted

// @f4 0x141448f60  game/script/bindings/BGSTESQuestBindings.cpp:106
namespace ns_GameScript_mem_Quest_IsObjectiveDisplayed {
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

struct Objective { char pad[0x1f]; uint8_t cState; };

Objective* TESQuest_GetObjective(void* quest, uint32_t id);
void GameScript_LogFormError_TESForm(void* quest, const char* text, void* owner, uint32_t arg, int level);

bool GameScript_mem_Quest_IsObjectiveDisplayed(void* apVM, uint32_t auiStackID, void* apSelf, uint32_t arg1)
{
    Objective* pobjective = TESQuest_GetObjective(apSelf, arg1);
    if (pobjective)
    {
        uint8_t t = pobjective->cState;
        if (((uint8_t)(t - 1) & 0xf9) == 0 && t != 7)
            return true;
    }
    else
    {
        char serrorBuffer[260];
        BSsprintf_char_uint64(serrorBuffer, sizeof(serrorBuffer), "unknown quest objective %u", arg1);
        GameScript_LogFormError_TESForm(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return false;
}
}   // namespace ns_GameScript_mem_Quest_IsObjectiveDisplayed

// @f4 0x141449000  game/script/bindings/BGSTESQuestBindings.cpp:127
namespace ns_GameScript_mem_Quest_IsObjectiveFailed {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct BGSQuestObjective {
    uint8_t unk00[0x1f];
    uint8_t cState;
};

class TESQuest;
BGSQuestObjective* TESQuest_GetObjective(TESQuest* quest, uint32_t index);
void GameScript_LogFormError_TESForm(TESQuest* quest, const char* message, void* context, uint32_t stackID, uint32_t severity);

struct QuestFunctions {
    bool GameScript_mem_Quest_IsObjectiveFailed(uint32_t stackID, TESQuest* quest, uint32_t index);
};

// Returns whether the objective is completed or failed; logs unknown objectives.
bool QuestFunctions::GameScript_mem_Quest_IsObjectiveFailed(uint32_t auiStackID, TESQuest* apSelf, uint32_t arg1) {
    BGSQuestObjective* pobjective = TESQuest_GetObjective(apSelf, arg1);
    if (pobjective) {
        bool bretVal = pobjective->cState == 4 || pobjective->cState == 5;
        return bretVal;
    }
    char serrorBuffer[0x104];
    FormatTextBuffer(serrorBuffer, sizeof(serrorBuffer), "unknown quest objective %u", arg1);
    GameScript_LogFormError_TESForm(apSelf, serrorBuffer, this, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}
}   // namespace ns_GameScript_mem_Quest_IsObjectiveFailed

// @f4 0x1414490a0  game/script/bindings/BGSTESQuestBindings.cpp:146
namespace ns_GameScript_mem_Quest_Reset {
// GameScript::`anonymous namespace'::mem_Quest_Reset
// src: PC_PDB_2019 0x1414490a0
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger { enum Severity { kInfo = 0, kWarning, kError }; }
}

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};

class TESQuest : public TESForm
{
public:
    char pad18[0xdc];
    volatile unsigned char ucFlags; // +0xf4
    void ResetQuest();
    bool IsRunning() const { unsigned char f = ucFlags; return f & 1; }
    bool StartsEnabled() const { unsigned char f = ucFlags >> 4; return f & 1; }
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);
    void BeginShutDownQuest(TESQuest* apQuest);
};
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller; // BGSStoryTeller::pinstanceS

namespace GameScript {
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
void GameScript_mem_Quest_Reset(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf)
{
    apSelf->ResetQuest();
    bool bStartEnabled = apSelf->StartsEnabled();
    if (apSelf->IsRunning() != bStartEnabled)
    {
        if (bStartEnabled)
            BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->BeginStartUpQuest(apSelf);
        else
            BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->BeginShutDownQuest(apSelf);
    }
    unsigned int uiFormID = apSelf->formID;
    if (GetQuestFormIDToTrack(*apVM) == uiFormID)
        LogFormError(apSelf, "Quest reset", apVM, auiStackID, BSScript::ErrorLogger::kInfo);
}
}
}

void (*keep)(BSScript::IVirtualMachine*, unsigned int, TESQuest*) = &GameScript::GameScript_mem_Quest_Reset;
}   // namespace ns_GameScript_mem_Quest_Reset

// @f4 0x141449150  game/script/bindings/BGSTESQuestBindings.cpp:176
namespace ns_GameScript_mem_Quest_SetObjectiveCompleted {
namespace BSScript
{
class IVirtualMachine;
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
}
} // namespace BSScript


enum QUEST_OBJECTIVE_STATE
{
    QUEST_OBJECTIVE_DORMANT,
    QUEST_OBJECTIVE_DISPLAYED,
    QUEST_OBJECTIVE_COMPLETED,
    QUEST_OBJECTIVE_COMPLETED_DISPLAYED,
    QUEST_OBJECTIVE_FAILED,
    QUEST_OBJECTIVE_FAILED_DISPLAYED
};

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    bool IsCompleted() const { return cState == QUEST_OBJECTIVE_COMPLETED || cState == QUEST_OBJECTIVE_COMPLETED_DISPLAYED; }
    bool IsFailed() const { return cState == QUEST_OBJECTIVE_FAILED || cState == QUEST_OBJECTIVE_FAILED_DISPLAYED; }
    bool IsCompletedOrFailed() const { return IsCompleted() || IsFailed(); }
    bool IsDisplayed() const { return cState == QUEST_OBJECTIVE_DISPLAYED || cState == QUEST_OBJECTIVE_COMPLETED_DISPLAYED || cState == QUEST_OBJECTIVE_FAILED_DISPLAYED; }
    void SetState(QUEST_OBJECTIVE_STATE aeState);

    char pad00[0x1f];
    unsigned char cState;
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    BGSQuestObjective* GetObjective(unsigned int auiIndex);
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449150
void mem_Quest_SetObjectiveCompleted(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf, unsigned int arg1, bool arg2)
{
    BGSQuestObjective* pobjective = apSelf->GetObjective(arg1);
    if (pobjective)
    {
        if (arg2)
        {
            if (!pobjective->IsCompletedOrFailed())
                pobjective->SetState(pobjective->IsDisplayed() ? QUEST_OBJECTIVE_COMPLETED_DISPLAYED : QUEST_OBJECTIVE_COMPLETED);
        }
        else
        {
            if (pobjective->IsCompletedOrFailed())
                pobjective->SetState(pobjective->IsDisplayed() ? QUEST_OBJECTIVE_DISPLAYED : QUEST_OBJECTIVE_DORMANT);
        }
        if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, 1024, "Objective %u %s", arg1, arg2 ? "completed" : "not completed");
            LogFormError(apSelf, sbuffer, apVM, auiStackID, BSScript::ErrorLogger::kInfo);
        }
    }
    else
    {
        char serrorBuffer[260];
        FormatTextBuffer(serrorBuffer, 260, "unknown quest objective %u", arg1);
        LogFormError(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_Quest_SetObjectiveCompleted

// @f4 0x1414492b0  game/script/bindings/BGSTESQuestBindings.cpp:222
namespace ns_GameScript_mem_Quest_SetObjectiveDisplayed {
// src: PC_PDB_2019 0x1414492b0
struct BGSQuestObjective {
    uint64_t strDisplayText_StringData_pData; uint64_t pOwnerQuest; uint64_t pTargetsA;
    uint32_t uiNumTargets; uint16_t usIndex; uint8_t bInitialized; uint8_t cState;
};
struct IVirtualMachine;
struct TESQuest {
    uint64_t unk00; uint64_t SourceFiles; uint32_t iFormFlags; uint32_t iFormID;
    uint8_t uiNumTargets[0xf4 - 0x18];
    volatile uint8_t flagsF4;
};
extern "C" {
BGSQuestObjective* TESQuest_GetObjective(TESQuest* quest, uint32_t objectiveID);
void BGSQuestObjective_SetState(BGSQuestObjective* objective, uint32_t state);
uint32_t GameScript_GetQuestFormIDToTrack(const IVirtualMachine* vm);
void GameScript_LogFormError_TESForm(const TESQuest* form, const char* message, IVirtualMachine* vm, uint32_t stackID, uint32_t severity);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
}

void GameScript_mem_Quest_SetObjectiveDisplayed(IVirtualMachine* apVM, uint32_t auiStackID, TESQuest* apSelf, uint32_t arg1, bool arg2, bool arg3)
{
    BGSQuestObjective* pobjective = TESQuest_GetObjective(apSelf, arg1);
    if (pobjective) {
        uint8_t f = (uint8_t)(apSelf->flagsF4 >> (uint8_t)1);
        if ((uint8_t)(f & (uint8_t)1)) return;
        if (arg2) {
            uint8_t type = pobjective->cState;
            uint32_t adj = type - 1;
            if ((adj & 0xf9) != 0 || type == 7 || arg3)
                BGSQuestObjective_SetState(pobjective, QOS_DISPLAYED);

        } else {
            BGSQuestObjective_SetState(pobjective, QOS_DORMANT);
        }
        uint32_t expected = apSelf->iFormID;
        if (GameScript_GetQuestFormIDToTrack(apVM) != expected)
            return;
        char sbuffer[0x400];
        BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "Objective %u %s", arg1, arg2 ? "displayed" : "not displayed");
        GameScript_LogFormError_TESForm(apSelf, sbuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_INFO);
    } else {
        char serrorBuffer[0x104];
        BSsprintf_char_uint64(serrorBuffer, sizeof(serrorBuffer), "unknown quest objective %u", arg1);
        GameScript_LogFormError_TESForm(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}
}   // namespace ns_GameScript_mem_Quest_SetObjectiveDisplayed

// @f4 0x141449400  game/script/bindings/BGSTESQuestBindings.cpp:263
namespace ns_GameScript_mem_Quest_SetObjectiveFailed {
// src: PC_PDB_2019 0x141449400
struct BGSQuestObjective {
    uint64_t strDisplayText_StringData_pData; uint64_t pOwnerQuest; uint64_t pTargetsA;
    uint32_t uiNumTargets; uint16_t usIndex; uint8_t bInitialized; uint8_t cState;
};
struct IVirtualMachine;
struct TESQuest {
    uint64_t unk00; uint64_t SourceFiles; uint32_t iFormFlags; uint32_t iFormID;
    uint8_t uiNumTargets[0xf4 - 0x18];
    volatile uint8_t flagsF4;
};
extern "C" {
BGSQuestObjective* TESQuest_GetObjective(TESQuest* quest, uint32_t objectiveID);
void BGSQuestObjective_SetState(BGSQuestObjective* objective, uint32_t state);
uint32_t GameScript_GetQuestFormIDToTrack(const IVirtualMachine* vm);
void GameScript_LogFormError_TESForm(const TESQuest* form, const char* message, IVirtualMachine* vm, uint32_t stackID, uint32_t severity);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
}

void GameScript_mem_Quest_SetObjectiveFailed(IVirtualMachine* apVM, uint32_t auiStackID, TESQuest* apSelf, uint32_t arg1, bool arg2)
{
    BGSQuestObjective* pobjective = TESQuest_GetObjective(apSelf, arg1);
    if (pobjective) {
        uint8_t f = (uint8_t)(apSelf->flagsF4 >> (uint8_t)1);
        if ((uint8_t)(f & (uint8_t)1)) return;
        if (arg2) {
            uint8_t state = pobjective->cState;
            if (!((uint8_t)(state - 2) <= 3)) {
            bool one = (1 == state);
            if (one == false) one = (bool)(0);
            BGSQuestObjective_SetState(pobjective, one ? QOS_FAILED_DISPLAYED : QOS_FAILED);

            }
        } else {
            BGSQuestObjective_SetState(pobjective, QOS_DORMANT);
        }
        uint32_t expected = apSelf->iFormID;
        if (GameScript_GetQuestFormIDToTrack(apVM) != expected)
            return;
        char sbuffer[0x400];
        BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "Objective %u %s", arg1, arg2 ? "failed" : "not failed");
        GameScript_LogFormError_TESForm(apSelf, sbuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_INFO);
    } else {
        char serrorBuffer[0x104];
        BSsprintf_char_uint64(serrorBuffer, sizeof(serrorBuffer), "unknown quest objective %u", arg1);
        GameScript_LogFormError_TESForm(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}
}   // namespace ns_GameScript_mem_Quest_SetObjectiveFailed

// @f4 0x1414498e0  game/script/bindings/BGSTESQuestBindings.cpp:399
namespace ns_GameScript_mem_Quest_Stop {
// GameScript_mem_Quest_Stop: quest-stopped handler: stops the quest's running stage when flagged, and when
// the quest is the one this task waits for, finishes the task with "Quest stopped".

struct TESQuest
{
    void TESQuest_SetEnabled(bool a_unk);
    void GameScript_LogFormError_TESForm(const char* a_reason, struct QuestWaitTask* a_task, unsigned int a_stackID, int a_unk);

    unsigned char pad00[0x14];
    unsigned int iFormID;
    unsigned char pad18[0xdc];
    unsigned char flags;
};

struct QuestWaitTask
{
    void GameScript_mem_Quest_Stop(unsigned int a_stackID, TESQuest* a_quest);
    unsigned int GameScript_GetQuestFormIDToTrack();
};

void QuestWaitTask::GameScript_mem_Quest_Stop(unsigned int auiStackID, TESQuest* apSelf)
{
    if (apSelf->flags & 1) {
        apSelf->TESQuest_SetEnabled(false);
    }
    unsigned int questID = apSelf->iFormID;
    if (GameScript_GetQuestFormIDToTrack() == questID) {
        apSelf->GameScript_LogFormError_TESForm("Quest stopped", this, auiStackID, 0);
    }
}
}   // namespace ns_GameScript_mem_Quest_Stop

// @f4 0x141449960  game/script/bindings/BGSTESQuestBindings.cpp:418
struct Holder {
    Sink* pPtr;
};

// Reports entry 80 as "Quest".  src: STRING "Quest"
void GameScript_BindTESQuestTypeToScript(Holder* holder)
{
    holder->pPtr->RegisterObjectType(80, "Quest");
}

// @f4 0x141449980  game/script/bindings/BGSTESQuestBindings.cpp:425
namespace ns_GameScript_BindTESQuestToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct BSTTuple_BSFixedString_BSScript_TypeInfo
{
    const char* First;
    ScriptType Second;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    BSTTuple_BSFixedString_BSScript_TypeInfo* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_BindTESQuestToScript_mem_Quest_CompleteAllObjectives_Quest_CompleteAllObjectives();
extern const void* const BSScript_NativeFunction0_TESQuest_void_vftable[];
void GameScript_mem_Quest_CompleteQuest();
void GameScript_BindTESQuestToScript_mem_Quest_FailAllObjectives_Quest_FailAllObjectives();
void GameScript_BindTESQuestToScript_mem_Quest_GetAlias_Quest_GetAlias();
NativeFunction* BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_BindTESQuestToScript_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID();
extern const void* const BSScript_NativeFunction0_TESQuest_unsigned_int_vftable[];
void GameScript_mem_Quest_HasObjective();
extern const void* const BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable[];
void GameScript_BindTESQuestToScript_mem_Quest_IsActive_Quest_IsActive();
extern const void* const BSScript_NativeFunction0_TESQuest_bool_vftable[];
void GameScript_BindTESQuestToScript_mem_Quest_IsCompleted_Quest_IsCompleted();
void GameScript_mem_Quest_IsObjectiveCompleted();
void GameScript_mem_Quest_IsObjectiveDisplayed();
void GameScript_mem_Quest_IsObjectiveFailed();
void GameScript_BindTESQuestToScript_mem_Quest_IsRunning_Quest_IsRunning();
void GameScript_mem_Quest_IsStageDone();
void GameScript_BindTESQuestToScript_mem_Quest_IsStarting_Quest_IsStarting();
void GameScript_BindTESQuestToScript_mem_Quest_IsStopping_Quest_IsStopping();
void GameScript_BindTESQuestToScript_mem_Quest_IsStopped_Quest_IsStopped();
void GameScript_mem_Quest_Reset();
void GameScript_BindTESQuestToScript_mem_Quest_ResetSpeechChallenges_Quest_ResetSpeechChallenges();
void GameScript_BindTESQuestToScript_mem_Quest_SetActive_Quest_SetActive();
extern const void* const BSScript_NativeFunction1_TESQuest_void_bool_vftable[];
void GameScript_latentMem_Quest_SetCurrentStageID();
extern const void* const BSScript_NativeFunction1_TESQuest_bool_int_vftable[];
extern const void* const BSScript_NativeLatentFunction1_TESQuest_bool_int_vftable[];
void GameScript_mem_Quest_SetObjectiveCompleted();
extern const void* const BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_vftable[];
void GameScript_mem_Quest_SetObjectiveDisplayed();
extern const void* const BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_vftable[];
void GameScript_mem_Quest_SetObjectiveFailed();
void GameScript_latentMem_Quest_Start();
extern const void* const BSScript_NativeLatentFunction0_TESQuest_bool_vftable[];
void GameScript_mem_Quest_Stop();
void GameScript_BindTESQuestToScript_mem_Quest_UpdateCurrentInstanceGlobal_Quest_UpdateCurrentInstanceGlobal();
NativeFunction* BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ctor(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
extern void *BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_QuestCallbackMgr;
void *GameScript_QuestCallbackMgr_ctor(void *);

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].Second = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].Second = ScriptType(first);
    function->parameters[1].Second = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].Second = ScriptType(first);
    function->parameters[1].Second = ScriptType(second);
    function->parameters[2].Second = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructLatentFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result)
{
    ConstructFunction0(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction0(function, name, scriptClass, callback, baseDispatch, dispatch, result)
        : 0;
}


void GameScript_BindTESQuestToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);
    if (!BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = GameScript_QuestCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_QuestCallbackMgr);
    apVM->BindNativeMethod(NewFunction0("CompleteAllObjectives", "Quest", GameScript_BindTESQuestToScript_mem_Quest_CompleteAllObjectives_Quest_CompleteAllObjectives, BSScript_NativeFunction0_TESQuest_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction0("CompleteQuest", "Quest", GameScript_mem_Quest_CompleteQuest, BSScript_NativeFunction0_TESQuest_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction0("FailAllObjectives", "Quest", GameScript_BindTESQuestToScript_mem_Quest_FailAllObjectives_Quest_FailAllObjectives, BSScript_NativeFunction0_TESQuest_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_ctor, "GetAlias", "Quest", GameScript_BindTESQuestToScript_mem_Quest_GetAlias_Quest_GetAlias, apVM));
    apVM->BindNativeMethod(NewFunction0("GetCurrentStageID", "Quest", GameScript_BindTESQuestToScript_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID, BSScript_NativeFunction0_TESQuest_unsigned_int_vftable, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("HasObjective", "Quest", GameScript_mem_Quest_HasObjective, BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction0("IsActive", "Quest", GameScript_BindTESQuestToScript_mem_Quest_IsActive_Quest_IsActive, BSScript_NativeFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsCompleted", "Quest", GameScript_BindTESQuestToScript_mem_Quest_IsCompleted_Quest_IsCompleted, BSScript_NativeFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("IsObjectiveCompleted", "Quest", GameScript_mem_Quest_IsObjectiveCompleted, BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("IsObjectiveDisplayed", "Quest", GameScript_mem_Quest_IsObjectiveDisplayed, BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("IsObjectiveFailed", "Quest", GameScript_mem_Quest_IsObjectiveFailed, BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction0("IsRunning", "Quest", GameScript_BindTESQuestToScript_mem_Quest_IsRunning_Quest_IsRunning, BSScript_NativeFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("IsStageDone", "Quest", GameScript_mem_Quest_IsStageDone, BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction0("IsStarting", "Quest", GameScript_BindTESQuestToScript_mem_Quest_IsStarting_Quest_IsStarting, BSScript_NativeFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsStopping", "Quest", GameScript_BindTESQuestToScript_mem_Quest_IsStopping_Quest_IsStopping, BSScript_NativeFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsStopped", "Quest", GameScript_BindTESQuestToScript_mem_Quest_IsStopped_Quest_IsStopped, BSScript_NativeFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("Reset", "Quest", GameScript_mem_Quest_Reset, BSScript_NativeFunction0_TESQuest_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction0("ResetSpeechChallenges", "Quest", GameScript_BindTESQuestToScript_mem_Quest_ResetSpeechChallenges_Quest_ResetSpeechChallenges, BSScript_NativeFunction0_TESQuest_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction1("SetActive", "Quest", GameScript_BindTESQuestToScript_mem_Quest_SetActive_Quest_SetActive, BSScript_NativeFunction1_TESQuest_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewLatentFunction1("SetCurrentStageID", "Quest", GameScript_latentMem_Quest_SetCurrentStageID, BSScript_NativeFunction1_TESQuest_bool_int_vftable, BSScript_NativeLatentFunction1_TESQuest_bool_int_vftable, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction2("SetObjectiveCompleted", "Quest", GameScript_mem_Quest_SetObjectiveCompleted, BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_vftable, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction3("SetObjectiveDisplayed", "Quest", GameScript_mem_Quest_SetObjectiveDisplayed, BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_vftable, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction2("SetObjectiveFailed", "Quest", GameScript_mem_Quest_SetObjectiveFailed, BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_vftable, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewLatentFunction0("Start", "Quest", GameScript_latentMem_Quest_Start, BSScript_NativeFunction0_TESQuest_bool_vftable, BSScript_NativeLatentFunction0_TESQuest_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("Stop", "Quest", GameScript_mem_Quest_Stop, BSScript_NativeFunction0_TESQuest_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ctor, "UpdateCurrentInstanceGlobal", "Quest", GameScript_BindTESQuestToScript_mem_Quest_UpdateCurrentInstanceGlobal_Quest_UpdateCurrentInstanceGlobal, apVM));
    context.Leave();
}
}   // namespace ns_GameScript_BindTESQuestToScript

// @f4 0x14144aa70  game/script/bindings/BGSTESQuestBindings.cpp:428
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindTESQuestToScript::mem_Quest_CompleteAllObjectives::Quest_CompleteAllObjectives

void TESQuest_SetAllObjectivesComplete(void*, void*, void*);

void GameScript_BindTESQuestToScript_mem_Quest_CompleteAllObjectives_Quest_CompleteAllObjectives(void* apArg1, void* apArg2, void* apSelf)
{
    TESQuest_SetAllObjectivesComplete(apSelf, apArg2, apSelf);
}

// @f4 0x14144aa80  game/script/bindings/BGSTESQuestBindings.cpp:430
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_FailAllObjectives_Quest_FailAllObjectives {
class TESQuest;
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindTESQuestToScript::mem_Quest_FailAllObjectives::Quest_FailAllObjectives

void TESQuest_SetAllObjectivesFailed(void*, void*, void*);

void GameScript_BindTESQuestToScript_mem_Quest_FailAllObjectives_Quest_FailAllObjectives(void* apArg1, void* apArg2, TESQuest* apSelf)
{
    TESQuest_SetAllObjectivesFailed(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_FailAllObjectives_Quest_FailAllObjectives

// @f4 0x14144aa90  game/script/bindings/BGSTESQuestBindings.cpp:431
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_GetAlias_Quest_GetAlias {
namespace BSScript { class IVirtualMachine; }
class BGSBaseAlias;
class TESQuest
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

// src: STRING "GetAlias" (native function of the script class Quest)
BGSBaseAlias* mem_Quest_GetAlias(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf, unsigned int arg1)
{
    return apSelf->GetAlias(arg1);
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_GetAlias_Quest_GetAlias

// @f4 0x14144aab0  game/script/bindings/BGSTESQuestBindings.cpp:432
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID {
class TESQuest;
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindTESQuestToScript::mem_Quest_GetCurrentStageID::Quest_GetCurrentStageID

void TESQuest_GetCurrentStage(void*, void*, void*);

void GameScript_BindTESQuestToScript_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID(void* apArg1, void* apArg2, TESQuest* apSelf)
{
    TESQuest_GetCurrentStage(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID

// @f4 0x14144aac0  game/script/bindings/BGSTESQuestBindings.cpp:434
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsActive_Quest_IsActive {
class TESQuest;
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindTESQuestToScript::mem_Quest_IsActive::Quest_IsActive

void TESQuest_GetActive(void*, void*, void*);

void GameScript_BindTESQuestToScript_mem_Quest_IsActive_Quest_IsActive(void* apArg1, void* apArg2, TESQuest* apSelf)
{
    TESQuest_GetActive(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsActive_Quest_IsActive

// @f4 0x14144aad0  game/script/bindings/BGSTESQuestBindings.cpp:435
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsCompleted_Quest_IsCompleted {
struct TESQuest
{
    unsigned char unknown[0xf4];
    unsigned short data_usFlags;
};

unsigned GameScript_BindTESQuestToScript_mem_Quest_IsCompleted_Quest_IsCompleted(void*, void*, const TESQuest* apSelf)
{
    return (apSelf->data_usFlags >> 1) & 1;
}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsCompleted_Quest_IsCompleted

// @f4 0x14144aaf0  game/script/bindings/BGSTESQuestBindings.cpp:439
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsRunning_Quest_IsRunning {
namespace BSScript { class IVirtualMachine; }
class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, strFullName, InstanceDataA_pBuffer, unk40, unk48, unk50, FileOffsetA_pBuffer;
    uint64_t unk60, unk68, pAliasesA_pBuffer, unk78, unk80, unk88, unk90, unk98;
    uint64_t pAliasedLocMap_pTerminator, unka8, pAliasedLocMap_pTable, hAliasedHandlesA_pBuffer, unkc0, unkc8, AliasAccessLock, pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal, cSWFFile;
    unsigned int data_fQuestDelayTime;
    unsigned short data_usFlags;   // 0xf4

    bool QEnabled() const { return (data_usFlags & 0x1) != 0; }
    bool QCompleted() const { return (data_usFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (data_usFlags & 0x80) != 0; }

    uint64_t unkf8, m_listStages_pBuffer, unk108, unk110, m_listObjectives_pBuffer, unk120, unk128, unk130;
    uint64_t StageTable_pTableA, unk140, unk148, unk150, ObjectiveTable_pTableA, unk160, unk168, unk170;
    uint64_t AliasesTable_pTableA, unk180, unk188, objConditions, StoryManagerConditions, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, ScenesA_pBuffer, unk298, unk2a0, pTextGlobalA, unk2b0;
    uint64_t cFormEditorID_pString, unk2c0, pStartEventData;
    QueuedPromoteQuestTask* spPromoteTask;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsRunning" (native function of the script class Quest)
bool mem_Quest_IsRunning(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf)
{
    return apSelf->QEnabled() && !apSelf->QStartStopPending() && !apSelf->spPromoteTask;
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsRunning_Quest_IsRunning

// @f4 0x14144ab20  game/script/bindings/BGSTESQuestBindings.cpp:441
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsStarting_Quest_IsStarting {
namespace BSScript { class IVirtualMachine; }
class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, strFullName, InstanceDataA_pBuffer, unk40, unk48, unk50, FileOffsetA_pBuffer;
    uint64_t unk60, unk68, pAliasesA_pBuffer, unk78, unk80, unk88, unk90, unk98;
    uint64_t pAliasedLocMap_pTerminator, unka8, pAliasedLocMap_pTable, hAliasedHandlesA_pBuffer, unkc0, unkc8, AliasAccessLock, pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal, cSWFFile;
    unsigned int data_fQuestDelayTime;
    unsigned short data_usFlags;   // 0xf4

    bool QEnabled() const { return (data_usFlags & 0x1) != 0; }
    bool QCompleted() const { return (data_usFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (data_usFlags & 0x80) != 0; }

    uint64_t unkf8, m_listStages_pBuffer, unk108, unk110, m_listObjectives_pBuffer, unk120, unk128, unk130;
    uint64_t StageTable_pTableA, unk140, unk148, unk150, ObjectiveTable_pTableA, unk160, unk168, unk170;
    uint64_t AliasesTable_pTableA, unk180, unk188, objConditions, StoryManagerConditions, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, ScenesA_pBuffer, unk298, unk2a0, pTextGlobalA, unk2b0;
    uint64_t cFormEditorID_pString, unk2c0, pStartEventData;
    QueuedPromoteQuestTask* spPromoteTask;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStarting" (native function of the script class Quest)
bool mem_Quest_IsStarting(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf)
{
    return apSelf->QEnabled() && (apSelf->QStartStopPending() || apSelf->spPromoteTask);
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsStarting_Quest_IsStarting

// @f4 0x14144ab50  game/script/bindings/BGSTESQuestBindings.cpp:442
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsStopping_Quest_IsStopping {
namespace BSScript { class IVirtualMachine; }
class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, strFullName, InstanceDataA_pBuffer, unk40, unk48, unk50, FileOffsetA_pBuffer;
    uint64_t unk60, unk68, pAliasesA_pBuffer, unk78, unk80, unk88, unk90, unk98;
    uint64_t pAliasedLocMap_pTerminator, unka8, pAliasedLocMap_pTable, hAliasedHandlesA_pBuffer, unkc0, unkc8, AliasAccessLock, pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal, cSWFFile;
    unsigned int data_fQuestDelayTime;
    unsigned short data_usFlags;   // 0xf4

    bool QEnabled() const { return (data_usFlags & 0x1) != 0; }
    bool QCompleted() const { return (data_usFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (data_usFlags & 0x80) != 0; }

    uint64_t unkf8, m_listStages_pBuffer, unk108, unk110, m_listObjectives_pBuffer, unk120, unk128, unk130;
    uint64_t StageTable_pTableA, unk140, unk148, unk150, ObjectiveTable_pTableA, unk160, unk168, unk170;
    uint64_t AliasesTable_pTableA, unk180, unk188, objConditions, StoryManagerConditions, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, ScenesA_pBuffer, unk298, unk2a0, pTextGlobalA, unk2b0;
    uint64_t cFormEditorID_pString, unk2c0, pStartEventData;
    QueuedPromoteQuestTask* spPromoteTask;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStopping" (native function of the script class Quest)
bool mem_Quest_IsStopping(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf)
{
    return !apSelf->QEnabled() && apSelf->QStartStopPending();
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsStopping_Quest_IsStopping

// @f4 0x14144ab80  game/script/bindings/BGSTESQuestBindings.cpp:443
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsStopped_Quest_IsStopped {
namespace BSScript { class IVirtualMachine; }
class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, strFullName, InstanceDataA_pBuffer, unk40, unk48, unk50, FileOffsetA_pBuffer;
    uint64_t unk60, unk68, pAliasesA_pBuffer, unk78, unk80, unk88, unk90, unk98;
    uint64_t pAliasedLocMap_pTerminator, unka8, pAliasedLocMap_pTable, hAliasedHandlesA_pBuffer, unkc0, unkc8, AliasAccessLock, pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal, cSWFFile;
    unsigned int data_fQuestDelayTime;
    unsigned short data_usFlags;   // 0xf4

    bool QEnabled() const { return (data_usFlags & 0x1) != 0; }
    bool QCompleted() const { return (data_usFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (data_usFlags & 0x80) != 0; }

    uint64_t unkf8, m_listStages_pBuffer, unk108, unk110, m_listObjectives_pBuffer, unk120, unk128, unk130;
    uint64_t StageTable_pTableA, unk140, unk148, unk150, ObjectiveTable_pTableA, unk160, unk168, unk170;
    uint64_t AliasesTable_pTableA, unk180, unk188, objConditions, StoryManagerConditions, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, ScenesA_pBuffer, unk298, unk2a0, pTextGlobalA, unk2b0;
    uint64_t cFormEditorID_pString, unk2c0, pStartEventData;
    QueuedPromoteQuestTask* spPromoteTask;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStopped" (native function of the script class Quest)
bool mem_Quest_IsStopped(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf)
{
    return !apSelf->QEnabled() && !apSelf->QStartStopPending();
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_IsStopped_Quest_IsStopped

// @f4 0x14144abb0  game/script/bindings/BGSTESQuestBindings.cpp:445
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindTESQuestToScript::mem_Quest_ResetSpeechChallenges::Quest_ResetSpeechChallenges

void TESQuest_ResetAllSpeechChallenges(void*, void*, void*);

void GameScript_BindTESQuestToScript_mem_Quest_ResetSpeechChallenges_Quest_ResetSpeechChallenges(void* apArg1, void* apArg2, void* apSelf)
{
    TESQuest_ResetAllSpeechChallenges(apSelf, apArg2, apSelf);
}

// @f4 0x14144abc0  game/script/bindings/BGSTESQuestBindings.cpp:446
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_SetActive_Quest_SetActive {
namespace BSScript { class IVirtualMachine; }
class TESQuest
{
public:
    void SetActive(bool abActive);
};

namespace GameScript {

// src: STRING "SetActive" (native function of the script class Quest)
void mem_Quest_SetActive(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf, bool arg1)
{
    apSelf->SetActive(arg1);
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_SetActive_Quest_SetActive

// @f4 0x14144abe0  game/script/bindings/BGSTESQuestBindings.cpp:453
namespace ns_GameScript_BindTESQuestToScript_mem_Quest_UpdateCurrentInstanceGlobal_Quest_UpdateCurrentInstanceGlobal {
namespace BSScript { class IVirtualMachine; }
class TESGlobal;
class TESQuest
{
public:
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
};

namespace GameScript {

// src: STRING "UpdateCurrentInstanceGlobal" (native function of the script class Quest)
bool mem_Quest_UpdateCurrentInstanceGlobal(BSScript::IVirtualMachine*, unsigned int, TESQuest* apSelf, TESGlobal* arg1)
{
    return apSelf->UpdateCurrentInstanceGlobal(arg1);
}

}
}   // namespace ns_GameScript_BindTESQuestToScript_mem_Quest_UpdateCurrentInstanceGlobal_Quest_UpdateCurrentInstanceGlobal

// @f4 0x14144ac00  game/script/bindings/BGSTESQuestBindings.cpp:460
namespace ns_GameScript_CleanupTESQuestBindings {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct QuestCallbackMgr {
    virtual ~QuestCallbackMgr();
};

extern QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void GameScript_CleanupTESQuestBindings()
{
    AllocationContext context(0x17);
    if (BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->~QuestCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = 0;
    }
    context.Restore();
}
}   // namespace ns_GameScript_CleanupTESQuestBindings

// @f4 0x14144ac70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESQuestBindings_lambda_2b03e299_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESQuestBindings_lambda_2b03e299_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSTESQuestBindings_lambda_2b03e299_operator_call

// @f4 0x14144acf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESQuestBindings_lambda_69ec0dac_operator_call {
struct Callback;
struct EventTable { void* buckets; };
struct EventRegistry
{
    uint8_t registryState[0x200];
    EventTable events;
};

extern EventRegistry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(EventTable* table, Callback* callback, uint32_t eventId);

bool BGSTESQuestBindings_lambda_69ec0dac_operator_call(const uint32_t* eventId, Callback* const* aHandle)
{
    Callback* callback = *aHandle;
    if (callback)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->events, callback, *eventId);
    return false;
}
}   // namespace ns_BGSTESQuestBindings_lambda_69ec0dac_operator_call

// @f4 0x14144ad80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESQuestBindings_lambda_767cd635_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESQuestBindings_lambda_767cd635_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESQuestBindings_lambda_767cd635_operator_call

// @f4 0x14144ada0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESQuestBindings_lambda_767cd635_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSTESQuestBindings_lambda_767cd635_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESQuestBindings_lambda_767cd635_helper_func_cdecl

// @f4 0x14144adf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESQuestBindings_lambda_310c7095_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSTESQuestBindings_lambda_310c7095_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSTESQuestBindings_lambda_310c7095_operator_call

// @f4 0x14144ae40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESQuestBindings_lambda_310c7095_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14144aea0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSBaseAlias {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long uiRefCount;                   // 0x08
    BSFixedString sName;              // 0x10
};

// Holds a reference to a script class description.
struct BSTSmartPointer_BSScript_ObjectTypeInfo
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pPtr;
        if (typeInfo && _InterlockedDecrement(&typeInfo->uiRefCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pPtr;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const BSTSmartPointer_BSScript_ObjectTypeInfo* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct BSTSmartPointer_BSScript_Object
{
    void Release()
    {
        Object* object = pPtr;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pPtr;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        VarType.Reset();
        uiValue = 0;
    }

    TypeInfo VarType;                   // 0x00
    uint64_t uiValue;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const BSTSmartPointer_BSScript_Object* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer_BSScript_ObjectTypeInfo& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, BSTSmartPointer_BSScript_Object& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, BSTSmartPointer_BSScript_Object& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_BGSBaseAlias(BSTSmartPointer_BSScript_Object* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa0: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_BGSBaseAlias(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            BSTSmartPointer_BSScript_ObjectTypeInfo typeInfo;
            typeInfo.pPtr = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0xa0, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        BSTSmartPointer_BSScript_Object pnewObj;
        pnewObj.pPtr = NULL;
        uint64_t hobjHandle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0xa0, form);
        const char* className = BSFixedString_QString(&typeInfo->sName);
        if (!arVM->FindBoundObject(hobjHandle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->sName, pnewObj) && pnewObj.pPtr)
        {
            BSScript_Internal_BindCObject_BGSBaseAlias(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pPtr)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.VarType;
            result.VarType = *newType;
            previous.VarType = oldType;
            previous.uiValue = result.uiValue;
            result.uiValue = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSBaseAlias

// @f4 0x14144b0d0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSBaseAlias {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool HandleIsType(int id, void* payload);   // +0x08
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();                        // +0x30
    virtual void* GetHandleForObject(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool GetTypeIDForScriptObject(void* value, int* id);     // +0x60
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void vm22();
    virtual void vm23();
    virtual void CreateStruct();
    virtual void vm25();
    virtual void vm26();
    virtual void BindNativeMethod();
    virtual void vm28();
    virtual void vm29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vm37();
    virtual void vm38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vm45();
    virtual void vm46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void vm51();
    virtual void vm52();
    virtual void* GetObjectBindPolicy();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_BGSBaseAlias(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int uitargetTypeID = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->GetTypeIDForScriptObject(&held->sName, &uitargetTypeID)) {
        void* handle = akHandlePolicy->GetHandleForObject(0xa0, akCObj);
        if (akHandlePolicy->HandleIsType(uitargetTypeID, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSBaseAlias

// @f4 0x14144b1a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESQuest_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESQuest_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESQuest_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_ctor

// @f4 0x14144b220  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESQuest_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESQuest_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESQuest_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESQuest_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_void_ctor

// @f4 0x14144b2a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESQuest_bool_ctor {
extern char BSScript_NativeFunction0_TESQuest_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo kRetType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESQuest_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_TESQuest_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->kRetType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_bool_ctor

// @f4 0x14144b430  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_ctor {
extern char BSScript_NativeFunction1_TESQuest_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct BSTTuple_BSFixedString_BSScript_TypeInfo {
    uint64_t First;
    TypeInfo Second;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo kRetType;
    BSTTuple_BSFixedString_BSScript_TypeInfo* kDescTable_pEntries;
    uint8_t field_38[0x18];
    void* pStub;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_TESQuest_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESQuest_void_bool_vftable;
    object->pStub = apStub;
    AllocationTagScope scope(0x12);
    object->kRetType = TypeInfo(0);
    BSTTuple_BSFixedString_BSScript_TypeInfo* owner = object->kDescTable_pEntries;
    owner->Second = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_ctor

// @f4 0x14144b4d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESQuest_bool_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESQuest_bool_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESQuest_bool_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_ctor

// @f4 0x14144b570  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESQuest_bool_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESQuest_bool_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_ctor

// @f4 0x14144b710  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_ctor {
class TESQuest;
typedef void (*QuestCallback)(TESQuest*, uint32_t, bool);

extern void* BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_vftable;
extern __declspec(thread) int32_t etMemContextS;

struct NativeQuestFunction;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeQuestFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum Kind { kNone = 0, kInteger = 3, kBoolean = 5 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    TypeInfo& operator=(const TypeInfo& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit TypeInfo(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    TypeInfo type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct NativeQuestFunction
{
    void** dispatch;
    uint32_t uiRefCount;
    const char* sName;
    const char* sObjName;
    const char* sStateName;
    TypeInfo kRetType;
    ScriptParameter* kDescTable_pEntries;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t uiUserFlags;
    const char* sDocString;
    QuestCallback callback;

    NativeQuestFunction* BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_ctor(const char* name, const char* scriptClass, QuestCallback function);
};

NativeQuestFunction* NativeQuestFunction::BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_ctor(const char* asName, const char* asObjName,
                                                            QuestCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 2);
    callback = apStub;
    dispatch = &BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_vftable;

    AllocationContextScope scope;
    scope.Enter(0x12);
    kRetType = TypeInfo(TypeInfo::kNone);
    kDescTable_pEntries[0].type = TypeInfo(TypeInfo::kInteger);
    kDescTable_pEntries[1].type = TypeInfo(TypeInfo::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_ctor

// @f4 0x14144b7c0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_ctor

// @f4 0x14144b890  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction0_TESQuest_bool_ctor {
extern const void* const BSScript_NativeLatentFunction0_TESQuest_bool_vftable; // BSScript::NativeLatentFunction0<TESQuest, bool> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<TESQuest, bool>: a latent native member function of TESQuest.
class TESQuestLatentNativeFunction0
{
public: // members
    typedef void* Callback;

    TESQuestLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo kRetType;
    char unk30[0x12];
    bool bLatent;
};
}

void BSScript_NativeFunction0_TESQuest_bool_ctor(BSScript::TESQuestLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::TESQuestLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<TESQuest, bool> vtable); bool is script type 5
TESQuestLatentNativeFunction0::TESQuestLatentNativeFunction0(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction0_TESQuest_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction0_TESQuest_bool_vftable;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    kRetType = apVM;
    bLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction0_TESQuest_bool_ctor

// @f4 0x14144b8e0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_TESQuest_bool_int_ctor {
extern const void* const BSScript_NativeLatentFunction1_TESQuest_bool_int_vftable; // BSScript::NativeLatentFunction1<TESQuest, bool, int> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESQuest, bool, int>: a latent native member function of TESQuest.
class TESQuestLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    TESQuestLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo kRetType;
    char unk30[0x12];
    bool bLatent;
};
}

void BSScript_NativeFunction1_TESQuest_bool_int_ctor(BSScript::TESQuestLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESQuestLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESQuest, bool, int> vtable); bool is script type 5
TESQuestLatentNativeFunction1::TESQuestLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_TESQuest_bool_int_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_TESQuest_bool_int_vftable;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    kRetType = apVM;
    bLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_TESQuest_bool_int_ctor

// @f4 0x14144b9f0
namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESQuest_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_scalar_deleting_dtor

// @f4 0x14144ba50
namespace ns_BSScript_NativeFunction0_TESQuest_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESQuest_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_void_scalar_deleting_dtor

// @f4 0x14144bab0
namespace ns_BSScript_NativeFunction0_TESQuest_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESQuest_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_bool_scalar_deleting_dtor

// @f4 0x14144bb10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSBaseAlias(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14144bb70
namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESQuest_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_scalar_deleting_dtor

// @f4 0x14144bbd0
namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESQuest_bool_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_scalar_deleting_dtor

// @f4 0x14144bc30
namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESQuest_bool_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_scalar_deleting_dtor

// @f4 0x14144bc90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESQuest_bool_TESGlobal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14144bcf0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESQuest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESQuest(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESQuest

// @f4 0x14144bd50
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESQuest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_TESQuest(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESQuest

// @f4 0x14144bdb0
namespace ns_BSScript_NativeLatentFunction0_TESQuest_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction0_TESQuest_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction0_TESQuest_bool_scalar_deleting_dtor

// @f4 0x14144be10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_TESQuest_bool_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14144bfd0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings_2: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_TESQuest_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings_2(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESQuest_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings_2

// @f4 0x14144c0b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESQuest {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESQuest_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction14144c0b0)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction_14144c0b0(void* arSelf, NativeFunction14144c0b0 apStub, uint32_t p1, bool p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* self = BSScript_TypeTraits_TESQuest_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1, p2);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESQuest

// @f4 0x14144c1b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_TESQuest {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESQuest_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction14144c1b0)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second, bool third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction_14144c1b0(void* arSelf, NativeFunction14144c1b0 apStub, uint32_t p1, bool p2, bool p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* self = BSScript_TypeTraits_TESQuest_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1, p2, p3);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_TESQuest

// @f4 0x14144c2c0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_TESQuest_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_TESQuest_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings

// @f4 0x14144c3a0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144c3a0
{
	TypeInfo_14144c3a0() {}
	explicit TypeInfo_14144c3a0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14144c3a0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14144c3a0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESQuest_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_bool(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESQuest_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_bool

// @f4 0x14144c600  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_TESGlobal {
// The object the native function is bound to.
struct Self_14144c600;
// The native function's one argument; only passed on by reference here.
struct Param_14144c600;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14144c600;
namespace BSScript {
namespace Internal {
struct VirtualMachine;
}
}

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144c600
{
	TypeInfo_14144c600() {}
	explicit TypeInfo_14144c600(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14144c600(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14144c600 VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESQuest_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_TESGlobal(BSScript_Variable& arSelf,
	bool (*apStub)(IVirtualMachine_14144c600*, unsigned int, Self_14144c600*, const Param_14144c600&), const Param_14144c600& p1,
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self_14144c600* self = reinterpret_cast<Self_14144c600*>(BSScript_TypeTraits_TESQuest_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine_14144c600*>(apVM), auiStackID, self, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_TESGlobal

// @f4 0x14144c6e0  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_BGSBaseAlias_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSBaseAlias(void* apThis);

void* BSScript_TypeTraits_BGSBaseAlias_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSBaseAlias(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSBaseAlias_CreateVarFromValue

// @f4 0x14144c710  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESGlobal_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14144c710(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESGlobal_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESGlobal_GetFromStackFrame

// @f4 0x14144c750  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_TESQuest_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESQuest_unsigned_int_HasStub(BSScript_NativeFunction0_TESQuest_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_HasStub

// @f4 0x14144c760  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESQuest_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_TESQuest {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESQuest_void_HasStub(BSScript_NativeFunction0_TESQuest* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_void_HasStub

// @f4 0x14144c770  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESQuest_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_TESQuest_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESQuest_bool_HasStub(BSScript_NativeFunction0_TESQuest_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESQuest_bool_HasStub

// @f4 0x14144c780  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESQuest_BGSBaseAlias_ptr_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_HasStub(BSScript_NativeFunction1_TESQuest_BGSBaseAlias_ptr_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_HasStub

// @f4 0x14144c790  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESQuest_void_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESQuest_void_bool_HasStub(BSScript_NativeFunction1_TESQuest_void_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_HasStub

// @f4 0x14144c7a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESQuest_bool_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESQuest_bool_int_HasStub(BSScript_NativeFunction1_TESQuest_bool_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_HasStub

// @f4 0x14144c7b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESQuest_bool_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESQuest_bool_unsigned_int_HasStub(BSScript_NativeFunction1_TESQuest_bool_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_HasStub

// @f4 0x14144c7c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESQuest_bool_TESGlobal_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESQuest_bool_TESGlobal_HasStub(BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_TESGlobal_HasStub

// @f4 0x14144c7d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_HasStub(BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESQuest_void_unsigned_int_bool_HasStub

// @f4 0x14144c7e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_HasStub(BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_TESQuest_void_unsigned_int_bool_bool_HasStub

// @f4 0x14144c7f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_QuestCallbackMgr {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_QuestCallbackMgr;
Singleton* GameScript_QuestCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_QuestCallbackMgr()
{
    if (!BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = GameScript_QuestCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_QuestCallbackMgr);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_QuestCallbackMgr

// @f4 0x14144c820  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_QuestCallbackMgr;
Singleton* GameScript_QuestCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_QuestCallbackMgr()
{
    if (!BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = GameScript_QuestCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_QuestCallbackMgr);
}

// @f4 0x14144c860  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_QuestCallbackMgr {
// GameScript::QuestCallbackMgr: the singleton object (destroyed through its virtual destructor).
class QuestCallbackMgr {
public:
    virtual ~QuestCallbackMgr();
};

extern QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_QuestCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_QuestCallbackMgrSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global) {
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global->~QuestCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_QuestCallbackMgr

// @f4 0x14144c890  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_QuestCallbackMgr {
// GameScript::QuestCallbackMgr: the singleton object (destroyed through its virtual destructor).
class QuestCallbackMgr {
public:
    virtual ~QuestCallbackMgr();
};

extern QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>
struct GameScript_QuestCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_QuestCallbackMgrSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global) {
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global->~QuestCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_QuestCallbackMgr

// @f4 0x14144c8c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_MarshallAndDispatch {
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESQuest, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESQuest, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESQuest_unsigned_int_MarshallAndDispatch

// @f4 0x14144c920  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESQuest_void_MarshallAndDispatch {
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESQuest, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings_2(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESQuest, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESQuest_void_MarshallAndDispatch

// @f4 0x14144c980  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESQuest_bool_MarshallAndDispatch {
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESQuest, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_bool(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESQuest, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESQuest_bool_MarshallAndDispatch

// @f4 0x14144c9e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSBaseAlias {
class BGSBaseAlias;
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBaseAlias(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESQuest, BGSBaseAlias*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSBaseAlias(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSBaseAlias

// @f4 0x14144ca90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_MarshallAndDispatch {
class TESQuest;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::BOOL ? variable->uiValue.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESQuest, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESQuest, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESQuest_void_bool_MarshallAndDispatch

// @f4 0x14144cb40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_MarshallAndDispatch {
class TESQuest;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::INT ? variable->uiValue.i : 0;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_int(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESQuest, bool, int>::Callback callback, int arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_int(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESQuest, bool, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_int_MarshallAndDispatch

// @f4 0x14144cbe0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_MarshallAndDispatch {
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings_2(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESQuest, bool, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_unsigned_int_MarshallAndDispatch

// @f4 0x14144cc90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESQuest_bool_TESGlobal_MarshallAndDispatch {
class TESGlobal;
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESGlobal* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_TESGlobal(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESQuest, bool, TESGlobal*>::Callback callback, TESGlobal* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESGlobal_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_TESGlobal(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESQuest, bool, TESGlobal*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_TESGlobal_MarshallAndDispatch

// @f4 0x14144cd30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESQuest {
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESQuest(BSScript::Variable& baseValue, void* callback, unsigned int arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESQuest(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESQuest

// @f4 0x14144ce30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESQuest {
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_TESQuest(BSScript::Variable& baseValue, void* callback, unsigned int arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : false;
    bool p3 = 2 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 2, uipageHint)) : false;
    return BSScript_NativeFunction3_StubHandler_CallStub_TESQuest(arSelf, pStub, p1, p2, p3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESQuest

// @f4 0x14144cfc0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSBaseAlias_QTypeInfo_BGSTESQuestBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSBaseAlias_QTypeInfo_BGSTESQuestBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 160, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSBaseAlias_QTypeInfo_BGSTESQuestBindings

// @f4 0x14144d040  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESGlobal_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESGlobal_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 11, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESGlobal_QTypeInfo

// @f4 0x14144d0c0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSBaseAlias_QTypeInfo_BGSTESQuestBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSBaseAlias_QTypeInfo_BGSTESQuestBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 160, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSBaseAlias_QTypeInfo_BGSTESQuestBindings_2

// @f4 0x14144d150  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.h:41
namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStart_BGSTESQuestBindings {
uint64_t GameScript_QuestCallbackMgr_WaitForQuestStartImpl(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint64_t);

void GameScript_QuestCallbackMgr_WaitForQuestStart_BGSTESQuestBindings(uint64_t self, uint64_t auiQuestFormID, uint64_t auiStageToSet, uint64_t auiStackID, uint64_t apVM)
{
    GameScript_QuestCallbackMgr_WaitForQuestStartImpl(self, auiQuestFormID, 1, static_cast<uint32_t>(auiStageToSet), static_cast<uint32_t>(auiStackID), apVM);
}
}   // namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStart_BGSTESQuestBindings

// @f4 0x14144d180  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.h:45
namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStart_BGSTESQuestBindings_2 {
void* GameScript_QuestCallbackMgr_WaitForQuestStartImpl(void* a, void* b, void* c, void* d, unsigned int e, void* f);

// src: reasoned; forwards to GameScript_QuestCallbackMgr_WaitForQuestStartImpl with two null arguments in between. Name unknown.
void GameScript_QuestCallbackMgr_WaitForQuestStart_BGSTESQuestBindings_2(void* a, void* auiQuestFormID, unsigned int auiStackID, void* apVM)
{
    GameScript_QuestCallbackMgr_WaitForQuestStartImpl(a, auiQuestFormID, 0, 0, auiStackID, apVM);
}
}   // namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStart_BGSTESQuestBindings_2

// @f4 0x142adc9a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTESQuestBindings {
extern float DEG_1_BGSTESQuestBindings;
extern float DEG_15_BGSTESQuestBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTESQuestBindings()
{
    DEG_15_BGSTESQuestBindings = DEG_1_BGSTESQuestBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESQuestBindings

// @f4 0x142adc9c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSTESQuestBindings;
extern float DEG_1_BGSTESQuestBindings;

void init_DEG_1_BGSTESQuestBindings()
{
    DEG_1_BGSTESQuestBindings = DEG_TO_RAD_BGSTESQuestBindings;
}

// @f4 0x142adc9e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTESQuestBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESQuestBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESQuestBindings, 0);
}

// @f4 0x142adc9f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESQuestBindings {
extern float fHk2BSScaleSC_BGSTESQuestBindings;
extern float fBS2HkScaleSC_BGSTESQuestBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTESQuestBindings()
{
    fBS2HkScaleSC_BGSTESQuestBindings = 1.0f / fHk2BSScaleSC_BGSTESQuestBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESQuestBindings

// @f4 0x142adca10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESQuestBindings {
extern float DEG_15_BGSTESQuestBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESQuestBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESQuestBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESQuestBindings = DEG_15_BGSTESQuestBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESQuestBindings

// @f4 0x142adca30  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSTESQuestBindings;
extern float fSmallAngleS_BGSTESQuestBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESQuestBindings()
{
    fSmallAngleS_BGSTESQuestBindings = DEG_1_BGSTESQuestBindings;
}

// @f4 0x142adca50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESQuestBindings {
extern float DEG_1_BGSTESQuestBindings;
extern float fSmallAngleSpeedS_BGSTESQuestBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESQuestBindings()
{
    fSmallAngleSpeedS_BGSTESQuestBindings = DEG_1_BGSTESQuestBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESQuestBindings

// @f4 0x142adca70  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESQuestBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESQuestBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings

// @f4 0x142adcaa0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESQuestBindings {
extern unsigned char sEmptyStateNameC_BGSTESQuestBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESQuestBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESQuestBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESQuestBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESQuestBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESQuestBindings

// @f4 0x142adcad0  bsscript/bsscriptconstants.h:45
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESQuestBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESQuestBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESQuestBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESQuestBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESQuestBindings);
}

// @f4 0x142adcb00  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings {
// Constructs the "::State" fixed string for BSScript::Constants and registers the
// matching dynamic destructor with atexit.
extern unsigned char sStateVarNameC_BGSTESQuestBindings[];

void BSFixedString_ctor_char(void* fixedString, const char* stateName);
int atexit_atonexit(void (*destructor)());
void atexit_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings();

void init_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings()
{
    BSFixedString_ctor_char(sStateVarNameC_BGSTESQuestBindings, "::State");
    atexit_atonexit(&atexit_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings

// @f4 0x142adcb30  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESQuestBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESQuestBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings

// @f4 0x142adcb60  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESQuestBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESQuestBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESQuestBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESQuestBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESQuestBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESQuestBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESQuestBindings

// @f4 0x142adcb90  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSTESQuestBindings;
extern float vBS2HkScaleSC_BGSTESQuestBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSTESQuestBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSTESQuestBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSTESQuestBindings()
{
	vBS2HkScaleSC_BGSTESQuestBindings = fBS2HkScaleSC_BGSTESQuestBindings;
	vBS2HkScaleSC_m128_f32_1_BGSTESQuestBindings = fBS2HkScaleSC_BGSTESQuestBindings;
	vBS2HkScaleSC_m128_f32_2_BGSTESQuestBindings = fBS2HkScaleSC_BGSTESQuestBindings;
}

// @f4 0x142adcbc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESQuestBindings {
extern float fHk2BSScaleSC_BGSTESQuestBindings;
extern float vHk2BSScaleSC_BGSTESQuestBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSTESQuestBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSTESQuestBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSTESQuestBindings()
{
	vHk2BSScaleSC_BGSTESQuestBindings = fHk2BSScaleSC_BGSTESQuestBindings;
	vHk2BSScaleSC_m128_f32_1_BGSTESQuestBindings = fHk2BSScaleSC_BGSTESQuestBindings;
	vHk2BSScaleSC_m128_f32_2_BGSTESQuestBindings = fHk2BSScaleSC_BGSTESQuestBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESQuestBindings

// @f4 0x142bfaea0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bfaf30
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSTESQuestBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESQuestBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESQuestBindings

// @f4 0x142bfaf40
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSTESQuestBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESQuestBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESQuestBindings); }

// @f4 0x142bfaf50
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESQuestBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSTESQuestBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESQuestBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESQuestBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESQuestBindings

// @f4 0x142bfaf60
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSTESQuestBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESQuestBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESQuestBindings

// @f4 0x142bfaf70
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSTESQuestBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESQuestBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESQuestBindings

// @f4 0x142bfaf80
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ScriptShared::sUserFlagConditional'

extern char sUserFlagConditional_BGSTESQuestBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESQuestBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESQuestBindings); }
