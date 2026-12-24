// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140ced6f0
namespace ns_BGSSaveLoadManager_DoLoadGame {
static const unsigned MAX_PATH = 260;
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryManager;
class TESDataHandler;
class MessageMenuManager;
class BGSSaveLoadGame;
class BGSSaveLoadFile;
class BGSSaveLoadManager;
class PlayerCharacter;
class IMessageBoxCallback;
struct SavefileMetadata;
struct BSString;
class BSFixedString;
class BSScrapArrayAllocator;

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);

extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(void *self, bool, bool);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(void *self);
extern const char *BGSSaveLoadFile_GetFileName(BGSSaveLoadFile *self);
extern void SavefileMetadata_FillDataFromFileName(SavefileMetadata *self, const char *apSaveName);
extern void SavefileMetadata_dtor(SavefileMetadata *self);
extern bool TESDataHandler_CheckModsLoaded(TESDataHandler *self, bool abEverModded);
extern void MessageMenuManager_CreateYesNoMessage(MessageMenuManager *self, const char *apHeaderText, const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext, bool abReverse, bool aEnsureUnique);
extern BGSSaveLoadFile *BGSSaveLoadFile_CreateFileA(const char *apFileName, bool abWrite, unsigned aiBufferSize);
extern void BGSSaveLoadFile_SetSaveFileName(BGSSaveLoadFile *self, const char *apFileName);
extern bool BGSSaveLoadFile_Open(BGSSaveLoadFile *self);
extern void BGSSaveLoadFile_dtor(BGSSaveLoadFile *self);
extern bool BGSSaveLoadManager_LoadGameHeader(BGSSaveLoadManager *self, BGSSaveLoadFile *apFile, bool aPushLevelInformationToLoadingMenu);
extern bool BGSSaveLoadGame_LoadGame(BGSSaveLoadGame *self, BGSSaveLoadFile *apFile, bool abIgnoreMissingContent,
                          void *arMissingFilesA);
extern unsigned __int64 TranslateFileIDToPlayerID_char(const char *apFileID);
extern void BGSSaveLoadManager_SetCurrentPlayerID(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void BGSSaveLoadManager_EndLoadGame(BGSSaveLoadManager *self);
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, const char *apString, unsigned __int64 auiMaxLen);
extern BSString &BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString *self, const char *apString);
extern const char *BSFixedString_QString(const BSFixedString *self);
extern const char *BSGameDataSystemUtility_GetDLCTitleForDLCMasterFile(const char *apMasterFileName);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BGSSaveLoadManager_GetFullPath(BGSSaveLoadManager *self, const char *apFileName, char *apFullPath, bool abWrite);
extern void BGSSaveLoadStatsMap_OutputSaveLoadStats(const char *apSaveFileName, unsigned auiOutputStats);
extern int PlayerCharacter_GetDifficultyLevel(const PlayerCharacter *self);
extern BSFixedString &BSFixedString_operator_shl(BSFixedString *self, const char *apString);
extern void BGSSaveLoadManager_DeleteSaveFile(BGSSaveLoadManager *self, const char *apFileName, int aiDeviceID,
                          bool abSkipRemainingSavesCheck);
extern BSFixedString *BSFixedString_ctor_void(BSFixedString *self);
extern void BSFixedString_dtor(BSFixedString *self);
extern BSFixedString &BSFixedString_operator_assign_BSFixedString_2(BSFixedString *self, BSFixedString *aRhs);
extern bool BGSSaveLoadManager_UpdatePlayerIDUsed(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void BGSSaveLoadManager_BuildSaveGameList(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void BGSSaveLoadManager_SetMostRecentSaveGame(BGSSaveLoadManager *self, const char *apSaveFileName, int aiDeviceID);

extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_39;
extern BGSSaveLoadGame *pSaveLoadGame_2;
extern PlayerCharacter *pPlayer_2;
extern char pLoadGameMissingContentFileName[260];
extern int iLoadGameMissingContentDeviceID;
extern unsigned uiLoadGameMissingContentOutputStats;
extern unsigned LoadGameMissingContentType;
extern bool bDisplayMissingContentDialogue_uValue_str;
extern char BSUtilities_pPersonalPath[];
extern const char *sLocalSavePath_uValue_str;
extern const char *sSaveGameContentIsMissing_uValue_str;
extern const char string_2[];
extern const char string_35[];
extern const char string_783[];
extern const char string_780[];
extern const void *LoadGameMissingContentCallBack_vftable[];

class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};

struct MemoryContextScope {
  explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
  ~MemoryContextScope() { etMemContextS_2 = saved; }
  uint32_t saved;
};

struct ScopedInventoryChangeMessageContext {
  ScopedInventoryChangeMessageContext(bool a, bool b) { PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(this, a, b); }
  ~ScopedInventoryChangeMessageContext() { PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(this); }
  bool value;
};

class BSFixedString {
public:
  const char *data;
};

struct BSString {
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  explicit BSString(const char *text) : pString(0), usLen(0), usMaxLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0); }
  BSString &operator+=(const char *text) { return BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(this, text); }
};

struct BSStringInit {
  char *pString;
  unsigned lengths;
  BSStringInit() : pString(0), lengths(0) {}
};

struct SavefileMetadata {
  char fileID[MAX_PATH];
  unsigned unk104;
  unsigned unk108;
  unsigned __int64 unk110;
  unsigned __int64 unk118;
  unsigned __int64 playerID;
  BSStringInit playerName;
  BSStringInit locationName;
  BSStringInit playTime;
  union Flags {
    Flags() : all(0) {}
    unsigned all;
    bool flag[4];
  } unk158;
  bool unk15c;
  SavefileMetadata() : unk110(0), unk118(0), playerID(0), unk15c(false) {
    memset(fileID, 0, sizeof(fileID));
  }
  ~SavefileMetadata() { SavefileMetadata_dtor(this); }
  bool IsModded() const { return unk158.flag[3]; }
  unsigned __int64 GetPlayerID() const {
    unsigned __int64 id = playerID;
    if (!id) {
      id = 0;
      if (fileID[0]) {
        const char *p = strpbrk(fileID, string_780);
        if (p)
          id = TranslateFileIDToPlayerID_char(p + 1);
      }
    }
    return id;
  }
};

class BSScrapArrayAllocator {
public:
  void *allocator;
  BSFixedString *data;
  unsigned capacity;
};

