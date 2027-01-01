// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "shared/BGSLoadFormData.h"
#include "ENUM_FORM_ID.h"
#include "types/BGSSaveLoadFile.h"
#include "types/BGSSaveLoadFormIDMap.h"
#include "types/BGSSaveLoadHistory.h"

// @f4 0x140cdb990  game/savegame/BGSSaveLoadGame.cpp:59
namespace ns_BGSSaveLoadGame_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the save game's maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_Actor;
extern uint32_t BSTScatterTableKernel_deadbeef;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};
// The save game's form ID maps.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadFormIDMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadFormIDMap();
    ~BGSSaveLoadFormIDMap();
    void* data00;
    uint8_t pad08[0x60];
};
// The references a save game holds.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadReferencesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadReferencesMap();
    ~BGSSaveLoadReferencesMap();
    void* data00;
    uint8_t pad08[0x90];
};
// The forms to rebuild from every file.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSReconstructFormsInAllFilesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSReconstructFormsInAllFilesMap();
    ~BGSReconstructFormsInAllFilesMap();
    void* data00;
    uint8_t pad08[0x78];
};
// The queued sub-buffers of a save.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadQueuedSubBufferMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadQueuedSubBufferMap();
    ~BGSSaveLoadQueuedSubBufferMap();
    void* data00;
    uint8_t pad08[0x88];
};
// The save game's history.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadHistory {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadHistory();
    ~BGSSaveLoadHistory();
    void* data00;
    uint8_t pad08[0x10];
};
// The changed forms of a save game.  src: PC_PDB_2019 (class name)
class BGSSaveLoadChangesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadChangesMap();
    ~BGSSaveLoadChangesMap();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    void* data00;
    uint8_t pad08[0x30];
};

// The files a save game was made with: full and small (light) files.  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4)
struct TESFileCollection {
    SaveArray files;        // +00
    SaveArray smallFiles;   // +18
};

// A save game being written or read.  src: PC_PDB_2019 (class name and layout)
class BGSSaveLoadGame {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadGame();

    TESFileCollection SavedFiles;                                  // +000
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;                      // +030
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_Actor> QueuedInitPackageLocationsActorMap; // +098  (uint32_t to an actor handle)
    SaveArray QueuedMoveToEditorLocationArray;                     // +0C8  (of reference handles)
    BGSSaveLoadReferencesMap ReferencesMap;                        // +0E0
    BSTHashMap<&BSTScatterTableKernel_deadbeef> ChangedFormIDMap;                   // +178  (uint32_t to uint32_t)
    BGSReconstructFormsInAllFilesMap ReconstructForms;             // +1A8
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;             // +228
    BGSSaveLoadFormIDMap FormIDMap;                                // +2B8
    BGSSaveLoadHistory History;                                    // +320
    SaveArray FormDataArray;                                       // +338  (of BGSLoadFormData pointers)
    BGSSaveLoadChangesMap* pChangesMap;                            // +350
    BGSSaveLoadChangesMap* pOldChangesMap;                         // +358
    uint32_t iGlobalFlags;                                         // +360
    uint8_t cCurrentMinorVersion;                                  // +364
    BSFixedString SavedGameVersion;                                // +368
};

// Builds an empty save game and its changed-forms map.
// src: PC_PDB_2019 0x140cdb990
BGSSaveLoadGame::BGSSaveLoadGame() : pOldChangesMap(0), iGlobalFlags(0), cCurrentMinorVersion(0xff)
{
    iGlobalFlags |= 1;
    pChangesMap = new BGSSaveLoadChangesMap;
}
}   // namespace ns_BGSSaveLoadGame_ctor

// @f4 0x140cde4f0  game/savegame/BGSSaveLoadGame.cpp:239
namespace ns_BGSSaveLoadGame_SaveGame {
extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_SAVELOAD = 0x58 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiCount)
    {
        pScrapHeap = 0;
        pBuffer = 0;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

class TESForm;
class BGSSaveFormBuffer;

class BGSChangeFlags {
public:
    uint32_t iFlags;
};

class BGSUnloadedFormBuffer {
public:
    void Save(BGSSaveLoadFile* apFile, uint32_t auiFormID, BGSChangeFlags aFlags);

    void* pBuffer;
};

class BGSFormChanges {
public:
    BGSFormChanges() { iChangeFlags.iFlags = 0; UnloadedFormBuffer.pBuffer = 0; }

    BGSChangeFlags iChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
};

class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void Unk0F();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    char pad008[0x12];
    uint8_t cFormType;
};


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveLoadFormHeader {
public:
    uint8_t FormIDIndex[3];
    BGSChangeFlags iChangeFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();

    void Save(BGSSaveLoadFile* apFile, bool abCompress);
    void SetHeader(uint32_t auiFormID, BGSChangeFlags aFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);

    BGSSaveLoadFormHeader Header;
    char pad023[5];
    TESForm* pForm;
    char pad030[8];
};


