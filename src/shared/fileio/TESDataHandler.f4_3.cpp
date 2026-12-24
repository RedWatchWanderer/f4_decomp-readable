// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>

// @f4 0x140116c20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESDataHandler_CompileFiles {
#define BSTARRAY_SPECIAL_MEMBERS

enum TES_RETURN_CODE : int;
enum MEM_CONTEXT : int { MC_GAME_MASTERFILE = 0x61 };

class TESObjectCELL;
class TESWorldSpace;
class TESFile;
class NiFile
{
public:
    enum OpenMode : int { OpenMode0 = 0 };
};

bool TESFile_GetActive(TESFile* file); // TESFile::GetActive

struct FILE_HEADER
{
    float fVersion;
    unsigned int iFormCount;
    unsigned int iNextFormID;
};

class TESFile
{
public:
    TES_RETURN_CODE LoadTESInfo(TESFile* pFile);
    bool GenIndexTable(BSSimpleList<TESFile*>* pList, bool bGen);
    bool GetChecked() const;
    bool SetDependenciesChecked();
    bool GetMaster() const;
    bool MastersChanged();
    bool GetSmallFile() const;
    void SetCompileIndex(unsigned char index);
    unsigned char GetCompileIndex();
    bool OpenTES(NiFile::OpenMode mode, bool bOpen);

    uint8_t unknown000[0x70];
    char m_Filename[260];
    uint8_t unknown174[0x328 - 0x174];
    FILE_HEADER fileHeaderInfo;
    uint8_t unknown334[0x370 - 0x334];
    unsigned char cCompileIndex;
    uint8_t unknown371[1];
    unsigned short sSmallFileCompileIndex;
};

class TESFileArray
{
public:
    ~TESFileArray();
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    uint32_t Add(TESFile* const& file)
    {
        const uint32_t capacity = allocator.capacity;
        const uint32_t index = elements.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), capacity, sizeof(TESFile*));
        if (index != UINT32_MAX) {
            TESFile** slot = static_cast<TESFile**>(allocator.data) + index;
            if (slot)
                *slot = file;
        }
        return index;
    }

    struct Iterator
    {
        TESFile** p;
        Iterator(TESFile** ap) : p(ap) {}
        TESFile* operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
        bool operator!=(const Iterator& other) const { return p != other.p; }
    };
    Iterator begin() const { return Iterator(elements.size == 0 ? (TESFile**)0 : (TESFile**)allocator.data); }
    Iterator end() const { return Iterator(elements.size == 0 ? (TESFile**)0 : (TESFile**)allocator.data + elements.size); }
};

class TESFileCollection
{
public:
    ~TESFileCollection();
    bool IsInCollection(TESFile* pFile) const;
    unsigned int AddNormalFile(TESFile* pFile);
    unsigned int AddSmallFile(TESFile* pFile);

    TESFileArray FileA;
    TESFileArray SmallFileA;
};

class TES
{
public:
    void ClearAllCells(bool bClearInterior, bool bClearExterior);
    void InitVars();

    uint8_t unknown000[0x58];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8 - 0x60];
    TESWorldSpace* pWorldSpace;
};