struct BSScrapStringArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  BSScrapStringArray() {
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
  }
  ~BSScrapStringArray() {
    BSFixedString *p = allocator.data;
    if (p) {
      unsigned n = base.size;
      if (n) {
        size_t count = n;
        do {
          BSFixedString_dtor(p);
          ++p;
        } while (--count);
      }
      BSScrapArrayAllocator_Deallocate(&allocator);
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
  unsigned size() const { return base.size; }
  struct iterator {
    BSFixedString *item;
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
  };
  iterator begin() {
    BSFixedString *p = allocator.data;
    if (!base.size)
      p = 0;
    iterator it;
    it.item = p;
    return it;
  }
  iterator end() {
    BSFixedString *p = 0;
    if (base.size)
      p = allocator.data + base.size;
    iterator it;
    it.item = p;
    return it;
  }
};

struct LoadGameMissingContentCallBack {
  const void *const *vtable;
  unsigned refCount;
  LoadGameMissingContentCallBack() : refCount(0) { vtable = LoadGameMissingContentCallBack_vftable; }
  static void *operator new(size_t size) { return MemoryManager_Allocate(MemoryManager::GetSingleton(), size, 0, false); }
};

class BGSSaveLoadFile {
public:
  char fileName[MAX_PATH];
  static void operator delete(void *p) { MemoryManager_Deallocate(MemoryManager::GetSingleton(), p, false); }
  ~BGSSaveLoadFile() { BGSSaveLoadFile_dtor(this); }
};

struct BGSSaveLoadFileEntry {
  const char *fileName;
};

class BGSSaveLoadManager {
public:
  virtual ~BGSSaveLoadManager();
  struct SaveGameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return !(size > 0); }
    unsigned length() const { return size; }
    BGSSaveLoadFileEntry **dataPtr() const { return static_cast<BGSSaveLoadFileEntry **>(data); }
    BGSSaveLoadFileEntry *&operator[](unsigned i) const { return dataPtr()[i]; }
    BGSSaveLoadFileEntry *lookup(unsigned i) const {
      if (empty())
        return 0;
      return (*this)[i];
    }
  } SaveGameListA;
  char pad20[0xd8 - 0x20];
  unsigned __int64 DisplayPlayerID;
  BSFixedString SavefileNameToDelete;
  char pade8[0x130 - 0xe8];
  BGSSaveLoadFile *pSaveLoadFile;

  bool DoLoadGame(const char *apFileName, int aiDeviceID, unsigned auiOutputStats, bool aCheckForMods,
                  bool abIgnoreMissingContent);
};

// The retail build has nothing to wait for once the file is closed.
static inline bool IsSaveFileBusy(const char *) { return false; }
static inline bool IsModdedSave(const char *apFileName) {
  SavefileMetadata metadata;
  SavefileMetadata_FillDataFromFileName(&metadata, apFileName);
  return metadata.IsModded();
}

// src: PC_PDB_2019 0x140ced6f0
bool BGSSaveLoadManager::DoLoadGame(const char *apFileName, int aiDeviceID, unsigned auiOutputStats,
                                    bool aCheckForMods, bool abIgnoreMissingContent) {
  MemoryContextScope memoryContext(0x58);
  ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  char pfileNameCopy[MAX_PATH];
  if (pSaveLoadFile)
    strcpy_s(pfileNameCopy, BGSSaveLoadFile_GetFileName(pSaveLoadFile));
  else if (apFileName)
    strcpy_s(pfileNameCopy, apFileName);

  BGSSaveLoadFile *pfile = 0;
  if (aCheckForMods && !IsModdedSave(pfileNameCopy) && TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_17, false)) {
    strcpy_s(pLoadGameMissingContentFileName, apFileName);
    iLoadGameMissingContentDeviceID = aiDeviceID;
    uiLoadGameMissingContentOutputStats = auiOutputStats;
    LoadGameMissingContentType = 0x8000;
    MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_39, string_2, "$LoadVanillaSaveWithMods",
                  reinterpret_cast<IMessageBoxCallback *>(new LoadGameMissingContentCallBack), 6, false, false);
  } else {
    pfile = pSaveLoadFile;
    if (!pfile) {
      char pfileName[MAX_PATH];
      strcpy_s(pfileName, apFileName);
      size_t length = strlen(pfileName);
      if (length < 4 || _stricmp(pfileName + length - 4, ".fos") != 0)
        strcat_s(pfileName, ".fos");
      char psavesDirectory[MAX_PATH];
      strcpy_s(psavesDirectory, BSUtilities_pPersonalPath);
      strcat_s(psavesDirectory, sLocalSavePath_uValue_str);
      CreateDirectoryA(psavesDirectory, 0);
      char pfullPath[MAX_PATH];
      strcpy_s(pfullPath, psavesDirectory);
      strcat_s(pfullPath, pfileName);
      pfile = BGSSaveLoadFile_CreateFileA(pfullPath, false, 0x200000);
      if (pfile) {
        BGSSaveLoadFile_SetSaveFileName(pfile, apFileName);
        BGSSaveLoadFile_Open(pfile);
      }
    }
  }

  bool result = false;
  if (pfile) {
    bool ignoreMissingContent = abIgnoreMissingContent;
    if (!bDisplayMissingContentDialogue_uValue_str)
      ignoreMissingContent = true;
    if (BGSSaveLoadFile_Open(pfile)) {
      if (BGSSaveLoadManager_LoadGameHeader(this, pfile, true)) {
        BSScrapStringArray missingfilesA;
        result = BGSSaveLoadGame_LoadGame(pSaveLoadGame_2, pfile, ignoreMissingContent, &missingfilesA);
        if (result) {
          SavefileMetadata nameParser;
          SavefileMetadata_FillDataFromFileName(&nameParser, pfile->fileName);
          BGSSaveLoadManager_SetCurrentPlayerID(this, nameParser.GetPlayerID());
          BGSSaveLoadManager_EndLoadGame(this);
        } else {
          strcpy_s(pLoadGameMissingContentFileName, apFileName);
          iLoadGameMissingContentDeviceID = aiDeviceID;
          uiLoadGameMissingContentOutputStats = auiOutputStats;
          LoadGameMissingContentType = 0x100;
          BSString msgText(sSaveGameContentIsMissing_uValue_str);
          if (missingfilesA.size() != 0) {
            msgText += string_35;
            int remaining = 10;
            BSScrapStringArray::iterator it = missingfilesA.begin();
            BSScrapStringArray::iterator end = missingfilesA.end();
            for (; it != end; ++it) {
              msgText += string_35;
              const char *title = BSGameDataSystemUtility_GetDLCTitleForDLCMasterFile(BSFixedString_QString(it.item));
              if (!title)
                title = BSFixedString_QString(it.item);
              msgText += title;
              if (--remaining == 0) {
                msgText += string_783;
                break;
              }
            }
          }
          LoadGameMissingContentCallBack *pcallback = new LoadGameMissingContentCallBack;
          char *ptext = msgText.pString;
          MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_39, string_2, ptext ? ptext : string_2,
                        reinterpret_cast<IMessageBoxCallback *>(pcallback), 6, false, false);
          if (ptext)
            MemoryManager_Deallocate(MemoryManager::GetSingleton(), ptext, false);
        }
      } else {
        result = false;
      }
    }
    if (pfile != pSaveLoadFile) {
      char pfileName[MAX_PATH];
      strcpy_s(pfileName, pfile->fileName);
      delete pfile;
      while (IsSaveFileBusy(pfileName)) {
      }
    }
  }

  if (result) {
    if (auiOutputStats) {
      char pfullPath[MAX_PATH];
      BGSSaveLoadManager_GetFullPath(this, apFileName, pfullPath, false);
      BGSSaveLoadStatsMap_OutputSaveLoadStats(pfullPath, auiOutputStats);
    }
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6 && _strnicmp(pfileNameCopy, "Exitsave", 8) == 0) {
      char pdeletefile[MAX_PATH];
      strcpy_s(pdeletefile, pfileNameCopy);
      BSFixedString_operator_shl(&SavefileNameToDelete, pdeletefile);
      BGSSaveLoadManager_DeleteSaveFile(this, BSFixedString_QString(&SavefileNameToDelete), -1, false);
      {
        BSFixedString empty;
        BSFixedString_operator_assign_BSFixedString_2(&SavefileNameToDelete, BSFixedString_ctor_void(&empty));
        BSFixedString_dtor(&empty);
      }
      if (!BGSSaveLoadManager_UpdatePlayerIDUsed(this, DisplayPlayerID)) {
        BGSSaveLoadManager_BuildSaveGameList(this, DisplayPlayerID);
        BGSSaveLoadFileEntry *entry = SaveGameListA.lookup(SaveGameListA.length() - 1);
        if (entry)
          BGSSaveLoadManager_SetMostRecentSaveGame(this, entry->fileName, aiDeviceID);
      }
    } else {
      BGSSaveLoadManager_SetMostRecentSaveGame(this, pfileNameCopy, aiDeviceID);
    }
  }
  return result;
}
}   // namespace ns_BGSSaveLoadManager_DoLoadGame

// @f4 0x140cee030
namespace ns_BGSSaveLoadManager_Quickload {
class MemoryManager
{
public:
	void Deallocate(void* apMemory, bool abAligned);
	static MemoryManager& GetSingleton();

protected:
	static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* begin() { return !size ? 0 : static_cast<T*>(this->data); }
	T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
	T* rbegin() { return !size ? 0 : static_cast<T*>(this->data) + (size - 1); }
	T* rend() { return !size ? 0 : static_cast<T*>(this->data) - 1; }

	void clear()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

class BGSSaveLoadFileEntry
{
public:
	~BGSSaveLoadFileEntry();
	bool IsQuicksave();

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	char* pFileName;
};

namespace BSJobs
{
	class JobList
	{
	public:
		void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
		void Submit(JobList* apParent, bool abWait);
		bool TryWait();
		void BSJobs_JobList_Reset();
		void Reset() { BSJobs_JobList_Reset(); }
	};
}

extern BSJobs::JobList LoadGameJob_JList;

class BGSSaveLoadManager;

namespace LoadGameJob
{
	void JobFn(void* apData);

	struct Data
	{
		Data(BGSSaveLoadManager* apManager, const char* apFileName) : pManager(apManager), pFileName(apFileName), iDeviceID(-1), uiFlags(0), bUnk38(false), bUnk39(true), bLoaded(false) {}

		BGSSaveLoadManager* pManager;
		const char* pFileName;
		int iDeviceID;
		unsigned int uiFlags;
		bool bUnk38;
		bool bUnk39;
		bool bLoaded;
	};
}

class Main
{
public:
	static void ProcessWindowsMessages();
};

class SaveLoadMessageTypeEvent
{
public:
	SaveLoadMessageTypeEvent(int aiType, bool abValue) : iType(aiType), bValue(abValue) {}

	int iType;
	bool bValue;
};

template <class Event>
class BSTEventSource
{
public:
	void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* apList);

		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<Event> Source;
	};

	uint64_t unk00;
	uint64_t unk08;
	char EventSourceList[0x10];
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* BSTSingletonSDMBase_pinstanceS_173;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_72[];

class BGSSaveLoadManager
{
public:
	virtual ~BGSSaveLoadManager();

	void BuildSaveGameList(unsigned __int64 auiPlayerID);
	bool Quickload();

	__forceinline bool LoadQuicksave()
	{
		for (BGSSaveLoadFileEntry** it = SaveGameListA.rbegin(); it != SaveGameListA.rend(); --it)
		{
			if ((*it)->IsQuicksave())
			{
				const char* fileName = (*it)->pFileName;
				if (fileName && *fileName)
				{
					LoadGameJob::Data job(this, fileName);
					LoadGameJob_JList.AddJob(LoadGameJob::JobFn, &job, 0);
					LoadGameJob_JList.Submit(0, false);
					while (!LoadGameJob_JList.TryWait())
						Main::ProcessWindowsMessages();
					LoadGameJob_JList.Reset();
					if (job.bLoaded)
						return true;
				}
				break;
			}
		}
		return false;
	}


	BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
	bool bIsSaveListBuilt;
	unsigned int iSaveGameCount;
	char pad28[0xa8];
	unsigned __int64 CurrentPlayerID;
};

// src: PC_PDB_2019 0x140cee030
bool BGSSaveLoadManager::Quickload()
{
	BuildSaveGameList(CurrentPlayerID);
	bool loaded = LoadQuicksave();
	if (!loaded)
	{
		SaveLoadMessageTypeEvent event(5, true);
		if (!BSTSingletonSDMBase_pinstanceS_173)
			BSTSingletonSDMBase_pinstanceS_173 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_72) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(BSTSingletonSDMBase_pinstanceS_8->EventSourceList);
		BSTSingletonSDMBase_pinstanceS_173->Source.Notify(event);
	}
	for (BGSSaveLoadFileEntry* entry : SaveGameListA)
		delete entry;
	SaveGameListA.clear();
	bIsSaveListBuilt = false;
	iSaveGameCount = 0;
	return loaded;
}
}   // namespace ns_BGSSaveLoadManager_Quickload

// @f4 0x140cee660
namespace ns_BGSSaveLoadManager_ConvertSaveGames {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall
FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *,
                                                                void *);
extern "C" __declspec(dllimport) int __stdcall
FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *);

extern char BSUtilities_pPersonalPath[];
extern const char *sLocalSavePath_uValue_str;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned NiFile_ms_iSeekSet, NiFile_ms_iSeekCur;
extern int BSsprintf_char_u_int64_char(char *, size_t, const char *, ...);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager;
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};
class NiFile {
public:
  enum OpenMode { ReadOnly, WriteOnly };
};
class BSFile {
public:
  BSFile(const char *, NiFile::OpenMode, size_t, bool);
  virtual ~BSFile();
  virtual char *GetBuffer();
  virtual void SeekRelative(__int64);
  virtual size_t GetPosition() const;
  virtual void GetBufferInfo(void *);
  virtual size_t ReadData(void *, size_t);
  virtual size_t WriteData(const void *, size_t);
  virtual void Seek(__int64, int);
  virtual size_t GetFileSize() const;
  virtual bool Open(bool, bool);
  size_t position;
  char fileState[0x1a0];
  static void *operator new(size_t size) {
    return MemoryManager_Allocate(MemoryManager::GetSingleton(), size, 0, false);
  }
  size_t Read(void *buffer, size_t size) {
    size_t n = ReadData(buffer, size);
    position += n;
    return n;
  }
  size_t Write(const void *buffer, size_t size) {
    size_t n = WriteData(buffer, size);
    position += n;
    return n;
  }
};
class BGSSaveLoadManager {
public:
  void ConvertSaveGames();
};

// src: PC_PDB_2019 0x140cee660
void BGSSaveLoadManager::ConvertSaveGames() {
  WIN32_FIND_DATAA data;
  char psavesDirectory[MAX_PATH], searchPath[MAX_PATH];
  strcpy_s(psavesDirectory, BSUtilities_pPersonalPath);
  strcat_s(psavesDirectory, sLocalSavePath_uValue_str);
  CreateDirectoryA(psavesDirectory, 0);
  strcpy_s(searchPath, "XBoxSaves\\*");
  strcat_s(searchPath, ".fos");
  HANDLE files = FindFirstFileA(searchPath, &data);
  if (files != reinterpret_cast<HANDLE>(-1)) {
    do {
      if (data.nFileSizeLow) {
        char poldSavePath[MAX_PATH], pnewSavePath[MAX_PATH];
        BSsprintf_char_u_int64_char(poldSavePath, sizeof(poldSavePath), "XBoxSaves\\%s",
                      data.cFileName);
        BSFile *input =
            new BSFile(poldSavePath, NiFile::ReadOnly, 0x200000, false);
        input->Open(false, false);
        BSsprintf_char_u_int64_char(pnewSavePath, sizeof(pnewSavePath), "%s%s",
                      psavesDirectory, data.cFileName);
        size_t length = strlen(pnewSavePath);
        strcpy_s(pnewSavePath + length - 4, sizeof(pnewSavePath) + 4 - length,
                 ".fos");
        BSFile *output =
            new BSFile(pnewSavePath, NiFile::WriteOnly, 0x200000, false);
        output->Open(false, false);
        void *buffer =
            MemoryManager_Allocate(MemoryManager::GetSingleton(), 0xaa000, 0, false);
        size_t remaining = data.nFileSizeLow;
        input->Seek(0xd000, NiFile_ms_iSeekSet);
        remaining -= 0xd000;
        bool first = true;
        while (remaining) {
          unsigned bytes = 0xaa000;
          if (first)
            bytes -= 0x1000;
          size_t n = input->Read(buffer, bytes);
          if (n)
            output->Write(buffer, n);
          unsigned skip = first ? 0x4000 : 0x2000;
          input->Seek(skip, NiFile_ms_iSeekCur);
          remaining -= n + skip;
          first = false;
        }
        delete output;
        delete input;
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), buffer, false);
        DeleteFileA(poldSavePath);
      }
    } while (FindNextFileA(files, &data));
    FindClose(files);
  }
}
}   // namespace ns_BGSSaveLoadManager_ConvertSaveGames

// @f4 0x140cefc30
namespace ns_BGSSaveLoadManager_IsSaveFileNameModded {
struct SavefileMetadata
{
    char szFileName[260];                 // fixed path buffer (strcpy_s 0x104)
    uint32_t uiUnknown104;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint32_t uiUnknown118;
    uint32_t uiUnknown11C;
    uint64_t uiUnknown120;
    void* pUnknown128;
    uint32_t uiUnknown130;
    uint32_t uiUnknown134;
    void* pUnknown138;
    uint32_t uiUnknown140;
    uint32_t uiUnknown144;
    void* pUnknown148;
    uint32_t uiUnknown150;
    uint32_t uiUnknown154;
    bool bUnknown158;
    bool bUnknown159;
    bool bUnknown15A;
    bool bModded;                         // guess: set from the file name
    bool bUnknown15C;

    SavefileMetadata()
        : uiUnknown110(0), uiUnknown118(0), uiUnknown11C(0), uiUnknown120(0), pUnknown128(0), uiUnknown130(0),
          pUnknown138(0), uiUnknown140(0), pUnknown148(0), uiUnknown150(0), bUnknown158(false),
          bUnknown159(false), bUnknown15A(false), bModded(false), bUnknown15C(false)
    {
        memset(szFileName, 0, sizeof(szFileName));
    }
    ~SavefileMetadata();
    void FillDataFromFileName(const char* apFileName);
};

class BGSSaveLoadManager
{
public:
    static bool IsSaveFileNameModded(char const* apSaveFileName);
};

// src: PC_PDB_2019 0x140cefc30
bool BGSSaveLoadManager::IsSaveFileNameModded(char const* apSaveFileName)
{
    if (apSaveFileName)
    {
        SavefileMetadata nameParser;
        nameParser.FillDataFromFileName(apSaveFileName);
        return nameParser.bModded;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameModded

// @f4 0x140cf0800
namespace ns_BGSSaveLoadManager_ExecuteSystemUtilityLoad {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSaveDataSystemUtilityFile;
class BSSystemUtility;

extern void MemoryManager_CleanCompactingStore(MemoryManager* apManager, bool abFull);
extern void BSSystemUtility_Update(BSSystemUtility* apUtility);

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
        RESULT_OK = 0
    };

    class SaveDataEntry
    {
    public:
        struct FileTime
        {
            uint32_t dwLowDateTime;
            uint32_t dwHighDateTime;
        };

        SaveDataEntry()
            : bValid(false)
            , uiMetadata(0)
            , usDeviceID(0)
            , usFlags(0)
        {
            cFileName[0] = '\0';
            memset(&stFileTime, 0, sizeof(stFileTime));
        }

        char cFileName[0x104];       // +0x000
        FileTime stFileTime;         // +0x104
        bool bValid;                 // +0x10C
        char cDetail[0x10B];         // +0x10D
        uint64_t uiMetadata;         // +0x218
        uint16_t usDeviceID;         // +0x220
        uint16_t usFlags;            // +0x222
    };

    static BSSaveDataSystemUtility& QInstance();
    bool GetMostRecentlyAccessedSaveDataEntry(SaveDataEntry& arEntry);

    virtual ~BSSaveDataSystemUtility();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void FindSaveData(const char* apPattern, SaveDataEntry& arEntry, uint32_t auiFlags);
    virtual void Slot7();
    virtual void Slot8();
    virtual void LoadSaveFile(BSSaveDataSystemUtilityFile* apFile);
    virtual void Slot10();
    virtual void Slot11();
    virtual void LoadAutoSaveFile(BSSaveDataSystemUtilityFile* apFile);

    uint8_t aBaseData[0x250];        // +0x008
    RESULT eLastResult;              // +0x258
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void SetLostFocus(bool abLostFocus);

    BSSaveDataSystemUtility& GetSaveDataSystemUtility()
    {
        return BSSaveDataSystemUtility::QInstance();
    }
};

class BSSaveDataSystemUtilityFile
{
public:
    typedef void (*CompleteCallbackFn)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);

    uint8_t aHeaderData[0x1B0];           // +0x000
    char cFileName[0x100];                // +0x1B0
    bool bAutoLoad;                       // +0x2B0
    uint8_t aBodyData[0x7DF];             // +0x2B1
    CompleteCallbackFn pCompleteCallback; // +0xA90
};

class BGSSaveLoadFile
{
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSSaveLoadFile(const char* apFileName, bool abWrite, uint32_t auiFlags);
    void SetSaveFileName(const char* apFileName);

    uint8_t aFileState[0x108];                 // +0x000
    BSSaveDataSystemUtilityFile* pSysUtilFile; // +0x108
    uint64_t uiTailState;                      // +0x110
};

class BGSSaveLoadManager
{
public:
    bool ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock);

protected:
    static void SysUtilLoadCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t aManagerData[0x130];     // +0x000
    BGSSaveLoadFile* pSaveLoadFile;  // +0x130
    bool bReturnedFromSysUtil;       // +0x138
    bool bSysUtilLoadDataComplete;   // +0x139
};

// src: PC_PDB_2019 0x140cf0800
bool BGSSaveLoadManager::ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock)
{
    if (bSysUtilLoadDataComplete == true)
        return false;

    if (!abAutoLoad)
        BSSystemUtility::QInstance().SetLostFocus(true);

    BGSSaveLoadFile* pFile = new BGSSaveLoadFile("SaveData", false, 0);
    pFile->SetSaveFileName("SaveData");
    pSaveLoadFile = pFile;

    BSSaveDataSystemUtilityFile* pSysFile = pFile->pSysUtilFile;
    bool bResult = true;
    pSysFile->pCompleteCallback = &BGSSaveLoadManager::SysUtilLoadCompleteCallback;
    bReturnedFromSysUtil = false;

    if (abAutoLoad == true)
    {
        BSSaveDataSystemUtility::SaveDataEntry entry;
        if (abMostRecentlyAccessed)
        {
            if (!BSSystemUtility::QInstance().GetSaveDataSystemUtility().GetMostRecentlyAccessedSaveDataEntry(entry))
                BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }
        else
        {
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }

        if (strlen(entry.cFileName) != 0)
        {
            strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), entry.cFileName);
            pSysFile->bAutoLoad = true;
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadAutoSaveFile(pFile->pSysUtilFile);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), "-SAVE-");
        BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadSaveFile(pFile->pSysUtilFile);
    }

    if (bResult)
    {
        if (abBlock)
        {
            while (!bReturnedFromSysUtil)
            {
                BSSystemUtility_Update(&BSSystemUtility::QInstance());
                Sleep(30);
            }
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
        else if (bReturnedFromSysUtil)
        {
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
    }

    MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
    return bResult;
}
}   // namespace ns_BGSSaveLoadManager_ExecuteSystemUtilityLoad

// @f4 0x140cf0ba0
namespace ns_BGSSaveLoadManager_CopySaveGames {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
int BSprintf(const char* apFormat, ...);

namespace SettingHandlerMap
{
void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick;

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum AccessMode
    {
        AM_READ = 0
    };
    enum OpenMode
    {
        OM_EXISTING = 0
    };

    BSSystemFile(const char* apPath, AccessMode aeAccess, OpenMode aeOpen, bool abSynchronous, unsigned __int64 auiBufferSize,
                 bool abNoBuffering);
    ~BSSystemFile();

    bool IsValid() const { return (uiState & 0x3fffffff) == 0; }
    ErrorCode GetSize(unsigned __int64& aruiSize)
    {
        ErrorCode eError = DoGetSize(aruiSize);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead)
    {
        ErrorCode eError = DoRead(apBuffer, auiSize, aruiRead);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }

private:
    ErrorCode DoGetSize(unsigned __int64& aruiSize) const;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead) const;

public:
    unsigned int uiState;
    unsigned int unk04;
    void* hFile;
};

struct FindData
{
    unsigned int dwFileAttributes;
    unsigned int unk04[10];
    char cFileName[260];
    char cAlternateFileName[14];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& abComplete);

    uint8_t unk000[0x110];
    FindData kFindData;
    uint8_t unk250[0x10];
};

struct BSSaveDataSystemUtilityImage
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiSize;
    void* pData;

    BSSaveDataSystemUtilityImage& operator=(const BSSaveDataSystemUtilityImage& arOther)
    {
        uiWidth = arOther.uiWidth;
        uiHeight = arOther.uiHeight;
        uiSize = arOther.uiSize;
        pData = arOther.pData;
        return *this;
    }
};

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
    };

    static BSSaveDataSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void SaveData(class BSSaveDataSystemUtilityFile* apFile);

    uint64_t unk08;
    char eState;
};

class BSSaveDataSystemUtilityFile
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void* GetBuffer();

    uint8_t unk008[0x1a8];
    char cTitle[0x101];
    char cSubTitle[0x80];
    char cDetail[0x400];
    uint8_t unk731[0x11f];
    BSSaveDataSystemUtilityImage kIconImage;
    uint8_t unk868[0x200];
    BSSaveDataSystemUtilityImage kBackgroundImage;
    uint8_t unk880[0x8];
    void (*pCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);
};

class BSMsgDialogSystemUtility
{
public:
    static BSMsgDialogSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Unk01();
    virtual void ShowMessage(const char* apMessage, unsigned int auiMilliseconds);
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    BSMsgDialogSystemUtility& GetMsgDialog() { return BSMsgDialogSystemUtility::QInstance(); }
    BSSaveDataSystemUtility& GetSaveData() { return BSSaveDataSystemUtility::QInstance(); }
};

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apName, bool abWrite, unsigned int auiSize);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    uint8_t unk000[0x108];
    BSSaveDataSystemUtilityFile* pFile;
    uint64_t unk110;
};

class BGSSaveLoadFileEntry
{
public:
    BGSSaveLoadFileEntry(const char* apFileName, int aiDeviceID);
    ~BGSSaveLoadFileEntry();

    const char* GetPlayerName();
    unsigned int GetPlayerLevel();
    const char* GetPlayTime();
    const char* GetLocation()
    {
        if (!pLocation)
            LoadData();
        return pLocation;
    }
    const char* GetPlayerRaceName()
    {
        LoadData();
        return pRaceName;
    }

protected:
    void LoadData();

public:
    char* pFileName;
    char* pPlayerName;
    char* pRaceName;
    char* pLocation;
    uint8_t unk20[0x44];
    bool bLoaded;
    uint8_t unk65[0xb];
};

class BGSSaveLoadHeader
{
public:
    static void LoadHeaderData(BGSSaveLoadFile* apFile, BGSSaveLoadFileEntry& arEntry);
};

extern const char* sLevelAbbrev_uValue_str;
extern const char* sDefaultPlayerName_uValue_str;
extern const char* sPlayTime_uValue_str;
extern const char string_798[];
extern const char string_139[];

class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();

    void CopySaveGames(bool bFromMemoryStick);

protected:
    static void SysUtilSaveCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t unk008[0x128];
    BGSSaveLoadFile* pSaveLoadFile;
    uint8_t unk138[0x18];
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
};

// src: PC_PDB_2019 0x140cf0ba0
void BGSSaveLoadManager::CopySaveGames(bool bFromMemoryStick)
{
    bool bOldCopySetting = bCopySaveGameToHostOrMemStick.uValue.b;
    bCopySaveGameToHostOrMemStick.uValue.b = false;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);

    char cpath[0x104];
    strcat_s(cpath, 0x104, "Saves");
    strcat_s(cpath, 0x104, "/");
    BSSystemDir systemDir(cpath);
    bool bisComplete = false;
    BSSystemFile::ErrorCode eError = systemDir.NextEntry(bisComplete);
    while (!bisComplete && eError == BSSystemFile::EC_NONE)
    {
        if (systemDir.kFindData.dwFileAttributes & 0x2a0)
        {
            const char* pName = systemDir.kFindData.cFileName;
            if (!_strnicmp(pName + strlen(pName) - 4, ".fos", 4))
            {
                char cfileName[0x104];
                FormatTextBuffer(cfileName, 0x104, "%s%s", cpath, systemDir.kFindData.cFileName);
                BSSystemFile systemFile(cfileName, BSSystemFile::AM_READ, BSSystemFile::OM_EXISTING, false, 0, false);
                if (systemFile.IsValid())
                {
                    unsigned __int64 uifileSize = 0;
                    systemFile.GetSize(uifileSize);
                    BGSSaveLoadFile* pSaveLoadFile = new BGSSaveLoadFile("SaveData", false, (unsigned int)uifileSize);
                    BSSaveDataSystemUtilityFile* pFile = pSaveLoadFile->pFile;
                    unsigned __int64 uibytesRead = 0;
                    systemFile.Read(pFile->GetBuffer(), uifileSize, uibytesRead);
                    if (systemFile.IsValid())
                    {
                        char cmessage[0x104];
                        FormatTextBuffer(cmessage, 0x104, "Copying the save game file to the target...\n\n");
                        strcat_s(cmessage, 0x104, cfileName);
                        BSSystemUtility::QInstance().GetMsgDialog().ShowMessage(cmessage, 1000);

                        BGSSaveLoadFileEntry entry(cfileName, 0);
                        BGSSaveLoadHeader::LoadHeaderData(pSaveLoadFile, entry);
                        entry.bLoaded = true;
                        strcpy_s(pFile->cTitle, 0x100, "-SAVE-PLAYER-");
                        strcpy_s(pFile->cSubTitle, 0x80,
                                 (entry.GetLocation() && strlen(entry.GetLocation())) ? entry.GetLocation() : "Location");
                        const char* pPlayTime = entry.GetPlayTime() ? entry.GetPlayTime() : sPlayTime_uValue_str;
                        const char* pRaceName = entry.GetPlayerRaceName() ? entry.GetPlayerRaceName() : string_139;
                        const char* pPlayerName = entry.GetPlayerName() ? entry.GetPlayerName() : sDefaultPlayerName_uValue_str;
                        char cstring[0x100];
                        const char* pLevelText = sLevelAbbrev_uValue_str;
                        FormatTextBuffer(cstring, 0x100, string_798, pPlayerName, pLevelText, entry.GetPlayerLevel(),
                                         pRaceName, sPlayTime_uValue_str, pPlayTime);
                        strcpy_s(pFile->cDetail, 0x400, cstring);
                        pFile->kIconImage = SaveDataIconEncodedImage;
                        pFile->kBackgroundImage = SaveDataBackgroundImage;
                        pFile->pCompleteCallback = SysUtilSaveCompleteCallback;
                        this->pSaveLoadFile = pSaveLoadFile;
                        BSSystemUtility::QInstance().GetSaveData().SaveData(pFile);
                        while (BSSystemUtility::QInstance().GetSaveData().eState == 1)
                            Sleep(10);
                    }
                    else
                    {
                        BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to read the save game file buffer %s.\n",
                                 cfileName);
                    }
                }
                else
                {
                    BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to open the save game file %s.\n", cfileName);
                }
            }
        }
        eError = systemDir.NextEntry(bisComplete);
    }

    bCopySaveGameToHostOrMemStick.uValue.b = bOldCopySetting;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);
}
}   // namespace ns_BGSSaveLoadManager_CopySaveGames

