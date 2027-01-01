// Functions of game/savegame/BGSSaveLoadGlobalData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/DatabaseHandles.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/ManagedObject.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/FixedString.h"
#include "types/BGSLoadGameBuffer.h"
#include "enums/BSContainer.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/ScrapHeap.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140ce4470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalData_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_3917b636_operator_call

// @f4 0x140ce44c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadGlobalData_lambda_4b841932_operator_call

// @f4 0x140ce4510  game/savegame/BGSSaveLoadGlobalData.cpp:138
namespace ns_BGSSaveLoadGlobalData_SaveGlobalDataRange {
// src: string "Unknown global data type %u in SaveGlobalData()" (the step it calls): writes the global data of each
// type in [first, last) to the save file and returns how many types were written.

struct SaveFile;

struct SaveBuffer {
    void* vtbl;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    uint64_t unk18;
};
void BGSSaveGameBuffer_ctor(SaveBuffer* buffer);
void BGSSaveGameBuffer_dtor(SaveBuffer* buffer);
void BGSSaveGameBuffer_Save(SaveBuffer* buffer, SaveFile* file);

bool BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer(uint32_t type, SaveBuffer* buffer);
void BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile(uint32_t type, SaveFile* file);
void SaveGameDataToFileFunction(SaveFile* file, const void* value, uint32_t size);
uint32_t BGSSaveLoadFile_GetFilePosition(SaveFile* file);
void BGSSaveLoadFile_SeekSet(SaveFile* file, uint32_t offset);

uint32_t BGSSaveLoadGlobalData_SaveGlobalDataRange(SaveFile* apFile, uint32_t first, uint32_t last)
{
    uint32_t uicount = 0;
    SaveBuffer saveGameBuffer;
    BGSSaveGameBuffer_ctor(&saveGameBuffer);
    for (uint32_t i = first; i < last; ++i) {
        if (BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer(i, &saveGameBuffer)) {
            SaveGameDataToFileFunction(apFile, &i, 4);
            BGSSaveGameBuffer_Save(&saveGameBuffer, apFile);
            saveGameBuffer.iBufferPosition = 0;
        } else if (i == 1001 || i == 9) {
            SaveGameDataToFileFunction(apFile, &i, 4);
            uint32_t uisize = 0;
            SaveGameDataToFileFunction(apFile, &uisize, 4);
            uint32_t uifilePosition = BGSSaveLoadFile_GetFilePosition(apFile);
            BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile(i, apFile);
            uisize = BGSSaveLoadFile_GetFilePosition(apFile) - uifilePosition;
            BGSSaveLoadFile_SeekSet(apFile, uifilePosition - 4);
            SaveGameDataToFileFunction(apFile, &uisize, 4);
            BGSSaveLoadFile_SeekSet(apFile, uifilePosition + uisize);
        } else {
            continue;
        }
        ++uicount;
    }
    BGSSaveGameBuffer_dtor(&saveGameBuffer);
    return uicount;
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobalDataRange

// @f4 0x140ce4660  game/savegame/BGSSaveLoadGlobalData.cpp:213
namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer {
// SaveGlobalData: writes one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSSaveFormBuffer;

class TES;
extern TES* tes;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
class Main;
extern Main* appMain;
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;

void BGSSaveLoadGlobalData_SaveLocationData(BGSSaveFormBuffer* buffer);
void TES_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSaveLoadGlobalData_SaveGlobals(BGSSaveFormBuffer* buffer);
void ProcessLists_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void CombatManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void UISaveLoadStaticData_SaveGame(BGSSaveFormBuffer* buffer);
void BGSCreatedObjectManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSaveLoadGlobalData_SaveEffects(BGSSaveFormBuffer* buffer);
void MiscStatManager_SaveGame(BGSSaveFormBuffer* buffer);
void* Sky_GetInstance();
void Sky_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void ActorCause_SaveActorCausesList(BGSSaveFormBuffer* buffer);
void TESAudio_SaveGame(BGSSaveFormBuffer* buffer);
void TESWorldSpace_SaveAllSkyCellIDs(BGSSaveFormBuffer* buffer);
void BGSLocation_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void TESQuest_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void BGSStoryTeller_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void TESForm_SaveGameUnloadedFormData(BGSSaveFormBuffer* buffer);
void AnimationObjects_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
bool BGSAnimationSystemUtils_GlobalSaveGame(BGSSaveFormBuffer* buffer);
void PlayerControls_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void MenuTopicManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void IngredientItem_SaveSharedData(BGSSaveFormBuffer* buffer);
void BGSSceneFillerSingleton_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSRangeFormationsSingleton_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void RadioManager_SaveGame(BGSSaveFormBuffer* buffer);
void ProcessLists_SaveTempEffects(void* manager, BGSSaveFormBuffer* buffer);
void AnimationObjects_SaveAnimation(void* manager, BGSSaveFormBuffer* buffer);
void VATS_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSynchronizedAnimationManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void Main_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void TESTopicInfo_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void Explosion_Manager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void SaveGameWarning_char(const char* format, ...);

bool BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer(uint32_t auiGlobalDataType, BGSSaveFormBuffer* apSaveGameBuffer)
{
    switch (auiGlobalDataType) {
    case 1:
        BGSSaveLoadGlobalData_SaveLocationData(apSaveGameBuffer);
        return true;
    case 2:
        TES_SaveGame(tes, apSaveGameBuffer);
        return true;
    case 3:
        BGSSaveLoadGlobalData_SaveGlobals(apSaveGameBuffer);
        return true;
    case 100:
        ProcessLists_SaveGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, apSaveGameBuffer);
        return true;
    case 101:
        CombatManager_SaveGame(BSTSingletonSDMBase_pinstanceS_CombatManager, apSaveGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_SaveGame(apSaveGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apSaveGameBuffer);
        return true;
    case 5:
        BGSSaveLoadGlobalData_SaveEffects(apSaveGameBuffer);
        return true;
    case 0:
        MiscStatManager_SaveGame(apSaveGameBuffer);
        return true;
    case 6:
        Sky_SaveGame(Sky_GetInstance(), apSaveGameBuffer);
        return true;
    case 103:
        ActorCause_SaveActorCausesList(apSaveGameBuffer);
        return true;
    case 7:
        TESAudio_SaveGame(apSaveGameBuffer);
        return true;
    case 8:
        TESWorldSpace_SaveAllSkyCellIDs(apSaveGameBuffer);
        return true;
    case 105:
        BGSLocation_SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 106:
        TESQuest_SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 10:
        BGSStoryTeller_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apSaveGameBuffer);
        return true;
    case 11:
        TESForm_SaveGameUnloadedFormData(apSaveGameBuffer);
        return true;
    case 116:
        AnimationObjects_SaveGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apSaveGameBuffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils_GlobalSaveGame(apSaveGameBuffer);
    case 109:
        PlayerControls_SaveGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, apSaveGameBuffer);
        return true;
    case 113:
        MenuTopicManager_SaveGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apSaveGameBuffer);
        return true;
    case 110:
        BGSStoryEventManager_SaveGame(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apSaveGameBuffer);
        return true;
    case 111:
        IngredientItem_SaveSharedData(apSaveGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton, apSaveGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, apSaveGameBuffer);
        return true;
    case 117:
        RadioManager_SaveGame(apSaveGameBuffer);
        return true;
    case 1000:
        ProcessLists_SaveTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apSaveGameBuffer);
        return true;
    case 1002:
        AnimationObjects_SaveAnimation(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apSaveGameBuffer);
        return true;
    case 1003:
        VATS_SaveGame(BSTSingletonSDMBase_pinstanceS_VATS, apSaveGameBuffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, apSaveGameBuffer);
        return true;
    case 1005:
        Main_SaveGame(appMain, apSaveGameBuffer);
        return true;
    case 1006:
        TESTopicInfo_SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 1007:
        Explosion_Manager_SaveGame(BSTSingletonSDMBase_pinstanceS_Explosion, apSaveGameBuffer);
        return true;
    default:
        SaveGameWarning_char("Unknown global data type %u in SaveGlobalData()", auiGlobalDataType);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer

// @f4 0x140ce4a80  game/savegame/BGSSaveLoadGlobalData.cpp:266
namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile {
// src: string "Unknown global data type %u in SaveGlobalData()": saves global data types 9 and 1001 through a sized
// sub-stream of the save file; returns whether the data was written.

struct SaveFile;

struct SaveStream {
    char pad00[0x30];
};
void SaveStorageWrapper_ctor(SaveStream* stream, SaveFile* file);
void SaveStorageWrapper_dtor(SaveStream* stream);

bool BSInputEnableManager_SaveGame(void* system, SaveStream* stream);
void GameVM_SaveGame(void* system, SaveStream* stream);
void SaveGameWarning_char(const char* format, ...);

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile(uint32_t auiGlobalDataType, SaveFile* apFile)
{
    SaveStream kstorage;
    SaveStorageWrapper_ctor(&kstorage, apFile);
    bool saved;
    switch (auiGlobalDataType) {
    case 9:
        saved = BSInputEnableManager_SaveGame(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &kstorage);
        break;
    case 1001:
        GameVM_SaveGame(BSTSingletonSDMBase_pinstanceS_GameVM, &kstorage);
        saved = true;
        break;
    default:
        SaveGameWarning_char("Unknown global data type %u in SaveGlobalData()", auiGlobalDataType);
        saved = false;
        break;
    }
    SaveStorageWrapper_dtor(&kstorage);
    return saved;
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile

// @f4 0x140ce4b20  game/savegame/BGSSaveLoadGlobalData.cpp:183
namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile {
// src: string "Unknown global data type %u in LoadGlobalData()": reads count global data records from the save file;
// most types load through a work context, types 9 and 1001 through a sized sub-stream.

struct SaveFile;

struct BGSLoadGameBuffer {
    char pad00[0x28];
};
void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_Load(BGSLoadGameBuffer* context, SaveFile* file);

struct LoadStream {
    char pad00[0x38];
};
void LoadStorageWrapper_ctor(LoadStream* stream, SaveFile* file);
void BSStorage_dtor(LoadStream* stream);

void BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer(uint32_t type, BGSLoadGameBuffer* context);
void LoadGameDataFromFileFunction(SaveFile* file, void* value, uint32_t size);
uint32_t BGSSaveLoadFile_GetFilePosition(SaveFile* file);
void BGSSaveLoadFile_SeekSet(SaveFile* file, uint32_t offset);
void SaveGameWarning_char(const char* format, ...);
void GameVM_LoadGame(void* system, LoadStream* stream);
void BSInputEnableManager_LoadGame(void* system, LoadStream* stream);

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

static inline void LoadSizedData(uint32_t type, SaveFile* file)
{
    LoadStream stream;
    LoadStorageWrapper_ctor(&stream, file);
    switch (type) {
    case 9:
        BSInputEnableManager_LoadGame(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &stream);
        break;
    case 1001:
        GameVM_LoadGame(BSTSingletonSDMBase_pinstanceS_GameVM, &stream);
        break;
    default:
        SaveGameWarning_char("Unknown global data type %u in LoadGlobalData()", type);
        break;
    }
    BSStorage_dtor(&stream);
}

void BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile(SaveFile* apFile, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        BGSLoadGameBuffer loadGameBuffer;
        BGSLoadGameBuffer_ctor(&loadGameBuffer);
        uint32_t uiindex = 0;
        LoadGameDataFromFileFunction(apFile, &uiindex, 4);
        if (uiindex != 1001 && uiindex != 9) {
            BGSLoadGameBuffer_Load(&loadGameBuffer, apFile);
            BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer(uiindex, &loadGameBuffer);
        } else {
            uint32_t uisize = 0;
            LoadGameDataFromFileFunction(apFile, &uisize, 4);
            uint32_t uifilePosition = BGSSaveLoadFile_GetFilePosition(apFile);
            LoadSizedData(uiindex, apFile);
            BGSSaveLoadFile_SeekSet(apFile, uifilePosition + uisize);
        }
        BGSLoadGameBuffer_dtor(&loadGameBuffer);
    }
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile

// @f4 0x140ce4c90  game/savegame/BGSSaveLoadGlobalData.cpp:283
namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer {
// LoadGlobalData: reads one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSLoadFormBuffer;

class TES;
extern TES* tes;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
class Main;
extern Main* appMain;
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;

void BGSSaveLoadGlobalData_LoadLocationData(BGSLoadFormBuffer* buffer);
void TES_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSaveLoadGlobalData_LoadGlobals(BGSLoadFormBuffer* buffer);
void ProcessLists_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void CombatManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void UISaveLoadStaticData_LoadGame(BGSLoadFormBuffer* buffer);
void BGSCreatedObjectManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSaveLoadGlobalData_LoadEffects(BGSLoadFormBuffer* buffer);
void MiscStatManager_LoadGame(BGSLoadFormBuffer* buffer);
void* Sky_GetInstance();
void Sky_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void ActorCause_LoadActorCausesList(BGSLoadFormBuffer* buffer);
void TESAudio_LoadGame(BGSLoadFormBuffer* buffer);
void TESWorldSpace_LoadAllSkyCellIDs(BGSLoadFormBuffer* buffer);
void BGSLocation_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void TESQuest_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void BGSStoryTeller_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void TESForm_LoadGameUnloadedFormData(BGSLoadFormBuffer* buffer);
void AnimationObjects_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
bool BGSAnimationSystemUtils_GlobalLoadGame(BGSLoadFormBuffer* buffer);
void PlayerControls_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void MenuTopicManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void IngredientItem_LoadSharedData(BGSLoadFormBuffer* buffer);
void BGSSceneFillerSingleton_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSRangeFormationsSingleton_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void RadioManager_LoadGame(BGSLoadFormBuffer* buffer);
void ProcessLists_LoadTempEffects(void* manager, BGSLoadFormBuffer* buffer);
void AnimationObjects_LoadAnimation(void* manager, BGSLoadFormBuffer* buffer);
void VATS_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSynchronizedAnimationManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void Main_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void TESTopicInfo_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void Explosion_Manager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void SaveGameWarning_char(const char* format, ...);

bool BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer(uint32_t auiGlobalDataType, BGSLoadFormBuffer* apLoadGameBuffer)
{
    switch (auiGlobalDataType) {
    case 1:
        BGSSaveLoadGlobalData_LoadLocationData(apLoadGameBuffer);
        return true;
    case 2:
        TES_LoadGame(tes, apLoadGameBuffer);
        return true;
    case 3:
        BGSSaveLoadGlobalData_LoadGlobals(apLoadGameBuffer);
        return true;
    case 100:
        ProcessLists_LoadGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 101:
        CombatManager_LoadGame(BSTSingletonSDMBase_pinstanceS_CombatManager, apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_LoadGame(apLoadGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apLoadGameBuffer);
        return true;
    case 5:
        BGSSaveLoadGlobalData_LoadEffects(apLoadGameBuffer);
        return true;
    case 0:
        MiscStatManager_LoadGame(apLoadGameBuffer);
        return true;
    case 6:
        Sky_LoadGame(Sky_GetInstance(), apLoadGameBuffer);
        return true;
    case 103:
        ActorCause_LoadActorCausesList(apLoadGameBuffer);
        return true;
    case 7:
        TESAudio_LoadGame(apLoadGameBuffer);
        return true;
    case 8:
        TESWorldSpace_LoadAllSkyCellIDs(apLoadGameBuffer);
        return true;
    case 105:
        BGSLocation_LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 106:
        TESQuest_LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 10:
        BGSStoryTeller_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apLoadGameBuffer);
        return true;
    case 11:
        TESForm_LoadGameUnloadedFormData(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects_LoadGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apLoadGameBuffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils_GlobalLoadGame(apLoadGameBuffer);
    case 109:
        PlayerControls_LoadGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager_LoadGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apLoadGameBuffer);
        return true;
    case 110:
        BGSStoryEventManager_LoadGame(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apLoadGameBuffer);
        return true;
    case 111:
        IngredientItem_LoadSharedData(apLoadGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton, apLoadGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, apLoadGameBuffer);
        return true;
    case 117:
        RadioManager_LoadGame(apLoadGameBuffer);
        return true;
    case 1000:
        ProcessLists_LoadTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 1002:
        AnimationObjects_LoadAnimation(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apLoadGameBuffer);
        return true;
    case 1003:
        VATS_LoadGame(BSTSingletonSDMBase_pinstanceS_VATS, apLoadGameBuffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, apLoadGameBuffer);
        return true;
    case 1005:
        Main_LoadGame(appMain, apLoadGameBuffer);
        return true;
    case 1006:
        TESTopicInfo_LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 1007:
        Explosion_Manager_LoadGame(BSTSingletonSDMBase_pinstanceS_Explosion, apLoadGameBuffer);
        return true;
    default:
        SaveGameWarning_char("Unknown global data type %u in LoadGlobalData()", auiGlobalDataType);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer

// @f4 0x140ce5130  game/savegame/BGSSaveLoadGlobalData.cpp:361
namespace ns_BGSSaveLoadGlobalData_InitGlobalDataRange {
// src: string "Unknown global data type %u in InitGlobalData()": runs the global data step for each id in [first, last)
// with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning_char(const char* format, ...);

class TES;
extern TES* tes;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void ProcessLists_InitLoadGame(void* system, StepContext* context);
void ActorCause_InitLoadActorCausesList(StepContext* context);

void BGSSaveLoadGlobalData_InitGlobalDataRange(uint32_t auiStart, uint32_t auiEnd)
{
    StepContext loadGameBuffer;
    BGSLoadGameBuffer_ctor(&loadGameBuffer);
    for (uint32_t i = auiStart; i < auiEnd; ++i) {
        switch (i) {
        case 100:
            ProcessLists_InitLoadGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, &loadGameBuffer);
            break;
        case 103:
            ActorCause_InitLoadActorCausesList(&loadGameBuffer);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
        case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
        case 112: case 113: case 114: case 115: case 116: case 117:
        case 1000:
            break;
        case 1001: SkipStep(&loadGameBuffer, 1); break;
        case 1003: SkipStep(&loadGameBuffer, 3); break;
        case 1004: SkipStep(&loadGameBuffer, 4); break;
        case 1005: SkipStep(&loadGameBuffer, 5); break;
        case 1006: SkipStep(&loadGameBuffer, 6); break;
        case 1007: SkipStep(&loadGameBuffer, 7); break;
        default:
            SaveGameWarning_char("Unknown global data type %u in InitGlobalData()", i);
            break;
        }
    }
    BGSLoadGameBuffer_dtor(&loadGameBuffer);
}
}   // namespace ns_BGSSaveLoadGlobalData_InitGlobalDataRange

// @f4 0x140ce52a0  game/savegame/BGSSaveLoadGlobalData.cpp:372
namespace ns_BGSSaveLoadGlobalData_InitGlobalData {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* context);

void TES_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void CombatManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void UISaveLoadStaticData_FinishLoadGame(BGSLoadGameBuffer* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void MenuTopicManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void ProcessLists_FinishLoadTempEffects(void* system, BGSLoadGameBuffer* context);
void SaveGameWarning_char(const char* format, ...);

class TES;
extern TES* tes;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(BGSLoadGameBuffer*, int) {}

void ProcessLists_InitLoadGame(void* system, BGSLoadGameBuffer* context);
void ActorCause_InitLoadActorCausesList(BGSLoadGameBuffer* context);

bool BGSSaveLoadGlobalData_InitGlobalData(uint32_t auiGlobalDataType, BGSLoadGameBuffer* apLoadGameBuffer)
{
    switch (auiGlobalDataType) {
    case 100:
        ProcessLists_InitLoadGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 103:
        ActorCause_InitLoadActorCausesList(apLoadGameBuffer);
        return true;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
    case 112: case 113: case 114: case 115: case 116: case 117:
    case 1000:
        break;
    case 1001: SkipStep(apLoadGameBuffer, 1); break;
    case 1003: SkipStep(apLoadGameBuffer, 3); break;
    case 1004: SkipStep(apLoadGameBuffer, 4); break;
    case 1005: SkipStep(apLoadGameBuffer, 5); break;
    case 1006: SkipStep(apLoadGameBuffer, 6); break;
    case 1007: SkipStep(apLoadGameBuffer, 7); break;
    default:
        SaveGameWarning_char("Unknown global data type %u in InitGlobalData()", auiGlobalDataType);
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_InitGlobalData

// @f4 0x140ce53e0  game/savegame/BGSSaveLoadGlobalData.cpp:422
namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalDataRange {
// Runs one step per system id in [first, last) with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning_char(const char* format, ...);

class TES;
extern TES* tes;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void BGSSaveLoadGlobalData_FinishLoadGlobalDataRange(uint32_t auiStart, uint32_t auiEnd)
{
    StepContext loadGameBuffer;
    BGSLoadGameBuffer_ctor(&loadGameBuffer);
    for (uint32_t i = auiStart; i < auiEnd; ++i) {
        switch (i) {
        case 2:
            TES_FinishLoadGame(tes, &loadGameBuffer);
            break;
        case 101:
            CombatManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_CombatManager, &loadGameBuffer);
            break;
        case 102:
            UISaveLoadStaticData_FinishLoadGame(&loadGameBuffer);
            break;
        case 4:
            BGSCreatedObjectManager_PerformQueuedDeletes(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
            break;
        case 6:
            Sky_FinishLoadGame(Sky_GetInstance(), &loadGameBuffer);
            break;
        case 116:
            AnimationObjects_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
            break;
        case 109:
            PlayerControls_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, &loadGameBuffer);
            break;
        case 113:
            MenuTopicManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, &loadGameBuffer);
            break;
        case 1000:
            ProcessLists_FinishLoadTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, &loadGameBuffer);
            break;
        case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
        case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
        case 114: case 115: case 117:
            break;
        case 1001: SkipStep(&loadGameBuffer, 1); break;
        case 1002: SkipStep(&loadGameBuffer, 2); break;
        case 1003: SkipStep(&loadGameBuffer, 3); break;
        case 1004: SkipStep(&loadGameBuffer, 4); break;
        case 1005: SkipStep(&loadGameBuffer, 5); break;
        case 1006: SkipStep(&loadGameBuffer, 6); break;
        case 1007: SkipStep(&loadGameBuffer, 7); break;
        default:
            SaveGameWarning_char("Unknown global data type %u in FinishLoadGlobalData()", i);
            break;
        }
    }
    BGSLoadGameBuffer_dtor(&loadGameBuffer);
}
}   // namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalDataRange

// @f4 0x140ce5600  game/savegame/BGSSaveLoadGlobalData.cpp:433
namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalData {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* context);

void TES_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void CombatManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void UISaveLoadStaticData_FinishLoadGame(BGSLoadGameBuffer* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void MenuTopicManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void ProcessLists_FinishLoadTempEffects(void* system, BGSLoadGameBuffer* context);
void SaveGameWarning_char(const char* format, ...);

class TES;
extern TES* tes;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(BGSLoadGameBuffer*, int) {}

bool BGSSaveLoadGlobalData_FinishLoadGlobalData(uint32_t auiGlobalDataType, BGSLoadGameBuffer* apLoadGameBuffer)
{
    switch (auiGlobalDataType) {
    case 2:
        TES_FinishLoadGame(tes, apLoadGameBuffer);
        return true;
    case 101:
        CombatManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_CombatManager, apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_FinishLoadGame(apLoadGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager_PerformQueuedDeletes(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
        return true;
    case 6:
        Sky_FinishLoadGame(Sky_GetInstance(), apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        return true;
    case 109:
        PlayerControls_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apLoadGameBuffer);
        return true;
    case 1000:
        ProcessLists_FinishLoadTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
    case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
    case 114: case 115: case 117:
        break;
    case 1001: SkipStep(apLoadGameBuffer, 1); break;
    case 1002: SkipStep(apLoadGameBuffer, 2); break;
    case 1003: SkipStep(apLoadGameBuffer, 3); break;
    case 1004: SkipStep(apLoadGameBuffer, 4); break;
    case 1005: SkipStep(apLoadGameBuffer, 5); break;
    case 1006: SkipStep(apLoadGameBuffer, 6); break;
    case 1007: SkipStep(apLoadGameBuffer, 7); break;
    default:
        SaveGameWarning_char("Unknown global data type %u in FinishLoadGlobalData()", auiGlobalDataType);
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalData

// @f4 0x140ce5810  game/savegame/BGSSaveLoadGlobalData.cpp:483
namespace ns_BGSSaveLoadGlobalData_RevertGlobalData {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSLoadGameBuffer_dtor(void* self);
extern "C" void BGSSaveLoadGlobalData_RevertGlobalData_uint(uint32_t index, void* self, uint8_t flag);

extern "C" void BGSSaveLoadGlobalData_RevertGlobalData(bool abFullRevert)
{
    uint8_t buf[0x30];
    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0; i < 0xc; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData_uint(i, buf, abFullRevert);
    }
    BGSLoadGameBuffer_dtor(buf);

    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0x64; i < 0x76; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData_uint(i, buf, abFullRevert);
    }
    BGSLoadGameBuffer_dtor(buf);

    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0x3e8; i < 0x3f0; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData_uint(i, buf, abFullRevert);
    }
    BGSLoadGameBuffer_dtor(buf);
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobalData

// @f4 0x140ce58d0  game/savegame/BGSSaveLoadGlobalData.cpp:491
namespace ns_BGSSaveLoadGlobalData_RevertGlobalDataRange {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSSaveLoadGlobalData_RevertGlobalData_uint(uint32_t index, void* self, uint8_t flag);
extern "C" void BGSLoadGameBuffer_dtor(void* self);

extern "C" void BGSSaveLoadGlobalData_RevertGlobalDataRange(uint32_t auiStart, uint32_t auiEnd, bool abFullRevert)
{
    uint8_t loadGameBuffer[0x30];
    BGSLoadGameBuffer_ctor(loadGameBuffer);
    if (auiStart < auiEnd) {
        do {
            BGSSaveLoadGlobalData_RevertGlobalData_uint(auiStart, loadGameBuffer, abFullRevert);
            ++auiStart;
        } while (auiStart < auiEnd);
    }
    BGSLoadGameBuffer_dtor(loadGameBuffer);
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobalDataRange

// @f4 0x140ce5940  game/savegame/BGSSaveLoadGlobalData.cpp:501
namespace ns_BGSSaveLoadGlobalData_RevertGlobalData_uint {
struct RevertContext;
struct GlobalDataManager;
extern void SaveGameWarning_char(const char* message, ...);
extern GlobalDataManager* tes;
extern void TES_Revert(GlobalDataManager*, RevertContext*);
extern void BGSSaveLoadGlobalData_RevertGlobals();
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void ProcessLists_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void CombatManager_Revert(GlobalDataManager*, RevertContext*);
extern void UISaveLoadStaticData_Revert(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void BSInputEnableManager_Revert(GlobalDataManager*);
extern void BGSSaveLoadGlobalData_RevertEffects();
extern void MiscStatManager_Revert();
extern GlobalDataManager* Sky_GetInstance();
extern void Sky_Revert(GlobalDataManager*, RevertContext*);
extern void ActorCause_RevertActorCausesList(RevertContext*);
extern void TESAudio_Revert(RevertContext*);
extern void BGSLocation_RevertStaticData(RevertContext*);
extern void TESQuest_RevertStaticData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern void AttractionObjectLOSManager_Clear(GlobalDataManager*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void BGSStoryTeller_Revert(GlobalDataManager*, RevertContext*);
extern void TESForm_RevertUnloadedFormData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void AnimationObjects_ReleaseAnimationObjects(GlobalDataManager*);
extern GlobalDataManager* pDetectionManager;
extern void DetectionManager_Clear(GlobalDataManager*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void PlayerControls_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void MenuTopicManager_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern void BGSStoryEventManager_Revert(GlobalDataManager*, RevertContext*);
extern void IngredientItem_RevertSharedData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void BGSSceneFillerSingleton_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void BGSRangeFormationsSingleton_Revert(GlobalDataManager*, RevertContext*);
extern void RadioManager_Revert();
extern void ProcessLists_RevertTempEffects(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void GameVM_Revert(GlobalDataManager*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_VATS;
extern void VATS_SetMagicTimeSlowdown(GlobalDataManager*, float, float);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern void BGSSynchronizedAnimationManager_Revert(GlobalDataManager*);
extern GlobalDataManager* appMain;
extern void Main_Revert(GlobalDataManager*, RevertContext*);
extern void TESTopicInfo_RevertStaticData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_Explosion;
extern void Explosion_Manager_Revert(GlobalDataManager*);

bool BGSSaveLoadGlobalData_RevertGlobalData_uint(unsigned auiGlobalDataType, RevertContext* apLoadGameBuffer, bool abFullRevert) {
    switch (auiGlobalDataType) {
    case 2:
        TES_Revert(tes, apLoadGameBuffer);
        return true;
    case 3:
        if (!abFullRevert) return false;
        BGSSaveLoadGlobalData_RevertGlobals();
        return true;
    case 100:
        ProcessLists_Revert(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 101:
        CombatManager_Revert(BSTSingletonSDMBase_pinstanceS_CombatManager, apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_Revert(apLoadGameBuffer);
        return true;
    case 9:
        BSInputEnableManager_Revert(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
        return true;
    case 5:
        BGSSaveLoadGlobalData_RevertEffects();
        return true;
    case 0:
        MiscStatManager_Revert();
        return true;
    case 6:
        Sky_Revert(Sky_GetInstance(), apLoadGameBuffer);
        return true;
    case 103:
        ActorCause_RevertActorCausesList(apLoadGameBuffer);
        return true;
    case 7:
        TESAudio_Revert(apLoadGameBuffer);
        return true;
    case 105:
        BGSLocation_RevertStaticData(apLoadGameBuffer);
        return true;
    case 106:
        TESQuest_RevertStaticData(apLoadGameBuffer);
        return true;
    case 107:
        AttractionObjectLOSManager_Clear(BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager);
        return true;
    case 10:
        BGSStoryTeller_Revert(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apLoadGameBuffer);
        return true;
    case 11:
        TESForm_RevertUnloadedFormData(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects_ReleaseAnimationObjects(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        return true;
    case 104:
        DetectionManager_Clear(pDetectionManager);
        return true;
    case 109:
        PlayerControls_Revert(BSTSingletonSDMBase_pinstanceS_PlayerControls, apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager_Revert(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apLoadGameBuffer);
        return true;
    case 110:
        BGSStoryEventManager_Revert(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apLoadGameBuffer);
        return true;
    case 111:
        IngredientItem_RevertSharedData(apLoadGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_Revert(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton, apLoadGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_Revert(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, apLoadGameBuffer);
        return true;
    case 117:
        RadioManager_Revert();
        return true;
    case 1000:
        ProcessLists_RevertTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 1001:
        GameVM_Revert(BSTSingletonSDMBase_pinstanceS_GameVM);
        return true;
    case 1003:
        VATS_SetMagicTimeSlowdown(BSTSingletonSDMBase_pinstanceS_VATS, 0.0f, 1.0f);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_Revert(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager);
        return true;
    case 1005:
        Main_Revert(appMain, apLoadGameBuffer);
        return true;
    case 1006:
        TESTopicInfo_RevertStaticData(apLoadGameBuffer);
        return true;
    case 1007:
        Explosion_Manager_Revert(BSTSingletonSDMBase_pinstanceS_Explosion);
        return true;
    case 1:
    case 4:
    case 8:
    case 108:
    case 112:
    case 1002:
        return false;
    default:
        SaveGameWarning_char("Unknown global data type %u in RevertGlobalData()", auiGlobalDataType);
        return false;
    }
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobalData_uint

// @f4 0x140ce5d50  game/savegame/BGSSaveLoadGlobalData.cpp:564
namespace ns_BGSSaveLoadGlobalData_SaveLocationData {
class TESWorldSpace;

class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char *Buffer;
    unsigned iBufferSize, iBufferPosition;
    template <class T>
    void Save(const T *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(T)) {
            BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
            return;
        }
        T value = *source;
        unsigned end = iBufferPosition + sizeof(T);
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
    void Save(const NiPoint3 *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(NiPoint3)) {
            BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(NiPoint3), flags);
            return;
        }
        float x = source->x;
        float y = source->y;
        float z = source->z;
        unsigned end = iBufferPosition + sizeof(NiPoint3);
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        NiPoint3 *pDest = reinterpret_cast<NiPoint3 *>(Buffer + iBufferPosition);
        pDest->x = x;
        pDest->y = y;
        pDest->z = z;
        iBufferPosition = end;
    }
};

class TES {
public:
    char tesState[0x48];
    int iCurrentGridX;
    int iCurrentGridY;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void CheckBorderRegion();
};

struct SaveLoadManager {
    char managerState[0xfa0];
    unsigned uiNextID;
};

extern const TESWorldSpace *TES_GetWorldSpace(const TES *self);
extern const TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *self);
extern PlayerCharacter *pPlayer;
extern TES *tes;
extern SaveLoadManager *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveLoadGlobalData {
public:
    static void SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce5d50
void BGSSaveLoadGlobalData::SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer) {
    pPlayer->CheckBorderRegion();
    unsigned int uinextID = BSTSingletonSDMBase_pinstanceS_TESDataHandler->uiNextID;
    apSaveGameBuffer->Save(&uinextID, sizeof(uinextID));
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, reinterpret_cast<const TESForm *>(TES_GetWorldSpace(tes)), 0);
    int icurrentGridX = tes->iCurrentGridX;
    int icurrentGridY = tes->iCurrentGridY;
    apSaveGameBuffer->Save(&icurrentGridX, sizeof(icurrentGridX));
    apSaveGameBuffer->Save(&icurrentGridY, sizeof(icurrentGridY));
    const TESForm *playerLocation = reinterpret_cast<const TESForm *>(TESObjectREFR_GetWorldSpace(pPlayer));
    if (!playerLocation)
        playerLocation = reinterpret_cast<const TESForm *>(pPlayer->pParentCell);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, playerLocation, 0);
    NiPoint3 kPlayerPosition = pPlayer->data.Location;
    apSaveGameBuffer->Save(&kPlayerPosition, sizeof(kPlayerPosition));
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveLocationData

// @f4 0x140ce5ee0  game/savegame/BGSSaveLoadGlobalData.cpp:600
namespace ns_BGSSaveLoadGlobalData_LoadLocationData {
struct Position { float x, y, z; };
class TESForm {
public:
    virtual void Destroy();
    char formHeader[0xc];
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESWorldSpace : public TESForm {
public:
    char worldData[0x88 - sizeof(TESForm)];
    unsigned char worldFlags;
};
class TESObjectCELL : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    char referenceData[0x28 - sizeof(TESForm)];
    unsigned m_uiRefCount;
    char referenceState[0x8c];
    TESObjectCELL* pParentCell;
    Position rotation;
    unsigned transformFlags;
    Position position;
};
struct TES {
    char state[0x48];
    int iCurrentGridX, iCurrentGridY;
    char gridState[8];
    void* pInteriorCell;
};
struct SaveGameManager { char state[0x360]; unsigned flags; };
struct CellEvent { unsigned playerHandle, cellId, flags; };
struct BGSPlayerMusicChanger {
    virtual void Destroy();
    virtual void ProcessEvent(CellEvent* event, unsigned flags);
};
struct LoadBuffer;
struct DataHandler;
struct LocationManager;
extern TES* tes;
extern TESObjectREFR* pPlayer;
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SaveGameManager* pSaveLoadGame;
extern LocationManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern bool bEnableBorderRegion_uValue_str;
extern const char* sSaveGameSafeMarkerID_uValue_str;
extern unsigned BSUntypedPointerHandle_21_5_hNull;

void BGSLoadGameBuffer_LoadDataEndian(LoadBuffer*, void*, unsigned size, unsigned alignment);
void BGSLoadGameBuffer_LoadFormID(LoadBuffer*, unsigned* id);
TESForm* TESForm_GetFormByNumericID(unsigned id);
void TES_SetWorldSpace(TES*, TESWorldSpace*, bool);
void PlayerCharacter_PositionPlayer(TESObjectREFR*, Position*, Position*, TESObjectCELL*, bool);
void PlayerCharacter_PositionPlayerExterior(TESObjectREFR*, Position*, Position*, TESWorldSpace*, bool);
bool TESWorldSpace_GetHasBorderRegion(TESWorldSpace*);
bool TESWorldSpace_IsPointInBorderRegion(TESWorldSpace*, Position*);
bool TESWorldSpace_IsCoordValidForFixedWorld(TESWorldSpace*, Position*);
TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace*, unsigned grid);
void PlayerCharacter_ClearCellsIfTargetNotLoaded(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);
void TES_UpdateCurrentGridCell(TES*, Position*, unsigned, unsigned);
TESObjectCELL* TESDataHandler_GetCellFromCellCoord(DataHandler*, int x, int y, TESWorldSpace*, bool create);
void* TESObjectCELL_Get3D(TESObjectCELL*);
void TESObjectCELL_RemoveReference(TESObjectCELL*, TESObjectREFR*);
void TES_LeaveInterior(TES*, Position*);
BGSPlayerMusicChanger* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(unsigned* handle, TESObjectREFR*);
void TES_ClearAllCells(TES*, bool enable, bool force);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR*);
TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace*, int x, int y);
TESObjectCELL* TESDataHandler_NewCell(DataHandler*, int x, int y, unsigned flags, TESWorldSpace*);
void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL*, Position*, Position*, bool);
void DeferredDeleter_DeleteAll();
void NiObjectGarbage_ClearAll(unsigned);
void BGSDynamicPersistenceManager_RunQueuedTasks(LocationManager*);

static inline TESForm* ReadForm(LoadBuffer* buffer) {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &id);
    return TESForm_GetFormByNumericID(id);
}

static inline short GridCoordinate(float component) {
    float whole = static_cast<float>(static_cast<int>(component));
    if (!(component - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<short>(static_cast<int>(whole) >> 12);
}

void BGSSaveLoadGlobalData_LoadLocationData(LoadBuffer* apLoadGameBuffer)
{
    unsigned uinextID;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uinextID, 4, 4);
    TESWorldSpace* ptesWorldSpace = dynamic_cast<TESWorldSpace*>(ReadForm(apLoadGameBuffer));
    int icurrentGridX, icurrentGridY;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &icurrentGridX, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &icurrentGridY, 4, 4);
    TESForm* plocation = ReadForm(apLoadGameBuffer);
    Position playerLocation;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &playerLocation, sizeof(playerLocation), 4);
    if (plocation && plocation->cFormType == 0x3f) {
        if (ptesWorldSpace) TES_SetWorldSpace(tes, ptesWorldSpace, true);
        TESObjectCELL* cell = static_cast<TESObjectCELL*>(plocation);
        if (pPlayer->pParentCell != cell)
            PlayerCharacter_PositionPlayer(pPlayer, &playerLocation, &pPlayer->rotation, cell, false);
        tes->iCurrentGridX = icurrentGridX;
        tes->iCurrentGridY = icurrentGridY;
    } else {
        if (plocation && plocation->cFormType == 0x4a) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(plocation);
            if (ptesWorldSpace) {
                TES_SetWorldSpace(tes, ptesWorldSpace, true);
                tes->pInteriorCell = 0;
                if (ptesWorldSpace->worldFlags & 0x40) {
                    tes->iCurrentGridX = 0x7fffffff;
                    tes->iCurrentGridY = 0x7fffffff;
                }
            }
            if (!TESWorldSpace_GetHasBorderRegion(world) || !bEnableBorderRegion_uValue_str ||
                (TESWorldSpace_IsPointInBorderRegion(world, &playerLocation) && TESWorldSpace_IsCoordValidForFixedWorld(world, &playerLocation))) {
                PlayerCharacter_ClearCellsIfTargetNotLoaded(pPlayer, TESWorldSpace_GetCellFromKey(world,
                    (static_cast<unsigned>(icurrentGridX) << 16) | static_cast<unsigned short>(icurrentGridY)), world);
                TES_SetWorldSpace(tes, world, true);
                Position origin = { float(static_cast<short>(icurrentGridX) * 4096),
                    float(static_cast<short>(icurrentGridY) * 4096), 0.0f };
                TES_UpdateCurrentGridCell(tes, &origin, 0, 0);
                short x = GridCoordinate(playerLocation.x);
                short y = GridCoordinate(playerLocation.y);
                TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, x, y, world, false);
                if (!cell || !TESObjectCELL_Get3D(cell)) {
                    if (pPlayer->pParentCell) TESObjectCELL_RemoveReference(pPlayer->pParentCell, pPlayer);
                    TES_LeaveInterior(tes, &origin);
                    cell = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, x, y, world, true);
                }
                if (cell) {
                    BGSPlayerMusicChanger* queue = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
                    unsigned cellId = cell->iFormID;
                    unsigned handle;
                    if (pPlayer && !(pPlayer->m_uiRefCount & 0x3ff))
                        handle = BSUntypedPointerHandle_21_5_hNull;
                    else {
                        unsigned playerHandle;
                        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&playerHandle, pPlayer);
                        handle = playerHandle;
                    }
                    CellEvent event = { handle, cellId, 0 };
                    queue->ProcessEvent(&event, 0);
                    pSaveLoadGame->flags |= 0x20;
                    PlayerCharacter_PositionPlayer(pPlayer, &playerLocation, &pPlayer->rotation, cell, false);
                    pSaveLoadGame->flags &= ~0x20;
                    goto finished;
                }
            }
        }
        pSaveLoadGame->flags |= 0x40;
        if (pPlayer->pParentCell) TESObjectCELL_RemoveReference(pPlayer->pParentCell, pPlayer);
        TES_ClearAllCells(tes, false, false);
        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(strtol(sSaveGameSafeMarkerID_uValue_str, 0, 16)));
        if (pref) {
            Position start = { pref->position.x, pref->position.y, pref->position.z };
            Position rotation = { pref->rotation.x, pref->rotation.y, pref->rotation.z };
            TESObjectCELL* cell = pref->pParentCell;
            TESWorldSpace* world = TESObjectREFR_GetWorldSpace(pref);
            if (world) {
                PlayerCharacter_PositionPlayerExterior(pPlayer, &start, &rotation, world, true);
                goto finished;
            }
            if (cell) {
                PlayerCharacter_PositionPlayer(pPlayer, &start, &rotation, cell, true);
                goto finished;
            }
        }
        TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(0x3c));
        if (world) {
            TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, 0);
            if (!cell) cell = TESWorldSpace_LoadCell(world, 0, 0);
            if (!cell) cell = TESDataHandler_NewCell(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0, 0, 0, world);
            if (cell) {
                Position rotation;
                TESObjectCELL_GetCOCPlacementInfo(cell, &playerLocation, &rotation, true);
                PlayerCharacter_PositionPlayer(pPlayer, &playerLocation, &rotation, cell, false);
            }
        }
    }
finished:
    TES_ClearAllCells(tes, true, false);
    DeferredDeleter_DeleteAll();
    NiObjectGarbage_ClearAll(0);
    BGSDynamicPersistenceManager_RunQueuedTasks(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadLocationData

// @f4 0x140ce6480  game/savegame/BGSSaveLoadGlobalData.cpp:816
namespace ns_BGSSaveLoadGlobalData_SaveGlobals {
// Reads a value from the object (BGSSaveGameBuffer_StartVariableSizedValue), asks the manager in BSTSingletonSDMBase_pinstanceS_TESDataHandler for entry 0xb about the object
// (the answer comes back in a small request struct), then passes both on to BGSSaveGameBuffer_SaveVariableSizedValue_2. Real names unknown.

struct Object;
struct Manager;

struct Request
{
    Object* apSaveGameBuffer;   // 00
    uint32_t uiSaveGameCount;           // 08
};

extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Object* object);
void TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor(Manager* manager, uint32_t kind, Request* request);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Object* object, uint32_t result, uint32_t value);

void BGSSaveLoadGlobalData_SaveGlobals(Object* apSaveGameBuffer)
{
    uint32_t uisaveGameBufferPos = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    uint32_t result;
    {
        Request func;
        func.apSaveGameBuffer = apSaveGameBuffer;
        func.uiSaveGameCount = 0;
        TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor(BSTSingletonSDMBase_pinstanceS_TESDataHandler, GLOB_ID, &func);
        result = func.uiSaveGameCount;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, result, uisaveGameBufferPos);
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobals

// @f4 0x140ce6800  game/savegame/BGSSaveLoadGlobalData.cpp:913
namespace ns_BGSSaveLoadGlobalData_RevertGlobals {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESGlobal;

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap::AddForm)
class BGSConstructFormsInAllFilesMap
{
public:
    void AddForm(TESForm* apForm, unsigned int auiFile) throw();
};

// src: reasoned (the save/load manager: the forms-in-all-files map at 0x1a8)
class BGSSaveLoadGame
{
public:
    char cData[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsInAllFilesMap;   // 0x1a8
};

// src: reasoned (the data handler: the globals at 0x170)
class TESDataHandler
{
public:
    char cData[0x170];
    BSTArray<TESGlobal*> kGlobals;   // 0x170
};

extern BGSSaveLoadGame* pSaveLoadGame;   // the save/load manager
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // the data handler

class BGSSaveLoadGlobalData
{
protected:
    static void RevertGlobals();
};

// Re-registers every global with the forms-in-all-files map.
// src: PC_PDB_2019 0x140ce6800
void BGSSaveLoadGlobalData::RevertGlobals()
{
    ScopedMemoryContext kContext(0x58);
    BGSConstructFormsInAllFilesMap* pMap = &pSaveLoadGame->kConstructFormsInAllFilesMap;
    if (pMap)
    {
        const BSTArray<TESGlobal*>& rGlobals = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kGlobals;
        for (BSTArray<TESGlobal*>::const_iterator it = rGlobals.begin(), itEnd = rGlobals.end(); it != itEnd; ++it)
        {
            TESGlobal* pGlobal = *it;
            if (pGlobal)
                pMap->AddForm(reinterpret_cast<TESForm*>(pGlobal), 0);
        }
    }
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobals

// @f4 0x140ce68d0  game/savegame/BGSSaveLoadGlobalData.cpp:928
namespace ns_BGSSaveLoadGlobalData_SaveEffects {
class BGSSaveGameBuffer;
extern unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *self);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
};

class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
  virtual ~ImageSpaceModifierInstance();
  virtual void DeleteThis(); virtual void GetRTTI(); virtual void v18(); virtual void v20(); virtual void IsSwitchNode();
  virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
  virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
  virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
  virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
  virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void IsExpired();
  virtual void Apply(); virtual void PrintInfo();
  virtual ImageSpaceModifierInstanceForm *IsForm();
  char pad08[0x10 - 0x08];
  float fStrength;   // +0x10
  char pad14[0x20 - 0x14];
  float fAge;        // +0x20
  unsigned uiFlags;  // +0x24
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
  TESForm *pImageSpaceMod;    // +0x28
};

class ImageSpaceManager {
public:
  char pad[0xa0];
  BSSimpleList<ImageSpaceModifierInstance *> kActiveEffects;  // +0xa0
};
extern ImageSpaceManager *tes;
extern float ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern float ImageSpaceModifierInstanceForm_fCrossFadeDuration;

class BGSSaveLoadGlobalData {
protected:
  static void SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce68d0
void BGSSaveLoadGlobalData::SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer)
{
  unsigned uicount = 0;
  unsigned uicountPosition = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
  for (BSSimpleList<ImageSpaceModifierInstance *> *plist = &tes->kActiveEffects; plist; plist = plist->m_pkNext) {
    ImageSpaceModifierInstance *pmod = plist->m_item;
    if (pmod && !(pmod->uiFlags & ::ImageSpaceModifierInstance::PERMANENT)) {
      ImageSpaceModifierInstanceForm *pinstanceForm = pmod->IsForm();
      if (pinstanceForm) {
        float fstrength = pinstanceForm->fStrength;
        apSaveGameBuffer->Save(&fstrength, sizeof(fstrength));
        float fimodAge = pinstanceForm->fAge;
        apSaveGameBuffer->Save(&fimodAge, sizeof(fimodAge));
        unsigned uiflags = pinstanceForm->uiFlags;
        apSaveGameBuffer->Save(&uiflags, sizeof(uiflags));
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pinstanceForm->pImageSpaceMod, 0);
        ++uicount;
      }
    }
  }
  BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, uicount, uicountPosition);
  apSaveGameBuffer->Save(&ImageSpaceModifierInstanceForm_fCrossFadeAge, 4);
  apSaveGameBuffer->Save(&ImageSpaceModifierInstanceForm_fCrossFadeDuration, 4);
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveEffects

// @f4 0x140ce6a90  game/savegame/BGSSaveLoadGlobalData.cpp:969
namespace ns_BGSSaveLoadGlobalData_LoadEffects {
class BGSLoadGameBuffer;
struct ImageSpaceModifierInstanceForm;

struct ImageSpaceModifierInstanceForm
{
    uint8_t pad0[0x20];
    float fAge; // +0x20
    int uiFlags; // +0x24
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESImageSpaceModifier_RTTI_Type_Descriptor[];
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeDuration[];
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeAge[];
void* TESForm_GetFormByNumericID(int);
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm*);
void* ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm*);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* RTDynamicCast(void*, int, void*, void*, int);

void BGSSaveLoadGlobalData_LoadEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uiextraCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    {
        int fstrength;
        int fage;
        unsigned int uiflags;
        int tmp4;
        if (uiextraCount != 0)
        {
            unsigned __int64 cur = uiextraCount;
            do
            {
                fstrength = 0;
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fstrength, 4, 4);
                fage = 0;
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fage, 4, 4);
                uiflags = 0;
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiflags, 4, 4);
                tmp4 = 0;
                BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &tmp4);
                void* result6 = TESForm_GetFormByNumericID(tmp4);
                void* pmod = RTDynamicCast(result6, 0, TESForm_RTTI_Type_Descriptor, TESImageSpaceModifier_RTTI_Type_Descriptor, 0);
                if (pmod != 0)
                {
                    ImageSpaceModifierInstanceForm* pinstance = (ImageSpaceModifierInstanceForm*)(ImageSpaceModifierInstanceForm_Trigger(pmod, (*(float*)&fstrength), 0));
                    if (pinstance != 0)
                    {
                        pinstance->fAge = (*(float*)&fage);
                        pinstance->uiFlags = uiflags;
                        if ((uiflags & 2) != 0)
                        {
                            ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(pinstance);
                        }
                        if ((uiflags & 4) != 0)
                        {
                            ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(pinstance);
                        }
                    }
                }
                cur = cur - 1;
            } while ((cur) != 0);
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, ImageSpaceModifierInstanceForm_fCrossFadeAge, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, ImageSpaceModifierInstanceForm_fCrossFadeDuration, 4, 4);
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadEffects

// @f4 0x140ce6d70  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void UpdateFromExternalAlias() = 0;
};

// BGSSaveLoadGlobalData_lambda_1f14cd2c_operator_call: notify the optional object, then report success.
int BGSSaveLoadGlobalData_lambda_1f14cd2c_operator_call(void* self, Owner6* apAlias)
{
    if (apAlias) apAlias->UpdateFromExternalAlias();
    return 1;
}

// @f4 0x140ce6da0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSaveLoadGlobalData_lambda_1f14cd2c_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140ce6de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_0c791da3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalData_lambda_0c791da3_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_0c791da3_operator_call

// @f4 0x140ce6e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_44d266a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalData_lambda_44d266a9_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_44d266a9_operator_call

// @f4 0x140ce6ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_a500873d_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_NiNode(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool BGSSaveLoadGlobalData_lambda_a500873d_operator_call(const layout::BSResource_RHandleType_Entry_NiNode* object);
};

bool LocalVisitor::BGSSaveLoadGlobalData_lambda_a500873d_operator_call(const layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    if (aHandle->pEntry != NULL)
    {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->handles, aHandle->pEntry, id);
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_a500873d_operator_call

// @f4 0x140ce6f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadGlobalData_lambda_e59b3065_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_operator_call

// @f4 0x140ce6f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadGlobalData_lambda_e59b3065_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_helper_func_cdecl

// @f4 0x140ce6fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_d992606e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_operator_call

// @f4 0x140ce7030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_d992606e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_helper_func_cdecl

// @f4 0x140ce70d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_da37b124_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_operator_call

// @f4 0x140ce7120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_da37b124_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_helper_func_cdecl

// @f4 0x140ce7180  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESGlobal_BGSSaveLoadGlobalData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESGlobal_BGSSaveLoadGlobalData(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140ce71a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESGlobal_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESGlobal_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESGlobal_BSIntToType

// @f4 0x140ce71c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_TESGlobal_ptr_bool {
    uint64_t Key;
    uint64_t value;
    BSTScatterTableEntry_TESGlobal_ptr_bool* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_TESGlobal_ptr_bool* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_TESGlobal_ptr_bool* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_TESGlobal_ptr_bool* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_TESGlobal_ptr_bool* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_TESGlobal_ptr_bool* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_TESGlobal_ptr_bool), pfree, sizeof(BSTScatterTableEntry_TESGlobal_ptr_bool));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce7290  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddToGlobalsMapFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int AddToGlobalsMapFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && AddToGlobalsMapFunctor_operator_call(arFunc, pform) == BSContainer::Stop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddToGlobalsMapFunctor

// @f4 0x140ce7300  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};



// The forms built in every file.  src: modding community (Buffout 4 PDB, name)
class BGSConstructFormsInAllFilesMap {
public:
    // BGSConstructFormsInAllFilesMap::AddForm  // src: modding community (Buffout 4 PDB)
    void BGSConstructFormsInAllFilesMap_AddForm(TESForm* form, uint32_t fileIndex);
};

namespace {
// Adds each global to the map of forms built in every file.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct RevertGlobalsFunctor {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        map->BGSConstructFormsInAllFilesMap_AddForm(form, 0);
        return BSContainer::kContinue;
    }

    BGSConstructFormsInAllFilesMap* map;
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::RevertGlobalsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor<RevertGlobalsFunctor>(ENUM_FORM_ID type, RevertGlobalsFunctor& functor)
{
    for (TESForm*& form : pFormArrayA[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor

// @f4 0x140ce7370  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor {
class TESFile;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};

struct BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class TESObjectList;
template <class Char, int N, class Policy>
class BSStringT
{
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class TESGlobal : public TESForm
{
public:
    // Names inferred from the editor ID and float value record chunks.
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    float fValue;
    bool IsConstant() const { return (iFormFlags & 0x40) != 0; } // name inferred
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm*, unsigned);
    // Inline writers (names and the multi-value path inferred; the multi-value path folds away here).
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);

    void SaveData(const float* values, unsigned length, unsigned version)
    {
        if (length == 1) {
            float value = *values;
            unsigned end = uiPosition + sizeof(value);
            if (end > uiCapacity)
                ExpandBuffer(end);
            *reinterpret_cast<float*>(pBuffer + uiPosition) = value;
            uiPosition = end;
        } else {
            SaveDataEndian(values, length, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(unsigned);
    // Field names inferred from buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

namespace
{
    struct SaveGlobalsFunctor
    {
        // Names inferred from the form write and saved-record count.
        BGSSaveGameBuffer* pBuffer;
        unsigned uiCount;

        void operator()(TESForm* form)
        {
            TESGlobal* global = static_cast<TESGlobal*>(form);
            if (global && !global->IsConstant()) {
                pBuffer->SaveFormID(global, 0);
                float value = global->fValue;
                pBuffer->SaveData(&value, 1, 0);
                ++uiCount;
            }
        }
    };
}

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140ce7370
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, SaveGlobalsFunctor&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor

// @f4 0x140ce7430  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESGlobal_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct BSTScatterTableEntry_TESGlobal_ptr_bool {
    uint64_t key;
    uint64_t val;
    BSTScatterTableEntry_TESGlobal_ptr_bool* pNext;
};
struct BSTScatterTableBase {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_TESGlobal_ptr_bool* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_TESGlobal_BSTScatterTableScrapAllocator(BSTScatterTableBase* m, DestroyFn aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry_TESGlobal_ptr_bool* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->val);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce74d0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESImageSpaceModifier {
// src: RTTI
class TESImageSpaceModifier : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESImageSpaceModifier; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESImageSpaceModifier(Reader* reader, TESImageSpaceModifier** arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(reader, &iformID);
    *arpForm = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESImageSpaceModifier

// @f4 0x140ce7530  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_TESGlobal_ptr_bool
{
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_TESGlobal_ptr_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESGlobal_ptr_bool* pTerminator;
};

extern BSTScatterTableEntry_TESGlobal_ptr_bool* BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(BSTScatterTableKernel* table, BSTScatterTableEntry_TESGlobal_ptr_bool* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_TESGlobal_ptr_bool* entry, BSTScatterTableEntry_TESGlobal_ptr_bool* next, const uint64_t* key, const uint8_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_TESGlobal_ptr_bool* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_TESGlobal_ptr_bool* start, const uint64_t* key)
{
    BSTScatterTableEntry_TESGlobal_ptr_bool* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_TESGlobal_ptr_bool* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_TESGlobal_ptr_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_TESGlobal_ptr_bool* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_TESGlobal_ptr_bool* pentry = BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_TESGlobal_ptr_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140ce76a0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TESGlobal_bool(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESGlobal_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESGlobal_bool(table);
    }
}

// @f4 0x140ce7730  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_TESGlobal_bool_ctor {
extern const char BSTScatterTableKernel_deadbeef_TESGlobal_bool[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_TESGlobal_ptr_bool {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_TESGlobal_ptr_bool* BSTDefaultScrapScatterTable_TESGlobal_bool_ctor(BSTDefaultScrapScatterTable_TESGlobal_ptr_bool* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_TESGlobal_bool_ctor

// @f4 0x140ce7790  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_TESGlobal {
struct MemoryManager;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TESGlobal_bool;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_TESGlobal(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    self->unk0c = 0;
    self->unk10 = 0;
    self->uiLastFree = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((MemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_TESGlobal

// @f4 0x140ce77f0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_TESGlobal {
extern const char BSTScatterTableKernel_deadbeef_TESGlobal_bool[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_TESGlobal(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_TESGlobal

// @f4 0x140ce78c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_TESGlobal {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

void* BSTScatterTableScrapAllocator_ctor_TESGlobal(BSTScatterTableScrapAllocator* apArg1)
{
    apArg1->pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_TESGlobal

// @f4 0x140ce7900  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_TESGlobal_bool_ctor {
struct MemoryManager;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TESGlobal_bool;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_TESGlobal_bool_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    self->unk0c = 0;
    self->unk10 = 0;
    self->uiLastFree = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((MemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_TESGlobal_bool_ctor

// @f4 0x140ce79f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESGlobal_bool {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_TESGlobal_bool(BSTScatterTableBase* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        for (uint32_t remaining = table->uiSize; remaining-- != 0;) {
            if (entry->field_10) {
                BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool(entry, &entry->field_08);
                entry->field_10 = 0;
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESGlobal_bool

// @f4 0x140ce7b50  game/savegame/BGSSaveLoadGlobalData.cpp:831
namespace ns_AddToGlobalsMapFunctor_operator_call {
// src: reasoned name; a stored pointer and its collision chain.
struct PointerTableEntry {
    void* value;
    PointerTableEntry* next;
};

// src: reasoned name; storage used by the insertion and growth operations.
struct PointerTable {
    uint64_t hashPolicy;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t freeOffset;
    uint32_t generation;
    void* pThreadScrapHeap;
    void* pTable;
};

// src: reasoned name; the table follows the owning object's header.
struct PointerTableOwner {
    uint64_t header;
    PointerTable table;
};

// src: reasoned name; indirect access to the table owner.
struct PointerTableHandle {
    PointerTableOwner* rGlobalsMap;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* value, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(PointerTable* table, void* entries, uint32_t hash,
                         PointerTableEntry* value, bool* insert, bool* position);
extern void BSTScatterTableBase_Rehash_TESGlobal_bool(PointerTable* table);

// src: reasoned name; inserts a non-null pointer, growing the table as needed.
uint32_t AddToGlobalsMapFunctor_operator_call(PointerTableHandle* handle, void* value)
{
    PointerTableEntry pglobal;
    pglobal.value = value;
    if (value) {
        PointerTable* table = &handle->rGlobalsMap->table;
        bool insert = true;
        uint32_t hashValue;
        bool position;
        BSCRC32_GenerateCRC_uint64(&hashValue, value, 0);
        uint32_t hash = hashValue;
        while (!BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->pTable, hash, &pglobal, &insert, &position)) {
            BSTScatterTableBase_Rehash_TESGlobal_bool(table);
        }
    }
    return true;
}
}   // namespace ns_AddToGlobalsMapFunctor_operator_call

// @f4 0x140ce7c20  game/savegame/BGSSaveLoadGlobalData.cpp:898
namespace ns_RevertGlobalsFunctor_operator_call {
void BGSConstructFormsInAllFilesMap_AddForm(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RevertGlobalsFunctor_operator_call(char* arg0, void* apForm)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    BGSConstructFormsInAllFilesMap_AddForm(value1, apForm, 0);
    return BSContainer::Continue;
}
}   // namespace ns_RevertGlobalsFunctor_operator_call

// @f4 0x140ce7c40  game/savegame/BGSSaveLoadGlobalData.cpp:796
namespace ns_SaveGlobalsFunctor_operator_call {
struct Object
{
    uint8_t pad0[0x10]; // +0x0
    uint32_t iFormFlags; // +0x10
    uint8_t pad14[0x1c]; // +0x14
    float fvalue; // +0x30
};

struct Buffer
{
    uint8_t pad0[8]; // +0x0
    void* data; // +0x8
    uint32_t iBufferSize; // +0x10
    uint32_t iBufferPosition; // +0x14
};

struct Functor
{
    Buffer* apSaveGameBuffer; // +0x0
    uint32_t uiSaveGameCount; // +0x8
};

struct FloatHolder
{
    volatile float value; // +0x0
};

void BGSSaveGameBuffer_SaveFormID_TESForm(Buffer*, void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

int SaveGlobalsFunctor_operator_call(Functor* self, Object* apForm)
{
    unsigned int rawflags = apForm->iFormFlags;
    unsigned int shifted = rawflags >> (unsigned char)6;
    unsigned char bit = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (bit == 0)
    {
        BGSSaveGameBuffer_SaveFormID_TESForm(self->apSaveGameBuffer, apForm, 0);
        float fvalue = apForm->fvalue;
        FloatHolder holder;
        holder.value = fvalue;
        Buffer* buffer = self->apSaveGameBuffer;
        uint32_t newpos = buffer->iBufferPosition + 4;
        if (newpos > buffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, (int)newpos);
        uint32_t pos = buffer->iBufferPosition;
        *(float*)(pos + (uintptr_t)buffer->data) = fvalue;
        buffer->iBufferPosition = newpos;
        ++self->uiSaveGameCount;
    }
    return BSContainer::Continue;
}
}   // namespace ns_SaveGlobalsFunctor_operator_call

// @f4 0x140ce7cc0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESGlobal_bool(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140ce7ea0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<TESGlobal*, bool>: one slot of the hash table.
struct TESGlobalBoolEntry {
    void* Key;
    bool Value;
    TESGlobalBoolEntry* pNext;
};

// BSTScatterTableKernel for keys TESGlobal* and values bool: the counts of a hash table.
struct TESGlobalBoolEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESGlobalBoolEntry* GetNewEntry(TESGlobalBoolEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESGlobalBoolEntry* TESGlobalBoolEntryKernel::GetNewEntry(TESGlobalBoolEntry* apTable)
{
    TESGlobalBoolEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x140ce7f40  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESGlobal_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESGlobal_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESGlobal_Hash

// @f4 0x140ce7fb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool(TESGlobal* const&, const bool&)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool

// @f4 0x140ce7fc0  shared/tesforms/world/ImageSpaceModifierInstance.h:72
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long spTarget;
    float fAge;
};

float ImageSpaceModifierInstance_QAge(C* self)
{
    return self->fAge;
}

// @f4 0x140ce7fd0  shared/tesforms/world/ImageSpaceModifierInstance.h:101
struct UnknownRecord
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    float fStrength;
    int unk14;
    int unk18;
    int unk1c;
    float fAge;
    int uiFlags;
};
int ImageSpaceModifierInstance_QFlags(const UnknownRecord* record)
{
    return record->uiFlags;
}

// @f4 0x140ce7fe0  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged; the identity accessor.
void* BSTScatterTableDefaultKVStorage_TESGlobal_bool_QKey(void* object)
{
    return object;
}

// @f4 0x140ce7ff0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_TESGlobal_bool_BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}

// @f4 0x140ce8000  shared/tesforms/world/ImageSpaceModifierInstance.h:95
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool ImageSpaceModifierInstance_QPermanent(const Record* record)
{
    return record->flag;
}

// @f4 0x140ce8010  shared/tesforms/world/ImageSpaceModifierInstance.h:66
struct Self {
    void* f000; void* f008;
    float fStrength;
};

// src: reasoned - field accessor at offset 0x10
float ImageSpaceModifierInstance_QStrength(Self* self)
{
    return self->fStrength;
}

// @f4 0x140ce8020  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool {
extern char BSTScatterTableKernel_deadbeef_TESGlobal_bool;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool() const
{
    return &BSTScatterTableKernel_deadbeef_TESGlobal_bool;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool

// @f4 0x140ce8030  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESGlobal_bool_QValue {
struct BSTScatterTableDefaultKVStorage_TESGlobal_ptr_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableDefaultKVStorage_TESGlobal_bool_QValue(BSTScatterTableDefaultKVStorage_TESGlobal_ptr_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESGlobal_bool_QValue

// @f4 0x140ce8040  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESGlobal_bool {
struct BSTScatterTableEntry_TESGlobal_ptr_bool {
    uint64_t Key;
    uint8_t Value;
};

void* BSTScatterTableEntry_QValue_TESGlobal_bool(BSTScatterTableEntry_TESGlobal_ptr_bool* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESGlobal_bool

// @f4 0x140ce8050  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESGlobal_bool {
// Element of the hashed array (0x18 bytes).
struct BSTScatterTableEntry_TESGlobal_ptr_bool {
    void* Key;
    void* f08;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    BSTScatterTableEntry_TESGlobal_ptr_bool* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_TESGlobal_bool();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal(BSTScatterTableBase*, BSTScatterTableEntry_TESGlobal_ptr_bool*, int, BSTScatterTableEntry_TESGlobal_ptr_bool*);
extern void ScrapHeap_Deallocate(void*, void*);

void BSTScatterTableBase::BSTScatterTableBase_Rehash_TESGlobal_bool()
{
    uint32_t count = uiSize;
    BSTScatterTableEntry_TESGlobal_ptr_bool* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    BSTScatterTableEntry_TESGlobal_ptr_bool* data = (BSTScatterTableEntry_TESGlobal_ptr_bool*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(BSTScatterTableEntry_TESGlobal_ptr_bool), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        BSTScatterTableEntry_TESGlobal_ptr_bool* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_TESGlobal_ptr_bool* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESGlobal_bool

// @f4 0x140ce8120  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESGlobal_BSTDefaultScrapScatterTable {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESGlobal_BSTDefaultScrapScatterTable(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESGlobal_BSTDefaultScrapScatterTable

// @f4 0x140ce8170  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESGlobal_BSTScatterTableScrapAllocator {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESGlobal_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce8190  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESGlobal_BSTScatterTableScrapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESGlobal_BSTScatterTableScrapAllocator(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce8200  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal

// @f4 0x140ce8350  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESGlobal {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESGlobal_bool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESGlobal(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESGlobal_bool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESGlobal

// @f4 0x142a9c560  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData

// @f4 0x142a9c590  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadGlobalData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9c5a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData

// @f4 0x142a9c5b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData);
}

// @f4 0x142a9c5c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData

// @f4 0x142a9c5d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData

// @f4 0x142a9c5e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData

// @f4 0x142a9c5f0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData

// @f4 0x142a9c610  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData

// @f4 0x142a9c630  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c650  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c670  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData

// @f4 0x142a9c690  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c6b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData {

extern FixedString BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
extern void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData();
FixedString* BSFixedString_ctor(FixedString* destination);
int atexit_atonexit(void (*cleanup)());

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData

// @f4 0x142a9c6d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c6f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData

// @f4 0x142a9c710  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData

// @f4 0x142a9c730  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData {
void BSFixedString_ctor(void* dst);
void atexit_atonexit(void* target);

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
extern unsigned char atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData;

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData

// @f4 0x142a9c750  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c770  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData);
}

// @f4 0x142a9c790  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSaveLoadGlobalData {
extern float DEG_1_BGSSaveLoadGlobalData;
extern float DEG_15_BGSSaveLoadGlobalData;

void init_DEG_15_BGSSaveLoadGlobalData()
{
	DEG_15_BGSSaveLoadGlobalData = 15.0f * DEG_1_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadGlobalData

// @f4 0x142a9c7b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSaveLoadGlobalData {
extern float DEG_TO_RAD_BGSSaveLoadGlobalData;
extern float DEG_1_BGSSaveLoadGlobalData;

void init_DEG_1_BGSSaveLoadGlobalData()
{
    DEG_1_BGSSaveLoadGlobalData = DEG_TO_RAD_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadGlobalData

// @f4 0x142a9c7d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadGlobalData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadGlobalData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadGlobalData, 0);
}

// @f4 0x142a9c7e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGlobalData {
extern float fHk2BSScaleSC_BGSSaveLoadGlobalData;
extern float fBS2HkScaleSC_BGSSaveLoadGlobalData;

void init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGlobalData()
{
    fBS2HkScaleSC_BGSSaveLoadGlobalData = 1.0f / fHk2BSScaleSC_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGlobalData

// @f4 0x142a9c800  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData {
extern float DEG_15_BGSSaveLoadGlobalData;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData = DEG_15_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData

// @f4 0x142a9c820  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadGlobalData {
extern float DEG_1_BGSSaveLoadGlobalData;
extern float fSmallAngleS_BGSSaveLoadGlobalData;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadGlobalData()
{
    fSmallAngleS_BGSSaveLoadGlobalData = DEG_1_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadGlobalData

// @f4 0x142a9c840  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGlobalData {
extern float DEG_1_BGSSaveLoadGlobalData;
extern float fSmallAngleSpeedS_BGSSaveLoadGlobalData;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGlobalData()
{
    fSmallAngleSpeedS_BGSSaveLoadGlobalData = DEG_1_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGlobalData

// @f4 0x142a9c860  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSSaveLoadGlobalData;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSSaveLoadGlobalData, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c890  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData {
extern unsigned char sEmptyStateNameC_BGSSaveLoadGlobalData[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData();

void init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSSaveLoadGlobalData, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c8c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSSaveLoadGlobalData;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSSaveLoadGlobalData, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c8f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSSaveLoadGlobalData;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSSaveLoadGlobalData, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c920  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData {
extern unsigned char sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c950  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGlobalData {
extern float fBS2HkScaleSC_BGSSaveLoadGlobalData;
extern float vBS2HkScaleSC_BGSSaveLoadGlobalData;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadGlobalData;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadGlobalData;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGlobalData()
{
	vBS2HkScaleSC_BGSSaveLoadGlobalData = fBS2HkScaleSC_BGSSaveLoadGlobalData;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadGlobalData = fBS2HkScaleSC_BGSSaveLoadGlobalData;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadGlobalData = fBS2HkScaleSC_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGlobalData

// @f4 0x142a9c980  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGlobalData {
extern float fHk2BSScaleSC_BGSSaveLoadGlobalData;
extern float vHk2BSScaleSC_BGSSaveLoadGlobalData;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadGlobalData;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadGlobalData;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGlobalData()
{
	vHk2BSScaleSC_BGSSaveLoadGlobalData = fHk2BSScaleSC_BGSSaveLoadGlobalData;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadGlobalData = fHk2BSScaleSC_BGSSaveLoadGlobalData;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadGlobalData = fHk2BSScaleSC_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGlobalData

// @f4 0x142bd7fe0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData

// @f4 0x142bd8040
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData()
{
}

// @f4 0x142bd8050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData

// @f4 0x142bd8060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData

// @f4 0x142bd8070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData

// @f4 0x142bd8080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData

// @f4 0x142bd8090
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData

// @f4 0x142bd80a0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData

// @f4 0x142bd80b0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd80c0
namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd80d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData

// @f4 0x142bd80e0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd80f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8100
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd8110
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8120
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData

// @f4 0x142bd8130
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8140
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bd8150
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8160
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sBaseObjectNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData

// @f4 0x142bd8170
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sEmptyStateNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData

// @f4 0x142bd8180
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sSelfVarNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData

// @f4 0x142bd8190
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sStateVarNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData

// @f4 0x142bd81a0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData
