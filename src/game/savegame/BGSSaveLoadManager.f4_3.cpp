// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdlib.h>
#include "BSTEventSink.h"
#include <functional>

// @f4 0x140ceeb90
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSSaveLoadManager_BuildSaveGameList {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
typedef unsigned __int64 PlayerIDType;
typedef void *HANDLE;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);
extern __declspec(thread) unsigned etMemContextS_2;
extern char BSUtilities_pPersonalPath[];
extern const char *sLocalSavePath_uValue_str;
extern const char string_7[], string_780[];
extern unsigned SurvivalSaveFlag_2, ModdedSaveFlag_2, iAutoSaveCount_uValue_str;

struct MemoryContextScope {
  unsigned saved;
  MemoryContextScope(unsigned value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
  ~MemoryContextScope() { etMemContextS_2 = saved; }
};
struct SaveString {
  char *text;
  unsigned lengths;
  SaveString() : text(0), lengths(0) {}
};
class SavefileMetadata {
public:
  char FileNameA[260];
  FILETIME CreationTimestamp;
  unsigned __int64 PlayerLevel;
  unsigned FilenameVersion, SaveGameNumber;
  PlayerIDType PlayerID;
  SaveString PlayerName, PlayerLocID, PlayTime;
  bool IsValid, HasSaveNumber, NeedsSync, Modded;
  bool Survival;
  SavefileMetadata()
      : PlayerLevel(0), FilenameVersion(0), SaveGameNumber(0), PlayerID(0), IsValid(false),
        HasSaveNumber(false), NeedsSync(false), Modded(false), Survival(false) {
    memset(FileNameA, 0, sizeof(FileNameA));
  }
  ~SavefileMetadata();
  void FillDataFromFileName(const char *);
  __forceinline PlayerIDType GetPlayerID() const {
    if (PlayerID)
      return PlayerID;
    PlayerIDType id = 0;
    if (FileNameA[0]) {
      const char *part = strpbrk(FileNameA, string_780);
      if (part)
        id = ParsePlayerID(++part);
    }
    return id;
  }

  // The player field has eight hexadecimal digits and optional survival and modded flags.
  static __forceinline PlayerIDType ParsePlayerID(const char *digits) {
    PlayerIDType id = 0;
    if (digits && *digits) {
      char *end = 0;
      id = _strtoui64(digits, &end, 16);
      if (end - digits != 8)
        id = 0;
      else if (end) {
        if (*end == 'S') {
          id |= PlayerIDType(SurvivalSaveFlag_2) << 32;
          ++end;
        }
        if (*end == 'M')
          id |= PlayerIDType(ModdedSaveFlag_2) << 32;
      }
    }
    return id;
  }

  unsigned GetSaveNumber() const {
    if (HasSaveNumber)
      return SaveGameNumber;
    unsigned result = 1;
    if (!_strnicmp(FileNameA, "Autosave", 8))
      result = atoi(FileNameA + 8);
    else if (!_strnicmp(FileNameA, "Save", 4))
      result = atoi(FileNameA + 4);
    return result;
  }
};

class BGSSaveLoadFileEntry {
public:
  char *pFileName;
  char *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
  int iVersion;
  unsigned uiSaveGameNumber;
};
class BGSSaveLoadManager;
struct SaveFilter {
  PlayerIDType &id;
  BGSSaveLoadManager *manager;
  bool &collect;
};
// The filter receives its captured state first and the parsed metadata second.
extern void lambda_5e6a89b4_operator_call(const SaveFilter *, const SavefileMetadata &);
// The three predicates pass the entry's filename to prefix checks for
// Autosave, Quicksave and Exitsave, in that order.
extern bool BGSSaveLoadFileEntry_IsAutosave(BGSSaveLoadFileEntry *);
extern bool BGSSaveLoadFileEntry_IsQuicksave(BGSSaveLoadFileEntry *);
extern bool BGSSaveLoadFileEntry_IsExitsave(BGSSaveLoadFileEntry *);
extern void BGSSaveLoadFileEntry_LoadData_void(BGSSaveLoadFileEntry *);
typedef BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> SaveGameArray;
// ClearArray takes the list by reference and a flag to release its storage.
extern void ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(SaveGameArray &, bool);
extern void BSTScatterTableKernel_NoOpFunctor_u_int_BSFixedString(const unsigned &, const BSFixedString &);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned);

struct NoOpPreviousValueFunctor {};
template <typename Key> struct SaveEntry {
  Key key;
  BSFixedString value;
  SaveEntry *next;
  SaveEntry(const Key &k, const BSFixedString &v, SaveEntry *n) : key(k), value(v), next(n) {}
};
template <typename Key> struct SaveMap {
  struct HashPolicy {
  } policy;
  struct Kernel {
    typedef SaveEntry<Key> Entry;
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    void Insert(const Key &, const BSFixedString &);
  } kernel;
  unsigned size() const { return kernel.capacity - kernel.freeCount; }
};
typedef SaveMap<unsigned>::Kernel SaveKernel;
typedef SaveKernel::Entry AutosaveEntry;
// The kernel is the receiver. Both allocation and insertion also receive the table.
extern AutosaveEntry *BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager(SaveKernel *, AutosaveEntry *);
extern void BSTScatterTableBase_Rehash_BGSSaveLoadManager(SaveKernel *);

// ConstructEntry receives the destination, link and both source references.
// @f4-second-body 0x140cf9430
void BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager(AutosaveEntry *dest, AutosaveEntry *next, const unsigned &key,
                   const BSFixedString &value) {
  new (dest) AutosaveEntry(key, value, next);
}

// SetAtIfNotPresent passes the kernel first and the storage pointer second.
// @f4-second-body 0x140cf6410
int BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(SaveKernel *self, AutosaveEntry *apTable, unsigned auiHashValue,
                  const unsigned &aKey, const BSFixedString &aValue,
                  NoOpPreviousValueFunctor &arPreviousValueHandler) {
  int result = 0;
  if (apTable) {
    AutosaveEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) AutosaveEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = 1;
    } else {
      AutosaveEntry *current = slot;
      do {
        if (current->key == aKey) {
          result = -1;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        AutosaveEntry *available = BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, slot->key, 0);
          AutosaveEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager(available, slot->next, aKey, aValue);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(AutosaveEntry), slot, sizeof(AutosaveEntry));
            head->next = available;
            BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager(slot, self->sentinel, aKey, aValue);
          }
          result = 1;
        }
      }
    }
  }
  return result;
}

template <> __forceinline void SaveKernel::Insert(const unsigned &key, const BSFixedString &value) {
  NoOpPreviousValueFunctor previous;
  unsigned crc;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
  const unsigned hash = crc;
  while (!BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(this, entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_BGSSaveLoadManager(this);
}

namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  SaveGameArray SaveGameListA;
  bool bIsSaveListBuilt;
  unsigned iSaveGameCount, iCurrentSaveGameNumber;
  PlayerIDType SaveGameListBuildID;
  unsigned uiCurrentAutoSaveNumber;
  bool bSimulatedMode, bAutosaveDisabledForDiskspace;
  unsigned uiQueuedTasks;
  unsigned SaveOperationDelayCounter;
  BGSSaveLoadFileEntry *pQueuedEntryToLoad;
  unsigned __int64 uiLastSaveTime;
  bool bSavingAllowed;
  char *pMostRecentSaveGame;
  int iMostRecentSaveGameDeviceID;
  SaveMap<PlayerIDType> PlayerIDNameMap;
  SaveMap<BSFixedString> EditorIdLocationMap;
  PlayerIDType CurrentPlayerID, DisplayPlayerID;
  BSFixedString SavefileNameToDelete;
  SaveMap<unsigned> AutosaveFileNames;
  BSFixedString QuicksaveFileName, ExitsaveFileName;
  void ConvertSaveGames();
  void BuildSaveGameList(PlayerIDType aPlayerID);
};

typedef BGSSaveLoadFileEntry *File;
typedef File *Cursor;
struct ReverseIterator {
  Cursor current;
  ReverseIterator(Cursor slot) : current(slot) {}
  bool operator!=(const ReverseIterator &other) const { return current != other.current; }
  File operator*() const { return *current; }
  ReverseIterator &operator++() {
    --current;
    return *this;
  }
};
struct SaveFiles {
  const SaveGameArray &files;
  ReverseIterator begin() const {
    Cursor data = static_cast<Cursor>(files.data);
    return !files.size ? 0 : data + (files.size - 1);
  }
  ReverseIterator end() const {
    Cursor data = static_cast<Cursor>(files.data);
    return !files.size ? 0 : data - 1;
  }
};

// src: PC_PDB_2019 0x140ceeb90
void BGSSaveLoadManager::BuildSaveGameList(PlayerIDType aPlayerID) {
  MemoryContextScope context(0x58);
  ConvertSaveGames();
  if (bIsSaveListBuilt) {
    ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(SaveGameListA, true);
    bIsSaveListBuilt = false;
    iSaveGameCount = 0;
  }
  iCurrentSaveGameNumber = 1;
  uiCurrentAutoSaveNumber = 0;
  SaveGameListBuildID = aPlayerID;
  bool bcollectplayerIDs = !PlayerIDNameMap.size() && !aPlayerID;
  SaveFilter AddSaveGameFiltered = {aPlayerID, this, bcollectplayerIDs};
  char searchPath[260];
  WIN32_FIND_DATAA data;
  strcpy_s(searchPath, BSUtilities_pPersonalPath);
  strcat_s(searchPath, sLocalSavePath_uValue_str);
  CreateDirectoryA(searchPath, 0);
  strcat_s(searchPath, string_7);
  strcat_s(searchPath, ".fos");
  HANDLE files = FindFirstFileA(searchPath, &data);
  if (files != reinterpret_cast<HANDLE>(-1)) {
    do {
      if (data.nFileSizeLow) {
        SavefileMetadata saveParser;
        saveParser.FillDataFromFileName(data.cFileName);
        lambda_5e6a89b4_operator_call(&AddSaveGameFiltered, saveParser);
      }
    } while (FindNextFileA(files, &data));
    FindClose(files);
  }

  bool allAutosaves = false;
  SaveMap<unsigned>::Kernel &kernel = AutosaveFileNames.kernel;
  {
    SaveMap<unsigned>::Kernel::Entry *p = kernel.entries;
    if (p) {
      for (unsigned left = kernel.capacity; left; ++p) {
        --left;
        if (p->next) {
          BSTScatterTableKernel_NoOpFunctor_u_int_BSFixedString(p->key, p->value);
          p->next = 0;
          p->value.~BSFixedString();
        }
      }
    } else {
      kernel.capacity = 0;
    }
    kernel.freeCount = kernel.capacity;
    kernel.lastFree = kernel.capacity;
  }
  QuicksaveFileName = BSFixedString();
  ExitsaveFileName = BSFixedString();

  SaveFiles saves = {SaveGameListA};
  for (ReverseIterator it = saves.begin(); it != saves.end(); ++it) {
    BGSSaveLoadFileEntry *entry = *it;
    bool autosave = BGSSaveLoadFileEntry_IsAutosave(entry);
    bool quicksave = BGSSaveLoadFileEntry_IsQuicksave(entry);
    bool exitsave = BGSSaveLoadFileEntry_IsExitsave(entry);
    const char *name = entry->pFileName;
    SavefileMetadata saveParser;
    saveParser.FillDataFromFileName(name);
    if (saveParser.GetPlayerID() == aPlayerID) {
      if (autosave) {
        unsigned saveNumber = saveParser.GetSaveNumber();
        if (!uiCurrentAutoSaveNumber)
          uiCurrentAutoSaveNumber = saveNumber;
        if (!allAutosaves) {
          kernel.Insert(saveNumber, BSFixedString(name));
          allAutosaves = kernel.capacity - kernel.freeCount == iAutoSaveCount_uValue_str;
        }
      } else if (quicksave && !QuicksaveFileName.QLength()) {
        QuicksaveFileName = BSFixedString(name);
      } else if (exitsave && !ExitsaveFileName.QLength()) {
        ExitsaveFileName = BSFixedString(name);
      }
      if (iCurrentSaveGameNumber <= 1 && !quicksave && !autosave && !exitsave) {
        if (entry->uiSaveGameNumber == ~0u)
          BGSSaveLoadFileEntry_LoadData_void(entry);
        iCurrentSaveGameNumber = entry->uiSaveGameNumber + 1;
      }
    }
    if (iCurrentSaveGameNumber > 1 && uiCurrentAutoSaveNumber && allAutosaves &&
        QuicksaveFileName.QLength() && ExitsaveFileName.QLength())
      break;
  }

  uiCurrentAutoSaveNumber = uiCurrentAutoSaveNumber % iAutoSaveCount_uValue_str + 1;
  bIsSaveListBuilt = true;
  uiQueuedTasks &= ~0x1000;
}
}   // namespace ns_BGSSaveLoadManager_BuildSaveGameList
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140cf14c0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSSaveLoadManager_UpdateQueuedTasks {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BSSaveDataSystemUtility {
public:
    char systemState[0x250];
    unsigned activeOperation;
    static BSSaveDataSystemUtility& QInstance();
};

class BGSSaveLoadFileEntry {
public:
    bool LoadGame();
};

namespace SPECIALMenuEvent { struct NameChangedEvent; }
enum SaveLoadMessageType { AUTO_SAVE, QUICK_SAVE };

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    char saveListState[0x38];
    unsigned uiQueuedTasks, SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    char saveNameState[0xe0 - 0x50];
    BSFixedString SavefileNameToDelete;
    char AutosaveFileNames[0x30];
    BSFixedString QuicksaveFileName, ExitsaveFileName;
    enum SAVEFILE_CATEGORY { EXIT_SAVE = 3 };
    void Autosave();
    void Quicksave();
    void GenerateSaveFileName(char* apSaveFileName, bool abDisplayOnly, SAVEFILE_CATEGORY aSaveCategory);
    bool SaveGame(const char* apFileName, int aiDeviceID, unsigned auiOutputStats, bool abCompress);
    void BufferSceneScreenShot();
protected:
    void SendSaveLoadMessageEvent(SaveLoadMessageType aeSaveLoadMessageType);
public:
    bool LoadMostRecentSaveGame();
    bool Quickload();
    bool ExecuteLoadGameFromSystemUtilityData(bool abIgnoreMissingContent);
    void UpdateQueuedTasks();
private:
    __forceinline void SaveOnExit() {
        char pexitfilename[260];
        GenerateSaveFileName(pexitfilename, false, EXIT_SAVE);
        auto current = std::ref(ExitsaveFileName);
        SavefileNameToDelete = current.get();
        SaveGame(pexitfilename, -1, 0, false);
        current.get() = BSFixedString(pexitfilename);
    }
};

class Main {
public:
    char runtimeState[0x25];
    bool quitToMainMenu;
    void RequestQuitGame();
    static void ProcessWindowsMessages();
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*aFunction)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitForJobList, bool abSingleThreaded);
    bool TryWait();
};
}
namespace LoadGameJob {
    void JobFn(void*);
    struct Data {
        BGSSaveLoadManager* manager;
        const char* filename;
        int deviceID;
        unsigned outputStats;
        bool checkForMods, ignoreMissingContent, succeeded;
    };
}
// This call passes only the utility instance. No callback argument is set.
extern bool BSSaveDataSystemUtility_GetCanSave(BSSaveDataSystemUtility*);
extern void BSJobs_JobList_Reset(BSJobs::JobList*);  // Reset the completed job list.
extern Main* appMain_2;
extern bool TES_bLoadingMenuOpen, Main_bGameSystemsShouldUpdate;
extern BGSSaveLoadManager* pSaveLoadManager_2;
extern char pLoadGameMissingContentFileName[260];
extern int iLoadGameMissingContentDeviceID;
extern unsigned uiLoadGameMissingContentOutputStats;
extern BSJobs::JobList LoadGameJob_JList;

static __forceinline void runLoadJob(bool ignoreMissingContent)
{
    LoadGameJob::Data job;
    job.manager = pSaveLoadManager_2;
    job.filename = pLoadGameMissingContentFileName;
    job.deviceID = iLoadGameMissingContentDeviceID;
    job.outputStats = uiLoadGameMissingContentOutputStats;
    job.checkForMods = false;
    job.ignoreMissingContent = ignoreMissingContent;
    job.succeeded = false;
    LoadGameJob_JList.AddJob(LoadGameJob::JobFn, &job, 0);
    LoadGameJob_JList.Submit(0, false);
    while (!LoadGameJob_JList.TryWait())
        Main::ProcessWindowsMessages();
    BSJobs_JobList_Reset(&LoadGameJob_JList);
}