// @f4 0x140cf1130
namespace ns_BGSSaveLoadManager_BufferSceneScreenShot {
extern __declspec(thread) int etMemContextS_2;     // memory context (TLS)
extern __declspec(thread) void* BSGraphics_pCurContext;   // TLS pointer tested before the screenshot

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
	~AutoMemContext() { etMemContextS_2 = iOld; }
	int iOld;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& rhs)
	{
		if (m_pObject != rhs.m_pObject)
		{
			T* pOld = m_pObject;
			T* pNew = rhs.m_pObject;
			if (pNew) pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld) pOld->DecRefCount();
		}
		return *this;
	}
	T* m_pObject;
};

class NiTexture : public NiRefObject {};

namespace BSGraphics { enum Usage { USAGE_DEFAULT = 0 }; }
namespace ScreenShot { void BufferScreenShot(NiPointer<NiTexture>& rspTexture, unsigned int uiWidthDiv, unsigned int uiHeightDiv, BSGraphics::Usage eUsage); }

class Sky { public: void Update(float afTime); };
struct SkyOwner { char pad[0x98]; Sky* pSky; };
extern SkyOwner* tes_2;
extern float Main_fFrameAnimTime;

class BGSSaveLoadManager
{
public:
	void BufferSceneScreenShot();
	char pad[0x198];
	NiPointer<NiTexture> spScreenshot;   // 198
};

// src: PC_PDB_2019 0x140cf1130
void BGSSaveLoadManager::BufferSceneScreenShot()
{
	AutoMemContext kMemContext(0x59);
	tes_2->pSky->Update(Main_fFrameAnimTime);
	NiPointer<NiTexture> ptextureScreenshot;
	if (BSGraphics_pCurContext)
		ScreenShot::BufferScreenShot(ptextureScreenshot, 1, 3, (BSGraphics::Usage)3);
	spScreenshot = ptextureScreenshot;
}
}   // namespace ns_BGSSaveLoadManager_BufferSceneScreenShot

// @f4 0x140cf1c80
namespace ns_BGSSaveLoadManager_ProcessEvent {
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);

class BSFixedString {
public:
  const char *pData;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  unsigned QLength() const;
  bool operator==(const BSFixedString &o) const { return pData == o.pData; }
  bool operator!=(const BSFixedString &o) const { return pData != o.pData; }
};

enum BSEventNotifyControl { kContinue = 0, kStopSending = 1 };
template <class T> class BSTEventSource;
namespace SPECIALMenuEvent {
struct NameChangedEvent {
  const char *name;
  bool bChanged;
};
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &arEvent, BSTEventSource<T> *);
};

struct PlayerEntry {
  unsigned __int64 key;
  BSFixedString value;
  PlayerEntry *next;
};
struct PlayerMap {
  void *mapBase;
  unsigned traits, capacity, freeCount, lastFree;
  PlayerEntry *sentinel;
  void *allocator;
  PlayerEntry *entries;
  __forceinline bool find(const unsigned __int64 &key, PlayerEntry *&found) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
    found = 0;
    if (entries) {
      PlayerEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(const unsigned __int64 &key, BSFixedString &out) const {
    PlayerEntry *entry;
    bool found = find(key, entry);
    if (found)
      out = entry->value;
    return found;
  }
};

extern const char *sDefaultPlayerName_uValue_str;

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  char pad08[0x70 - 8];
  PlayerMap PlayerIDNameMap;
  char pad_after[0xd0 - 0x70 - sizeof(PlayerMap)];
  unsigned __int64 CurrentPlayerID;
  void CreateNewPlayerID();
  virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                            BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
};

// src: PC_PDB_2019 0x140cf1c80
BSEventNotifyControl BGSSaveLoadManager::ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                                      BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *) {
  if (arEvent.bChanged) {
    BSFixedString currentname;
    if (!CurrentPlayerID ||
        (PlayerIDNameMap.get(CurrentPlayerID, currentname) && currentname.QLength() &&
         currentname != BSFixedString(arEvent.name) && currentname != BSFixedString(sDefaultPlayerName_uValue_str)))
      CreateNewPlayerID();
  }
  return kContinue;
}
}   // namespace ns_BGSSaveLoadManager_ProcessEvent

// @f4 0x140cf2e10
namespace ns_BGSSaveLoadManager_AddSaveGame {
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
};

struct SavefileMetadata {
    char FileNameA[260];
};

class BGSSaveLoadFileEntry {
public:
    char *pFileName, *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
    int iVersion;
    unsigned uiSaveGameNumber, iPlayerLevel;
    float fLevelProgress, fLevelThreshold;
    unsigned iScreenshotWidth, iScreenshotHeight, iScreenshotOffset;
    uint64_t FileTime, SaveTime;
    int iDeviceID;
    bool bLoaded, bCorrupt, NeedsSync;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    BGSSaveLoadFileEntry(const char*, int);
    void CalculateFileTime();
};

