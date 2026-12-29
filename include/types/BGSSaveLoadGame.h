// BGSSaveLoadGame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSSaveLoadFormIDMap.h"
#include "types/BGSSaveLoadHistory.h"
#include "types/BGSSaveLoadQueuedSubBufferMap.h"
#include "types/BGSSaveLoadReferencesMap.h"
#include "types/TESFileCollection.h"

class Actor;
class BGSChangeFlags;
class BGSLoadFormBuffer;
class BGSLoadFormData;
class BGSSaveLoadChangesMap;
class BGSSaveLoadFile;
class BGSSaveLoadFormIDMap;
class BGSSaveLoadHistory;
class TESForm;

class BGSSaveLoadGame
{
public:
    static void Create();
    void RevertCurrentChanges(BGSSaveLoadChangesMap *, BGSSaveLoadFormIDMap *);
    void InitForms(bool);
    bool LoadForm(TESForm *, BGSLoadFormBuffer &);
    bool LoadForm(TESForm *);
    void UnloadForm(TESForm *, bool);
    bool ShouldUnloadForm(TESForm *);
    bool HasReferenceChangedCells(unsigned int);
    bool ShouldAddChanges(TESForm *, bool);
    bool AddChange(TESForm *, BGSChangeFlags, bool);
    bool GetChange(TESForm *, BGSChangeFlags) const;
    void RemoveChange(TESForm *, BGSChangeFlags);
    void RemoveChanges(TESForm *);
    void ClearChanges(unsigned int);
    void RevertAllChanges();
    void CleanupExpiredData();
    void QueueSubBuffer(int, BGSLoadFormBuffer *, TESForm *);
    void ClearForm(TESForm *);
    void ClearFormID(unsigned int);
    void DeleteForm(TESForm *);
    void AddChangedFormID(unsigned int, unsigned int);
    unsigned int GetChangedFormID(unsigned int) const;
    bool HasLoadFormBuffer(unsigned int) const;
    bool IsFormUnloaded(unsigned int) const;
    BGSSaveLoadHistory *GetHistory();
    const BGSSaveLoadHistory *GetHistory() const;
    bool GetDeferInitForms() const;
    bool GetSaveGameLoading() const;
    bool GetPlayerLocationInvalid() const;
    bool SetThreadAllowChanges(bool);
    bool GetThreadAllowChanges() const;
    bool SetLoadingSaveData(bool);
    void ClearSubBuffersForForm(TESForm *);
    void SaveGame(BGSSaveLoadFile *, bool);
    void SavePluginList(BGSSaveLoadFile *);
    unsigned int CheckInitialData(BGSSaveLoadFile *, BGSLoadFormData *, BGSSaveLoadFormIDMap *);
    bool HandleUnrevertibleChanges(TESForm *&, BGSChangeFlags, bool);
    void QueueInitPackageLocations(Actor *);
    void PerformQueuedInitPackageLocations();
    void PerformQueuedMoveToEditorLocations();

    TESFileCollection SavedFiles;   // 0x0
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;   // 0x30
    __declspec(align(8)) uint8_t QueuedInitPackageLocationsActorMap[0x30];   // BSTHashMap<unsigned int,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTDefaultSca, 0x98
    __declspec(align(8)) uint8_t QueuedMoveToEditorLocationArray[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0xc8
    BGSSaveLoadReferencesMap ReferencesMap;   // 0xe0
    __declspec(align(8)) uint8_t ChangedFormIDMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x178
    __declspec(align(8)) uint8_t ReconstructForms[0x80];   // BGSReconstructFormsInAllFilesMap, 0x1a8
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;   // 0x228
    BGSSaveLoadFormIDMap FormIDMap;   // 0x2b8
    BGSSaveLoadHistory History;   // 0x320
    BSTArray<BGSLoadFormData *,BSTArrayHeapAllocator> FormDataArray;   // 0x338
    BGSSaveLoadChangesMap *pChangesMap;   // 0x350
    BGSSaveLoadChangesMap *pOldChangesMap;   // 0x358
    unsigned int iGlobalFlags;   // 0x360
    unsigned char cCurrentMinorVersion;   // 0x364
    BSFixedString SavedGameVersion;   // 0x368
};   // 0x370