void SaveGameDataToFileFunction(BGSSaveLoadFile* apFile, void* apData, uint32_t auiSize);
void BGSSaveLoadFile_SeekSet(BGSSaveLoadFile* apFile, uint32_t auiPosition);
const char* BGSVersion_GetVersionNumber();
void SaveGameStringToFile(BGSSaveLoadFile* apFile, const char* apString);
void SaveGameWarning(const char* apFormat, ...);

class BGSSaveLoadManager {
public:
    void GetFullFileName(const char* apFileName, char* apFullName);
    uint8_t GetMinorVersion();
    void GetVersionInfo(char* apBuffer, uint32_t auiSize);
};

extern BGSSaveLoadManager* pSaveLoadManager;

class BGSSaveLoadGlobalData {
public:
    static uint32_t SaveGlobalDataRange(BGSSaveLoadFile* apFile, uint32_t auiFirst, uint32_t auiLast);
};

enum INITIAL_DATA_TYPE {};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apBuffer, TESForm* apForm, BGSChangeFlags aFlags);
};



class Main {
public:
    static bool CheckForExit();
};

struct SaveForm {
    uint32_t uiChangeFlags;
    uint32_t uiFormID;
};

struct GatherSaveFormsFunctor {
    GatherSaveFormsFunctor(uint32_t auiCount) : SaveForms(auiCount) {}

    BSScrapArray<SaveForm> SaveForms;
};

int SortSaveForms(const SaveForm& aLeft, const SaveForm& aRight);
uint32_t ArrayPartitionRecursive_SaveForm(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_SaveForm(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);

class BGSSaveLoadChangesMap {
public:
    bool GetChanges(uint32_t auiFormID, BGSFormChanges& aChanges);
    void SetChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);
    bool RemoveChanges(uint32_t auiFormID);
    bool RemoveChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);

    uint32_t GetCount() const { return uiSize - uiFree; }

    void* pVtable;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
};

void BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(void* apTable, GatherSaveFormsFunctor& aFunctor);

struct SaveGameFormInfo {
    uint32_t uiFormIDMapOffset;
    uint32_t uiHistoryOffset;
    uint32_t uiInitialGlobalDataOffset;
    uint32_t uiStandardGlobalDataOffset;
    uint32_t uiFormDataOffset;
    uint32_t uiFinalGlobalDataOffset;
    uint32_t uiInitialGlobalFormCount;
    uint32_t uiStandardGlobalFormCount;
    uint32_t uiFinalGlobalFormCount;
    uint32_t uiFormCount;
    uint32_t uiUnused[15];
};