extern int SaveFileSort(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

class SaveGameArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSSaveLoadFileEntry** Entries() const {
        return static_cast<BGSSaveLoadFileEntry**>(data);
    }
    __forceinline void InsertSorted(BGSSaveLoadFileEntry* entry) {
        int first = 0, last = size;
        unsigned index = static_cast<unsigned>(-1);
        if (last == 0) {
            index = 0;
        } else {
            --last;
            while (first <= last && index == -1) {
                int mid = first + ((last - first) >> 1);
                int order = SaveFileSort(entry, Entries()[static_cast<unsigned>(mid)]);
                if (order > 0)
                    first = mid + 1;
                else if (order < 0)
                    last = mid - 1;
                else
                    index = mid;
            }
            if (index == -1)
                index = first;
        }
        if (index != -1) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            if (InsertUninitialized(functor, data, capacity, index, sizeof(entry))) {
                new (Entries() + static_cast<unsigned>(index)) BGSSaveLoadFileEntry*(entry);
            }
        }
    }
};

class BGSSaveLoadManager {
    void* eventSink;
    SaveGameArray SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned iSaveGameCount;
protected:
    BGSSaveLoadFileEntry* AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID);
};

// src: PC_PDB_2019 0x140cf2e10
BGSSaveLoadFileEntry* BGSSaveLoadManager::AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID) {
    BGSSaveLoadFileEntry* entry = 0;
    MemoryContextScope scope(0x58);
    char pfileName[260];
    strcpy_s(pfileName, sizeof(pfileName), arSaveMetaData.FileNameA);
    const size_t length = strlen(pfileName);
    if (length > 4) {
        const char* extension = pfileName + length - 4;
        if (_stricmp(extension, ".fos") == 0) {
            pfileName[length - 4] = '\0';
            entry = new BGSSaveLoadFileEntry(pfileName, aiDeviceID);
            entry->CalculateFileTime();
            SaveGameListA.InsertSorted(entry);
            ++iSaveGameCount;
        }
    }
    return entry;
}
}   // namespace ns_BGSSaveLoadManager_AddSaveGame

// @f4 0x140cf4570
namespace ns_lambda_5e6a89b4_operator_call {
typedef unsigned long long u64;
extern "C" __declspec(dllimport) char *strpbrk(const char *, const char *);
extern "C" __declspec(dllimport) int strcpy_s(char *, unsigned __int64, const char *);
extern "C" __declspec(dllimport) int strcat_s(char *, unsigned __int64, const char *);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" unsigned __int64 strlen(const char *);

class BSFixedString {
public:
  const char *data;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  unsigned QLength() const;
  const char *QString() const;
  BSFixedString &operator=(const char *);
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, u64 auiData, unsigned aInitialValue);
}
extern u64 TranslateFileIDToPlayerID_char(const char *apFileID);
extern void TranslatePlayerIDToPlayerNameSuffix_u_int64_BSFixedString(u64 aPlayerID, BSFixedString &arNameSuffix);
extern bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager_3(void *self, void *apTable, unsigned hash, const u64 &key,
                          const BSFixedString &value, void *prev);
extern void BSTScatterTableBase_Rehash_BGSSaveLoadManager_3(void *self);
extern const char *sDefaultPlayerName_uValue_str;
extern char string_780[];

struct SavefileMetadata {
  char fileID[0x120];
  u64 playerID;
};
struct Entry {
  u64 key;
  BSFixedString value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(u64 key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
};
// Q14: the length goes through this inline wrapper (it orders the two strlen counters as the game does).
static __forceinline unsigned __int64 Length(const char *s) { return strlen(s); }
static __forceinline u64 FileIDFromName(const char *name) {
  u64 id = 0;
  if (name[0]) {
    const char *p = strpbrk(name, string_780);
    if (p)
      id = TranslateFileIDToPlayerID_char(p + 1);
  }
  return id;
}
class BGSSaveLoadFileEntry {
public:
  const char *GetPlayerName();
};
struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
class BGSSaveLoadManager {
public:
  char pad[0x78];
  Kernel names;
protected:
  BGSSaveLoadFileEntry *AddSaveGame(const SavefileMetadata &, int);
  friend struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
};
struct NoOp {};

struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a {
  const u64 *target;
  BGSSaveLoadManager *mgr;
  const char *saveFileName;
  void operator()(const SavefileMetadata &meta) const;
};

// src: PC_PDB_2019 0x140cf4570
void lambda_5e6a89b4fd22cafb97abff21b4cdf78a::operator()(
    const SavefileMetadata &meta) const {
  u64 fileID = meta.playerID;
  if (!fileID)
    fileID = FileIDFromName(meta.fileID);
  const u64 key = fileID;
  if (*target && fileID != *target)
    return;
  BGSSaveLoadFileEntry *entry = mgr->AddSaveGame(meta, -1);
  if (*saveFileName && entry && fileID) {
    if (mgr->names.Find(fileID))
      return;
    BSFixedString playername(entry->GetPlayerName());
    bool differs = playername.QLength() && !(playername == BSFixedString(sDefaultPlayerName_uValue_str));
    if (differs) {
      BSFixedString suffix;
      TranslatePlayerIDToPlayerNameSuffix_u_int64_BSFixedString(fileID, suffix);
      if (suffix.QLength()) {
        char ptemp[260] = "\0";
        strcpy_s(ptemp, 260, playername.QString());
        // Q14: the terminator is written with a one-byte memset, which keeps its own zero register.
        if (Length(suffix.QString()) + playername.QLength() > 25)
          memset(&ptemp[25 - Length(suffix.QString())], 0, 1);
        strcat_s(ptemp, 260, suffix.QString());
        playername = ptemp;
      }
      Kernel &table = mgr->names;
      unsigned hash;
      BSCRC32::GenerateCRC(hash, fileID, 0);
      const unsigned hashValue = hash;
      NoOp noop;
      while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager_3(&table, table.entries, hashValue, key, playername, &noop))
        BSTScatterTableBase_Rehash_BGSSaveLoadManager_3(&table);
    }
  }
}
}   // namespace ns_lambda_5e6a89b4_operator_call

// @f4 0x140cf5880
namespace ns_TESObjectCELL_ForEachReference_lambda_50a8b7ee {
class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(data)[aIndex]; }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class BGSInventoryList;
class NiAVObject;
class ExtraDataList;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Slots 1 to 131 are not needed here; they only keep the vtable offsets right.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* apObject3D);  // +420
    virtual void InitHavok();                  // +428

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
};

class TESBoundObject : public TESForm
{
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint8_t cFlags;  // +20, guess name; only bit 0 is tested here
};

class BGSPrimitive;

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pFullName;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_50a8b7ee28d5089266454c6919cbed2f
{
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& aFunc);

    BSSpinLock GrassCreateLock;                 // +30
    BSSpinLock GrassTaskLock;                   // +38
    unsigned short sCellFlags;                  // +40
    unsigned short sCellGameFlags;              // +42
    unsigned char cCellState;                   // +44
    bool bAutoWaterLoaded;                      // +45
    bool bCellDetached;                         // +46
    void* spExtraList;                          // +48
    void* pCellData;                            // +50
    void* pCellLand;                            // +58
    float fWaterHeight;                         // +60
    void* pNavMeshes;                           // +68
    BSTArray<TESObjectREFR*> ReferencesA;       // +70
    void* spAutoWater;                          // +88
    uint64_t uiUnknown90;                         // +90, WaterSet (meaning unknown)
    uint64_t uiUnknown98;                         // +98, WaterSet (meaning unknown)
    uint64_t uiUnknownA0;                         // +A0, WaterSet (meaning unknown)
    uint64_t uiUnknownA8;                         // +A8, WaterSet (meaning unknown)
    uint64_t uiUnknownB0;                         // +B0, WaterSet (meaning unknown)
    uint64_t uiUnknownB8;                         // +B8, WaterSet (meaning unknown)
    BSSpinLock kSpinLock;                       // +C0
};