// src: PC_PDB_2019 0x140cf14c0
void BGSSaveLoadManager::UpdateQueuedTasks()
{
    if (!uiQueuedTasks || TES_bLoadingMenuOpen ||
        BSSaveDataSystemUtility::QInstance().activeOperation ||
        !BSSaveDataSystemUtility_GetCanSave(&BSSaveDataSystemUtility::QInstance()))
        return;
    if (SaveOperationDelayCounter) {
        --SaveOperationDelayCounter;
        return;
    }

    bool clearTasks = true;
    if (uiQueuedTasks & 0x200)
        Autosave();
    if (uiQueuedTasks & 0x400)
        Quicksave();
    if (uiQueuedTasks & 0x4000) {
        SaveOnExit();
        appMain_2->quitToMainMenu = true;
    }
    if (uiQueuedTasks & 0x10000) {
        SaveOnExit();
        appMain_2->RequestQuitGame();
    }
    if (uiQueuedTasks & 1) {
        BufferSceneScreenShot();
        SaveOperationDelayCounter = 2;
        SendSaveLoadMessageEvent(AUTO_SAVE);
        uiQueuedTasks = 0x200;
        clearTasks = false;
    }
    if (uiQueuedTasks & 2)
        SaveGame(0, -1, 0, true);
    if ((uiQueuedTasks & 4) && !LoadMostRecentSaveGame()) {
        Main_bGameSystemsShouldUpdate = false;
        appMain_2->quitToMainMenu = true;
    }
    if (uiQueuedTasks & 8) {
        if (uiQueuedTasks & 0x2000)
            BufferSceneScreenShot();
        SaveOperationDelayCounter = 2;
        SendSaveLoadMessageEvent(QUICK_SAVE);
        uiQueuedTasks = 0x400;
        clearTasks = false;
    }
    if (uiQueuedTasks & 0x10)
        Quickload();
    if ((uiQueuedTasks & 0x40) && pQueuedEntryToLoad) {
        pQueuedEntryToLoad->LoadGame();
        pQueuedEntryToLoad = 0;
    }
    if (uiQueuedTasks & 0x80)
        ExecuteLoadGameFromSystemUtilityData(false);
    if (uiQueuedTasks & 0x8000)
        runLoadJob(false);
    if (uiQueuedTasks & 0x100)
        runLoadJob(true);

    if (clearTasks)
        uiQueuedTasks = 0;
}
}   // namespace ns_BGSSaveLoadManager_UpdateQueuedTasks
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