class BGSSaveLoadGame {
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
    void SaveGame(BGSSaveLoadFile* apFile, bool aCompress);

public:
    char pad000[0x30];
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    char pad098[0x220];
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    char pad338[0x18];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

void BGSSaveLoadGame::SaveGame(BGSSaveLoadFile* apFile, bool aCompress)
{
    AutoMemContext context(MEM_CONTEXT_SAVELOAD, false, 0, 0);
    iGlobalFlags |= 4;

    char psaveFileName[260];
    char pversionInfo[260];
    pSaveLoadManager->GetFullFileName(apFile->pSaveFileName, psaveFileName);
    pSaveLoadManager->GetVersionInfo(pversionInfo, 260);
    History.AddNote("***Saving game: %s (%s)", psaveFileName, pversionInfo);

    uint8_t cminorVersion = pSaveLoadManager->GetMinorVersion();
    SaveGameDataToFileFunction(apFile, &cminorVersion, 1);
    SaveGameStringToFile(apFile, BGSVersion_GetVersionNumber());
    SavePluginList(apFile);

    uint32_t isaveGameFormInfoOffset = apFile->GetFilePosition();
    SaveGameFormInfo formInfo;
    memset(&formInfo, 0, sizeof(formInfo));
    apFile->Write(&formInfo, sizeof(formInfo));

    formInfo.uiInitialGlobalDataOffset = apFile->GetFilePosition();
    formInfo.uiInitialGlobalFormCount = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 0, 12);
    formInfo.uiStandardGlobalDataOffset = apFile->GetFilePosition();
    formInfo.uiStandardGlobalFormCount = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 100, 118);
    formInfo.uiFormDataOffset = apFile->GetFilePosition();

    BGSSaveFormBuffer saveFormBuffer;
    GatherSaveFormsFunctor saveFormsFunctor(pChangesMap->GetCount());
    BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(&pChangesMap->uiPad08, saveFormsFunctor);

    BSScrapArray<SaveForm>& forms = saveFormsFunctor.SaveForms;
    if (forms.size > 1) {
        uint32_t uiLast = forms.size - 1;
        if (uiLast != 0) {
            uint32_t uiPivot = ArrayPartitionRecursive_SaveForm(forms, SortSaveForms, 0, uiLast);
            if (uiPivot != 0)
                ArrayQuickSortRecursive_SaveForm(forms, SortSaveForms, 0, uiPivot - 1);
            if (uiPivot < forms.size - 1)
                ArrayQuickSortRecursive_SaveForm(forms, SortSaveForms, uiPivot + 1, uiLast);
        }
    }

    for (uint32_t i = 0; i < forms.size; ++i) {
        Main::CheckForExit();
        uint32_t iformID = forms[i].uiFormID;
        BGSFormChanges changes;
        pChangesMap->GetChanges(iformID, changes);
        if (changes.UnloadedFormBuffer.pBuffer) {
            changes.UnloadedFormBuffer.Save(apFile, iformID, changes.iChangeFlags);
            ++formInfo.uiFormCount;
        } else {
            TESForm* pform = TESForm::GetFormByNumericID(iformID);
            if (pform) {
                saveFormBuffer.uiBufferPosition = 0;
                ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pform->cFormType;
                saveFormBuffer.SetHeader(iformID, changes.iChangeFlags, eFormType, pSaveLoadManager->GetMinorVersion());
                saveFormBuffer.pForm = pform;
                if (!pform->CheckSaveGame(&saveFormBuffer)) {
                    pChangesMap->RemoveChanges(iformID);
                } else {
                    uint32_t uiAdded = saveFormBuffer.Header.iChangeFlags.iFlags & ~changes.iChangeFlags.iFlags;
                    if (uiAdded) {
                        changes.iChangeFlags.iFlags |= uiAdded;
                        pChangesMap->SetChangeFlags(iformID, changes.iChangeFlags);
                    }
                    BGSChangeFlags iremovedFlags;
                    iremovedFlags.iFlags = changes.iChangeFlags.iFlags & ~saveFormBuffer.Header.iChangeFlags.iFlags;
                    if (iremovedFlags.iFlags && pChangesMap->RemoveChangeFlags(iformID, iremovedFlags))
                        continue;
                    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, pform, changes.iChangeFlags);
                    pform->SaveGame(&saveFormBuffer);
                    saveFormBuffer.Save(apFile, aCompress);
                    ++formInfo.uiFormCount;
                }
            } else {
                SaveGameWarning("Could not find form %08X with change flags %08X during BGSSaveLoadGame::SaveGame()", iformID, changes.iChangeFlags.iFlags);
            }
        }
    }

    formInfo.uiFinalGlobalDataOffset = apFile->GetFilePosition();
    formInfo.uiFinalGlobalFormCount = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 1000, 1008);
    formInfo.uiFormIDMapOffset = apFile->GetFilePosition();
    FormIDMap.Save(apFile);
    WorldspaceFormIDMap.Save(apFile);
    formInfo.uiHistoryOffset = apFile->GetFilePosition();
    History.AddNote("---Finished saving game: %s", psaveFileName);
    History.Save(apFile);
    BGSSaveLoadFile_SeekSet(apFile, isaveGameFormInfoOffset);
    apFile->Write(&formInfo, sizeof(formInfo));
    iGlobalFlags &= ~4;
}
}   // namespace ns_BGSSaveLoadGame_SaveGame