// src: PC_PDB_2019 0x140cf5880
template <>
BSContainer::ForEachResult TESObjectCELL::ForEachReference<lambda_50a8b7ee28d5089266454c6919cbed2f>(const lambda_50a8b7ee28d5089266454c6919cbed2f& aFunc)
{
    BSAutoLock<BSSpinLock> kLocker(kSpinLock);
    for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = ReferencesA[i];
        LOADED_REF_DATA* pLoadedData = pRef ? pRef->pLoadedData : nullptr;
        bool bLoaded = pLoadedData ? (pLoadedData->cFlags & 1) != 0 : false;
        if (bLoaded &&
            pRef->spExtraList.pPtr->GetPrimitive() &&
            pRef->data.pObjectReference && pRef->data.pObjectReference->cFormType == 0x1B)
        {
            pRef->DetachHavok(nullptr);
            pRef->InitHavok();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_50a8b7ee

// @f4 0x140cfa9c0
namespace ns_BSTArray_Insert_u_int_BSStringT_char_1_DynamicMemoryManagementPol {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct BSStringT
{
    char* pString;              // 0x00
    uint16_t sLen;              // 0x08
    uint16_t sMaxLen;           // 0x0a
    BSStringT(const BSStringT& src);
};

extern const char string_2[];
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* self, const char* str, uint64_t maxLen);

inline BSStringT::BSStringT(const BSStringT& src)
    : pString(0), sLen(0), sMaxLen(0)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, src.pString ? src.pString : string_2, 0);
}

bool BSTArray_Insert_u_int_BSStringT_char_1_DynamicMemoryManagementPol(ScrapArray* array, uint32_t index, const BSStringT* value)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, index, 0x10);
    if (ok) {
        BSStringT* slot = &((BSStringT*)array->data)[index];
        if (slot)
            new (slot) BSStringT(*value);
    }
    return ok;
}
}   // namespace ns_BSTArray_Insert_u_int_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x140cfc870
namespace ns_hknpWorld_getActiveBodies {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};

struct hknpBodyId
{
    unsigned int m_value;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Alloc>
class hkArray
{
public:
    unsigned char m_pad_0000[16];
};

class hknpBodyManager
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies();

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies() const;

    unsigned char m_pad_0000[0x010];                        // +0x000
    mutable hknpBodyManager m_bodyManager;                  // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x140cfc870
hkArray<hknpBodyId, hkContainerHeapAllocator> const& hknpWorld::getActiveBodies() const
{
    WriteAccess kAccess(m_threadSafetyCheck);

    return m_bodyManager.getActiveBodies();
}
}   // namespace ns_hknpWorld_getActiveBodies

// @f4 0x142a9d040
namespace ns_init_bAllowProfileTransfer {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace ns_init_bAllowProfileTransfer

// @f4 0x142a9d0a0
namespace ns_init_bAllowScriptedAutosave {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace ns_init_bAllowScriptedAutosave

// @f4 0x142a9d100
namespace ns_init_bAllowScriptedForceSave {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace ns_init_bAllowScriptedForceSave

// @f4 0x142a9d160
namespace ns_init_bAsyncDownload {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace ns_init_bAsyncDownload

// @f4 0x142a9d1c0
namespace ns_init_bConvertNonUtilitySaves {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace ns_init_bConvertNonUtilitySaves

// @f4 0x142a9d220
namespace ns_init_bCopyLoadGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_init_bCopyLoadGameToHostOrMemStick

// @f4 0x142a9d280
namespace ns_init_bCopySaveGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_init_bCopySaveGameToHostOrMemStick

// @f4 0x142a9d2e0
namespace ns_init_bDisableAutoSave {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace ns_init_bDisableAutoSave

// @f4 0x142a9d340
namespace ns_init_bDisplayMissingContentDialogue {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace ns_init_bDisplayMissingContentDialogue

// @f4 0x142a9d3a0
namespace ns_init_bDownloadOldSaves {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace ns_init_bDownloadOldSaves

// @f4 0x142a9d5c0
namespace ns_init_iAutoSaveCount {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace ns_init_iAutoSaveCount

// @f4 0x142a9d620
namespace ns_init_iSaveGameBackupCount {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace ns_init_iSaveGameBackupCount

// @f4 0x142a9d6e0
namespace ns_init_sSaveGameGameVersionOutdated {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace ns_init_sSaveGameGameVersionOutdated

// @f4 0x142a9d740
namespace ns_init_sSaveGameSafeMarkerID {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace ns_init_sSaveGameSafeMarkerID

// @f4 0x142bd84d0
namespace ns_atexit_bAllowProfileTransfer {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace ns_atexit_bAllowProfileTransfer

// @f4 0x142bd8510
namespace ns_atexit_bAllowScriptedAutosave {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace ns_atexit_bAllowScriptedAutosave

// @f4 0x142bd8550
namespace ns_atexit_bAllowScriptedForceSave {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace ns_atexit_bAllowScriptedForceSave

// @f4 0x142bd8590
namespace ns_atexit_bAsyncDownload {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace ns_atexit_bAsyncDownload

// @f4 0x142bd85d0
namespace ns_atexit_bConvertNonUtilitySaves {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace ns_atexit_bConvertNonUtilitySaves

// @f4 0x142bd8610
namespace ns_atexit_bCopyLoadGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_atexit_bCopyLoadGameToHostOrMemStick

// @f4 0x142bd8650
namespace ns_atexit_bCopySaveGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_atexit_bCopySaveGameToHostOrMemStick

// @f4 0x142bd8690
namespace ns_atexit_bDisableAutoSave {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace ns_atexit_bDisableAutoSave

// @f4 0x142bd86d0
namespace ns_atexit_bDisplayMissingContentDialogue {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace ns_atexit_bDisplayMissingContentDialogue

// @f4 0x142bd8710
namespace ns_atexit_bDownloadOldSaves {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace ns_atexit_bDownloadOldSaves

// @f4 0x142bd8790
namespace ns_atexit_fAutosaveEveryXMins {
// src: PC_PDB_2019 0x142a9d460: fAutosaveEveryXMins. One definition, two functions: its dynamic initializer 0x142a9d460 and its atexit
// destructor 0x142bd8790.
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);
}   // namespace ns_atexit_fAutosaveEveryXMins

// @f4 0x142bd87d0
namespace ns_atexit_fSaveGameFadeInDuration {
// src: PC_PDB_2019 0x142a9d510: fSaveGameFadeInDuration. One definition, two functions: its dynamic initializer 0x142a9d510 and its atexit
// destructor 0x142bd87d0.
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);
}   // namespace ns_atexit_fSaveGameFadeInDuration

// @f4 0x142bd8810
namespace ns_atexit_iAutoSaveCount {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace ns_atexit_iAutoSaveCount

// @f4 0x142bd8850
namespace ns_atexit_iSaveGameBackupCount {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace ns_atexit_iSaveGameBackupCount

// @f4 0x142bd88b0
namespace ns_atexit_sSaveGameGameVersionOutdated {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace ns_atexit_sSaveGameGameVersionOutdated

// @f4 0x142bd88f0
namespace ns_atexit_sSaveGameSafeMarkerID {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace ns_atexit_sSaveGameSafeMarkerID