extern TES* tes;
extern __declspec(thread) bool TESDataHandler_bSaveLoad; // thread-local flag set at entry and cleared on both exits
extern bool TESForm_bFormIDsBashed;
static unsigned int iTotalForms_TESDataHandler; // iTotalForms: file-static of this unit in the PDB
extern unsigned int iFormsLoaded_TESDataHandler;

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS_2;
        etMemContextS_2 = memContext;
    }
    void Leave()
    {
        etMemContextS_2 = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

class TESDataHandler
{
public:
    bool CompileFiles(bool abDownloadedContentOnly);
    ~TESDataHandler();
    void GenerateDefaultObjects();
    void InitAllForms();
    void SetMasterFileLargeBuffer(int iSize);
    static void RegisterAdditionalArchivesForFile(const char* pFilename, unsigned int uiIndex);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    class TESObjectList* pObjectList;
    TESFileArray pFormArrayA[159];
    class TESRegionList* pRegionList;
    struct NiArrayStorage {
        void* vtable;
        void* data;
        uint16_t capacity, freeIndex, size, growBy;
    };
    NiArrayStorage arrayInteriorCells;
    NiArrayStorage arrayAddonNodes;
    struct FormList {
        void* head;
        void* tail;
        unsigned int count;
    } listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    TESFileArray ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    class TESRegionDataManager* pRegionDataManager;
};

struct LoadOrderCallback
{
    TESDataHandler* pDataHandler;
    bool* pInitialLoad;

    LoadOrderCallback(TESDataHandler* dataHandler, bool* initialLoad) : pDataHandler(dataHandler), pInitialLoad(initialLoad) {}
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
// PDB name: TESDataHandler::ForEachCompiledFileInLoadOrder<lambda> (param arFunc), a member template taking a
// lambda that captures this and initialload. The lambda's generated name cannot be reproduced, so the callee is
// declared by address and the closure is spelled as a struct with the same two captures.
void TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936(TESDataHandler* pDataHandler, const LoadOrderCallback& callback);

// src: PC_PDB_2019 0x140116c20
bool TESDataHandler::CompileFiles(bool abDownloadedContentOnly)
{
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, __FILE__, __LINE__);
    TESDataHandler_bSaveLoad = true;

    tes->ClearAllCells(false, false);
    if (!abDownloadedContentOnly)
        tes->pWorldSpace = 0;
    tes->pInteriorCell = 0;
    tes->InitVars();

    TESForm_bFormIDsBashed = false;
    BSSimpleList<TESFile*>* node = &listFiles;

    TESFile* file = 0;
    if (bSaveLoadGame)
    {
        pActiveFile->LoadTESInfo(0);
        pActiveFile->GenIndexTable(&listFiles, true);
    }

    while (node && node->m_item)
    {
        file = node->m_item;
        if (file->GetChecked())
        {
            if (!file->SetDependenciesChecked())
            {
                GenerateDefaultObjects();
                TESDataHandler_bSaveLoad = false;
                return false;
            }
        }
        node = node->m_pkNext;
    }

    node = &listFiles;
    while (node && node->m_item)
    {
        file = node->m_item;
        if (file->GetChecked())
        {
            if (!file->GetMaster() && !bMasterSave)
                file->MastersChanged();
            if (TESFile_GetActive(file))
            {
                pActiveFile = file;
                node = node->m_pkNext;
                continue;
            }
            if (!CompiledFileCollection.IsInCollection(file))
            {
                if (file->GetSmallFile())
                {
                    uint32_t index = CompiledFileCollection.SmallFileA.Add(file);
                    file->SetCompileIndex(0xFE);
                    file->sSmallFileCompileIndex = (unsigned short)index;
                }
                else
                {
                    uint32_t index = CompiledFileCollection.FileA.Add(file);
                    file->SetCompileIndex((unsigned char)index);
                    file->sSmallFileCompileIndex = 0;
                }
            }
            RegisterAdditionalArchivesForFile(file->m_Filename, file->GetCompileIndex());
        }
        node = node->m_pkNext;
    }

    iNextID = 0xFF000800;
    TESFile* activeFile = pActiveFile;
    if (activeFile)
    {
        if (!CompiledFileCollection.IsInCollection(activeFile))
        {
            if (activeFile->GetSmallFile())
            {
                uint32_t index = CompiledFileCollection.AddSmallFile(activeFile);
                activeFile->SetCompileIndex(0xFE);
                activeFile->sSmallFileCompileIndex = (unsigned short)index;
            }
            else
            {
                uint32_t index = CompiledFileCollection.AddNormalFile(activeFile);
                activeFile->SetCompileIndex((unsigned char)index);
                activeFile->sSmallFileCompileIndex = 0;
            }
        }
        // The binary reads the last list entry here, not the active file.
        RegisterAdditionalArchivesForFile(file->m_Filename, file->GetCompileIndex());
    }
    iTotalForms_TESDataHandler = 0;
    for (TESFile* openFile : CompiledFileCollection.FileA)
    {
        if (openFile->OpenTES((NiFile::OpenMode)0, false))
            iTotalForms_TESDataHandler += openFile->fileHeaderInfo.iFormCount;
    }
    for (TESFile* openFile : CompiledFileCollection.SmallFileA)
    {
        if (openFile->OpenTES((NiFile::OpenMode)0, false))
            iTotalForms_TESDataHandler += openFile->fileHeaderInfo.iFormCount;
    }

    bLoadingFiles = true;
    if (!abDownloadedContentOnly)
        GenerateDefaultObjects();
    iFormsLoaded_TESDataHandler = 0;
    SetMasterFileLargeBuffer(-3);

    bool initialload = true;
    TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936(this, LoadOrderCallback(this, &initialload));

    BSTSingletonSDMBase_pinstanceS_17->SetMasterFileLargeBuffer(-1);
    bLoadingFiles = false;
    InitAllForms();
    TESDataHandler_bSaveLoad = false;
    return true;
}
}   // namespace ns_TESDataHandler_CompileFiles
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
