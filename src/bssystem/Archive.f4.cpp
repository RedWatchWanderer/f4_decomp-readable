// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <stdlib.h>

// @f4 0x141b5a370
namespace ns_ArchiveManager_OpenMasterArchives {
// src: PC_PDB_2019 0x141b5a370

// src: strings in the executable ("%sPlugins.txt", ".bsa", "Data\").
// Sorts the archive extension list, then opens the archive that goes with
// every plugin named in Plugins.txt and hands it to the archive slots its
// flags ask for.

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

class ArchiveRefCount
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;               // +0x08
};

struct ArchiveName
{
    char text[8];
};

class Archive
{
public:
    uint64_t unk000[2];
    uint64_t dataSize;           // +0x10
    uint64_t unk018[51];
    ArchiveRefCount refs;        // +0x1b0

    void IncRefCount() { _InterlockedIncrement(&refs.refCount); }
    uint32_t DecRefCount()
    {
        ArchiveRefCount* prefs = &refs;
        uint32_t count = _InterlockedDecrement(&prefs->refCount);
        if (count == 0)
            prefs->DeleteThis();
        return count;
    }
    uint64_t unk1c0[4];
    uint16_t slotFlags;          // +0x1e0
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator!() const { return m_pObject == 0; }

    T* m_pObject;
};

bool     BSFile_ChangeBufferSize(Archive* archive, uint64_t size);

static inline void ReserveArchive(Archive* archive, uint32_t size)
{
    if (size > archive->dataSize)
        BSFile_ChangeBufferSize(archive, size);
}

extern bool ArchiveManager_bUseArchives;
extern ArchiveName ArchiveManager_ArchiveTypeExtensionsMap[29];
extern uint32_t MasterArchiveBufferSize[9];
extern NiPointer<Archive> ArchiveManager_spMasterArchives[9];
extern const char* ArchiveManager_sArchiveInvalidationFile;
extern const char* ArchiveManager_sMasterArchiveList;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern "C" const char string_2[];
extern "C" const char string_8[];
extern "C" const char string_361[];
extern "C" const char string_60[];

void     MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
int      FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class ArchiveManager
{
public:
    static bool OpenMasterArchives();
    static Archive* OpenArchive(const char* apName, uint16_t auiFlags, bool abLoadNow);
    static void LoadInvalidationFile(const char* apFileName);
};

bool ArchiveManager::OpenMasterArchives()
{
    bool bResult = true;
    if (ArchiveManager_bUseArchives) {
        LoadInvalidationFile(ArchiveManager_sArchiveInvalidationFile);
        for (uint32_t i = 0; i < 28; ++i) {
            uint32_t best = i;
            for (uint32_t j = i + 1; j < 29; ++j) {
                if (_stricmp(ArchiveManager_ArchiveTypeExtensionsMap[j].text, ArchiveManager_ArchiveTypeExtensionsMap[best].text) < 0)
                    best = j;
            }
            if (i != best) {
                ArchiveName name = ArchiveManager_ArchiveTypeExtensionsMap[i];
                ArchiveManager_ArchiveTypeExtensionsMap[i] = ArchiveManager_ArchiveTypeExtensionsMap[best];
                ArchiveManager_ArchiveTypeExtensionsMap[best] = name;
            }
        }
        GetTickCount64();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        char* list = (char*)MemoryManager_Instance_cbuffer.Allocate(0x8000, 0, false);
        strcpy_s(list, 0x8000, ArchiveManager_sMasterArchiveList);
        char pPluginsTxtPath[0x104];
        FormatTextBuffer(pPluginsTxtPath, 0x104, "%sPlugins.txt", string_2);
        FILE* pPlugins = 0;
        fopen_s(&pPlugins, pPluginsTxtPath, string_8);
        if (pPlugins && !feof(pPlugins)) {
            do {
                char pPlugName[0x104];
                fgets(pPlugName, 0x104, pPlugins);
                char first = pPlugName[0];
                if (first != 0 && first != '\n' && first != '#') {
                    char* ext = strstr(pPlugName, ".esp");
                    if (!ext)
                        ext = strstr(pPlugName, ".esl");
                    if (!ext)
                        ext = strstr(pPlugName, ".esm");
                    if (ext) {
                        strcpy_s(ext, pPlugName + sizeof(pPlugName) - ext, ".bsa");
                        char pPlugArchivePath[0x104];
                        strcpy_s(pPlugArchivePath, 0x104, "Data\\");
                        strcat_s(pPlugArchivePath, 0x104, pPlugName);
                        if (_access(pPlugArchivePath, 0) != -1) {
                            if (list[strlen(list) - 2] == '\n')
                                list[strlen(list) - 2] = 0;
                            strcat_s(list, 0x104, string_361);
                            strcat_s(list, 0x104, pPlugName);
                        }
                    }
                }
            } while (!feof(pPlugins));
        }
        char* start = list;
        char* pstring = list;
        strtok_s(list, string_60, &list);
        while (*pstring) {
            while (*pstring == ' ' || (uint8_t)(*pstring - 9) <= 1)
                ++pstring;
            NiPointer<Archive> sparchive = OpenArchive(pstring, 0, false);
            if (sparchive) {
                for (uint32_t i = 0; i < 9; ++i) {
                    if (sparchive->slotFlags & (uint16_t)(1 << i)) {
                        if (!ArchiveManager_spMasterArchives[i]) {
                            ArchiveManager_spMasterArchives[i] = sparchive;
                            ReserveArchive(sparchive, MasterArchiveBufferSize[i]);
                        }
                    }
                }
            } else {
                bResult = false;
            }
            pstring = list;
            strtok_s(list, string_60, &list);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(start, false);
        GetTickCount64();
    }
    return bResult;
}
}   // namespace ns_ArchiveManager_OpenMasterArchives

// @f4 0x141b5a970
namespace ns_ArchiveManager_GetArchive {
// src: PC_PDB_2019 (sizes); only the file name is read here
struct BSCriticalSection
{
    uint8_t data[40];
};

class BSFile {
public:
    virtual ~BSFile();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t unk68;
    char cFileName[260];
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class Archive : public BSFile, public NiRefObject {
public:
    uint64_t ArchiveFileTime;
    uint64_t uiFileNameArrayOffset;
    uint64_t uiLastDirectoryIndex;
    uint64_t uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    uint64_t* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    uint64_t** pFileNameStringOffsets;
};
// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

extern BSTArray<NiPointer<Archive> >* ArchiveManager_pArchiveList;   // the loaded archives

class ArchiveManager {
public:
    static Archive* GetArchive(const char* apArchiveName);
};

// src: PC_PDB_2019 0x141b5a970
Archive* ArchiveManager::GetArchive(const char* apArchiveName)
{
    Archive* pResult = 0;
    if (ArchiveManager_pArchiveList)
    {
        for (BSTArray<NiPointer<Archive> >::iterator it = ArchiveManager_pArchiveList->begin(), itEnd = ArchiveManager_pArchiveList->end(); it != itEnd; ++it)
        {
            NiPointer<Archive> spArchive = *it;
            if (spArchive && !_stricmp(spArchive->cFileName, apArchiveName))
            {
                pResult = spArchive;
                break;
            }
        }
    }
    return pResult;
}
}   // namespace ns_ArchiveManager_GetArchive

// @f4 0x141b5aea0
namespace ns_ArchiveManager_GetFile {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
class ArchiveFile;
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
  char archiveHeader[0x20];
  unsigned short types;
};
extern char const *ArchiveManager_TrimFileName(char const *apFileName);
extern ARCHIVE_TYPE ArchiveManager_GetArchiveTypeFromFileExtension(char const *apExtension);
extern void BSHash_MakeDirAndFile(char const *apString, BSHash &arDirHash,
                          BSHash &arFileHash);
extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash,
                          unsigned __int64 &aruiDirectoryIndex,
                          char const *apFileName);
extern bool Archive_FindFileInDirectory(Archive *self, unsigned __int64 auiDirectoryIndex,
                          BSHash &arFileNameHash,
                          unsigned __int64 &aruiFileIndex,
                          char const *apFileName,
                          bool abSkipSecondaryArchiveCheck);
extern ArchiveFile *Archive_GetFile(Archive *self,
                                  unsigned __int64 auiDirectoryIndex,
                                  unsigned __int64 auiFileIndex,
                                  unsigned __int64 auiBufferSize,
                                  char const *apFileName);

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  ArchivePtr &operator=(Archive *p) {
    if (ptr != p) {
      Archive *old = ptr;
      if (p)
        _InterlockedIncrement(&p->ref.references);
      ptr = p;
      if (old)
        old->ref.DecRefCount();
    }
    return *this;
  }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    if (!size)
      return ArchiveIterator(0);
    return ArchiveIterator(static_cast<Archive **>(data));
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static ArchiveFile *GetFile(const char *apFileName, unsigned aiBufferSize,
                              ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5aea0
ArchiveFile *ArchiveManager::GetFile(const char *apFileName,
                                     unsigned aiBufferSize,
                                     ARCHIVE_TYPE aeArchiveType) {
  ArchiveFile *file = 0;
  unsigned __int64 uidirectoryIndex = 0;
  unsigned __int64 uifileIndex = 0;
  apFileName = ArchiveManager_TrimFileName(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    aeArchiveType = ArchiveManager_GetArchiveTypeFromFileExtension(apFileName + strlen(apFileName) - 3);
  BSHash directoryHash, filenameHash;
  BSHash_MakeDirAndFile(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = ArchiveManager_spLastArchive.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.references);
  unsigned __int64 dirIndex;
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      Archive_FindDirectory(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      (dirIndex = uidirectoryIndex,
       Archive_FindFileInDirectory(cachedArchive, dirIndex, filenameHash, uifileIndex,
                     apFileName, false))) {
    file = Archive_GetFile(cachedArchive, dirIndex, uifileIndex, aiBufferSize,
                         apFileName);
  } else if (ArchiveManager_pArchiveList) {
    ArchiveArray *list = ArchiveManager_pArchiveList;
    ArchiveIterator it = list->begin();
    Archive **end = list->end();
    for (; it != end; ++it) {
      ArchivePtr archive(*it);
      if (archive.ptr && archive.ptr != cachedArchive &&
          (archive.ptr->types & static_cast<unsigned short>(aeArchiveType)) &&
          Archive_FindDirectory(archive.ptr, directoryHash, uidirectoryIndex,
                        apFileName) &&
          Archive_FindFileInDirectory(archive.ptr, uidirectoryIndex, filenameHash,
                        uifileIndex, apFileName, false)) {
        ArchiveManager_spLastArchive = archive.ptr;
        file = Archive_GetFile(archive.ptr, uidirectoryIndex, uifileIndex,
                             aiBufferSize, apFileName);
        if (file)
          break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  return file;
}
}   // namespace ns_ArchiveManager_GetFile

// @f4 0x141b5c310
namespace ns_ArchiveManager_InvalidateFileInArchives {
typedef unsigned __int64 ArchiveIndex;

class BSHash {
public:
  unsigned __int64 value;
  int compare(const BSHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
};

struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};

struct FileRecord {
  BSHash name;
  unsigned int size;
  unsigned int uiSizeAndFlags;               // +0x0c
  bool alternate() const { return (uiSizeAndFlags >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (uiSizeAndFlags & 0x7fffffff) != 0;
  }
};

struct DirectoryRecord {
  BSHash name;
  unsigned int count;
  FileRecord *pFiles;                        // +0x10
};

extern bool ArchiveManager_bCheckRuntimeCollisions;

class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;                            // +0x1b0
  char archiveHead[0xc];                     // +0x1c0..+0x1cc
  unsigned int archiveFlags;                 // +0x1cc
  char folderIndex[0x10];                    // +0x1d0..+0x1e0
  unsigned short usArchiveTypes;             // +0x1e0
  DirectoryRecord *pDirectories;             // +0x1e8
  char lookupState[0x18];                    // +0x1f0..+0x208
  ArchiveIndex lastFile;                     // +0x208
  char directoryState[0x28];                 // +0x210..+0x238
  unsigned char flags;                       // +0x238

  bool hasNames() const { return ((archiveFlags >> 1) & 1) != 0; }
  bool Archive_CheckInvalidateFile(const FileRecord *, const char *) const;
  const char *Archive_GetFileString(ArchiveIndex, ArchiveIndex) const;
};

extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash, unsigned __int64 &aruiDirectoryIndex, char const *apFileName);

// Same-TU Archive::FindFileInDirectory body (free-function C signature for @f4-second-body) provides
// non-escaping points-at summary for uiFileIndex so Schedule issues pDirectories load before [rsp+0x40].
// @f4-second-body 0x141b5d8a0
bool Archive_FindFileInDirectory(Archive *archive, ArchiveIndex folderIndex,
                   BSHash &name, ArchiveIndex &result,
                   const char *path, bool includeBoth) {
  if (archive->flags & 1)
    return false;
  bool found = false;
  DirectoryRecord &folder = archive->pDirectories[folderIndex];
  ArchiveIndex index = archive->lastFile;
  if (index < folder.count) {
    const FileRecord &file = folder.pFiles[index];
    if (file.available(archive->flags, includeBoth) &&
        name.compare(file.name) == 0) {
      if (!archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        // Cache-hit path at 0x141b5d8a0+0x00c3 jumps directly to the shared return block at +0x0200.
        goto done;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.count;
    if (folder.count) {
      const FileRecord *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.pFiles[index];
        order = name.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const FileRecord &file = *entry;
      if (!order && file.available(archive->flags, includeBoth) &&
          !archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        archive->lastFile = index;
        if (path && ArchiveManager_bCheckRuntimeCollisions && archive->hasNames()) {
          char baseName[_MAX_PATH];
          _splitpath_s(path, 0, 0, 0, 0, baseName, sizeof(baseName), 0, 0);
          if (_stricmp(archive->Archive_GetFileString(folderIndex, index), baseName))
            found = false;
        }
      }
    }
  }
done:
  return found;
}

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
};

class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};

struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};

struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    Archive **p = 0;
    if (size)
      p = static_cast<Archive **>(data);
    return ArchiveIterator(p);
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};

extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static void InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes);
};

// src: PC_PDB_2019 0x141b5c310
void ArchiveManager::InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes) {
  ArchiveArray *list = ArchiveManager_pArchiveList;
  ArchiveIterator it = list->begin();
  Archive **end = list->end();
  for (; it != end; ++it) {
    ArchivePtr archive(*it);
    if (archive.ptr->usArchiveTypes & static_cast<unsigned short>(aiArchiveTypes)) {
      unsigned __int64 uiDirectoryIndex;
      unsigned __int64 uiFileIndex;
      if (Archive_FindDirectory(archive.ptr, arDirectoryHash, uiDirectoryIndex, 0)) {
        unsigned __int64 uiDirectory = uiDirectoryIndex;
        if (Archive_FindFileInDirectory(archive.ptr, uiDirectory, arFileHash, uiFileIndex, 0, false)) {
          FileRecord *pFile = archive.ptr->pDirectories[uiDirectory].pFiles + uiFileIndex;
          pFile->uiSizeAndFlags &= 0x80000000;
        }
      }
    }
  }
}
}   // namespace ns_ArchiveManager_InvalidateFileInArchives

// @f4 0x141b5c780
namespace ns_ArchiveManager_InvalidateFile {
class Archive;

// src: PDB 1.10.155 (BSHash, 8 bytes)
class BSHash
{
public:
    const unsigned __int64& Hash() const { return *reinterpret_cast<const unsigned __int64*>(this); }

    int Compare(BSHash& arHash)
    {
        if (Hash() < arHash.Hash())
            return -1;
        if (Hash() > arHash.Hash())
            return 1;
        return 0;
    }

    static void MakeDirAndFile(const char* apFileName, BSHash& arDirectoryHash, BSHash& arFileNameHash);

    unsigned char cLast;   // 0x00
    unsigned char cLast2;  // 0x01
    unsigned char cLength; // 0x02
    unsigned char cFirst;  // 0x03
    unsigned int iCRC;     // 0x04
};

// src: PDB 1.10.155 (BSFileEntry, 0x10 bytes)
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;   // 0x08
    unsigned int iOffset; // 0x0c
};

// src: PDB 1.10.155 (BSDirectoryEntry, 0x18 bytes)
class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles; // 0x08
    unsigned int unk00c;  // 0x0c
    BSFileEntry* pFiles;  // 0x10
};

// src: PDB 1.10.155 (BSArchiveHeader, 0x24 bytes)
class BSArchiveHeader
{
public:
    class ArchiveFlag
    {
    public:
        unsigned int uiFlag; // 0x00
    };

    unsigned int uiTag;                  // 0x00
    unsigned int uiVersion;              // 0x04
    unsigned int uiHeaderSize;           // 0x08
    ArchiveFlag oFlags;                  // 0x0c
    unsigned int uiDirectories;          // 0x10
    unsigned int uiFiles;                // 0x14
    unsigned int uiDirectoryNamesLength; // 0x18
    unsigned int uiFileNamesLength;      // 0x1c
    unsigned short usArchiveType;        // 0x20
    unsigned short unk022;               // 0x22
};

// src: PDB 1.10.155 (BSArchive, 0x30 bytes)
class BSArchive : public BSArchiveHeader
{
public:
    unsigned int unk024;            // 0x24
    BSDirectoryEntry* pDirectories; // 0x28
};

// src: PDB 1.10.155 (BSFile, 0x1b0 bytes)
class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unk008[0x1a8]; // 0x008
};

// src: PDB 1.10.155 (BSCriticalSection, 0x28 bytes)
class BSCriticalSection
{
public:
    unsigned char unk000[0x28]; // 0x00
};

// src: PDB 1.10.155 (Archive, 0x260 bytes)
class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    inline bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName);
    // Q14: noalias models same-unit /GL+/LTCG knowledge that FindFileInDirectory does not modify pDirectories
    __declspec(noalias) bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash,
                                                 unsigned __int64& aruiFileIndex, const char* apFileName,
                                                 bool abSkipSecondaryArchiveCheck);
    inline bool InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
    inline bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char* apFileName);
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);

    __int64 ArchiveFileTime;                   // 0x1f0
    unsigned __int64 uiFileNameArrayOffset;    // 0x1f8
    unsigned __int64 uiLastDirectoryIndex;     // 0x200
    unsigned __int64 uiLastFileIndex;          // 0x208
    BSCriticalSection ArchiveCriticalSection;  // 0x210
    unsigned char cArchiveFlags;               // 0x238
    char* pDirectoryStringArray;               // 0x240
    unsigned __int64* pDirectoryStringOffsets; // 0x248
    char* pFileNameStringArray;                // 0x250
    unsigned __int64** pFileNameStringOffsets; // 0x258
};

// src: PDB 1.10.155 (NiPointer, 8 bytes)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject; // 0x00
};

// src: PDB 1.10.155 (BSTArrayConstIterator, 8 bytes)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent; // 0x00
};

// src: PDB 1.10.155 (BSTArrayIterator, 8 bytes)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (BSTArray, 0x18 bytes)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (ArchiveManager)
class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static bool InvalidateFile(const char* apFileName);
};

extern bool ArchiveManager_bCheckRuntimeCollisions;                                                   // ArchiveManager::bCheckRuntimeCollisions
extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList

// src: PC_PDB_2019 0x141b5d700
inline bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName)
{
    if (cArchiveFlags & 1)
        return false;

    bool bfound = false;
    unsigned __int64 itempLastDirectoryIndex = uiLastDirectoryIndex;
    if (itempLastDirectoryIndex < uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex]) == 0)
    {
        aruiDirectoryIndex = itempLastDirectoryIndex;
        bfound = true;
    }
    else
    {
        uiLastFileIndex = (unsigned __int64)-1;
        if (uiDirectories)
        {
            unsigned __int64 ilowerBound = 0;
            unsigned __int64 iupperBound = uiDirectories;
            unsigned __int64 icurrent = 0;
            unsigned __int64 ioffset = 1;
            int icompare = 0;
            while (ioffset)
            {
                ioffset = (iupperBound - ilowerBound) >> 1;
                icurrent = ilowerBound + ioffset;
                icompare = arDirectoryHash.Compare(pDirectories[icurrent]);
                if (icompare < 0)
                    iupperBound = icurrent;
                else if (icompare > 0)
                    ilowerBound = icurrent;
                else
                    break;
            }
            if (icompare == 0)
            {
                aruiDirectoryIndex = icurrent;
                bfound = true;
                uiLastDirectoryIndex = icurrent;
                if (apFileName && ArchiveManager_bCheckRuntimeCollisions && (oFlags.uiFlag & 1))
                {
                    char pdirectoryName[260];
                    _splitpath_s(apFileName, 0, 0, pdirectoryName, 260, 0, 0, 0, 0);
                    if (_stricmp(GetDirectoryString(icurrent), pdirectoryName))
                        bfound = false;
                }
            }
        }
    }
    return bfound;
}

// src: PC_PDB_2019 0x141b5de40
inline bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false))
    {
        BSFileEntry* pFileEntry = &pDirectories[auiDirectoryIndex].pFiles[uifileIndex];
        pFileEntry->iOffset &= 0x80000000;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141b5deb0
inline bool Archive::InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uidirectoryIndex;
    if (FindDirectory(arDirectoryHash, uidirectoryIndex, 0))
        return InvalidateFile(uidirectoryIndex, arFileNameHash, 0);
    return false;
}

// src: PC_PDB_2019 0x141b5c780
bool ArchiveManager::InvalidateFile(const char* apFileName)
{
    bool bRet = false;
    if (ArchiveManager_pArchiveList)
    {
        BSHash directoryHash;
        BSHash filenameHash;
        BSHash::MakeDirAndFile(TrimFileName(apFileName), directoryHash, filenameHash);
        for (auto& rspArchive : *ArchiveManager_pArchiveList)
        {
            // Q14: explicit pointer + refcount keeps archive in rdi, directory index in rbx, and releases before bRet
            Archive* pArchive = rspArchive;
            if (pArchive)
                pArchive->IncRefCount();
            if (pArchive->InvalidateFile(directoryHash, filenameHash, 0))
            {
                pArchive->DecRefCount();
                bRet = true;
                break;
            }
            pArchive->DecRefCount();
        }
    }
    return bRet;
}
}   // namespace ns_ArchiveManager_InvalidateFile

// @f4 0x141b5f200
namespace ns_CompressedArchiveFile_ctor {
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
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// zlib's stream, as its public header declares it (zlib 1.2.7).  src: zlib.h
struct internal_state;
struct z_stream_s {
    const unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    const char* msg;
    internal_state* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};
// zlib's inflateInit_ and inflateEnd, called by placeholder (the shared symbol map does not bind them).
// src: modding community (Buffout 4 PDB names)
int inflateInit_2(z_stream_s* strm, const char* version, int stream_size);
int inflateEnd_2(z_stream_s* strm);

// A stream of bytes.  src: PC_PDB_2019 (class name); virtual order src: reasoned
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    // src: PC_PDB_2019 (bound name of the override)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
    // Reads bytes and moves the position on.  src: reasoned
    unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }
    unsigned __int64 uiAbsoluteCurrentPos;   // +08
};
class Archive;
// A file inside an archive.  src: PC_PDB_2019 (class name); layout src: reasoned
class ArchiveFile : public NiBinaryStream {
protected:
    // src: PC_PDB_2019 (bound name)
    ArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
    uint8_t pad10[0x1b0];
};
// The largest read buffer.  src: reasoned
extern unsigned __int64 ArchiveManager_uiArchiveFileBufferSizeS;
// A block from the game's heap.  src: reasoned
inline void* HeapAllocate(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
// A zlib stream with its inflate state in the same block.  src: reasoned
struct ArchiveInflateStream {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    z_stream_s kStream;
    uint8_t kState[0x1be8];
};

// A compressed file inside an archive.  src: PC_PDB_2019 (class name, field names and types)
class CompressedArchiveFile : public ArchiveFile {
protected:
    // src: PC_PDB_2019 (bound name)
    CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
private:
    // src: PC_PDB_2019 (bound name)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    void* pZStream;                              // +1C0
    char* pUncompressedBuffer;                   // +1C8
    unsigned __int64 uiUncompressedFileSize;     // +1D0
    unsigned __int64 uiUncompressedBufferSize;   // +1D8
    unsigned __int64 uiUncompressedBufferPos;    // +1E0
    unsigned __int64 uiUncompressedBufferReadSize;   // +1E8
};

// Reads the uncompressed size, starts an inflate stream and makes the read buffer; frees the stream when zlib
// refuses it.  src: PC_PDB_2019 0x141b5f200
CompressedArchiveFile::CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset,
    unsigned __int64 auiSize, unsigned __int64 auiFlags) : ArchiveFile(apName, apArchive, aiOffset, auiSize, auiFlags),
    pZStream(0), pUncompressedBuffer(0), uiUncompressedFileSize(0), uiUncompressedBufferSize(0),
    uiUncompressedBufferPos(0), uiUncompressedBufferReadSize(0)
{
    Read(&uiUncompressedFileSize, 8);
    ArchiveInflateStream* pBlock = new ArchiveInflateStream;
    pZStream = &pBlock->kStream;
    static_cast<z_stream_s*>(pZStream)->zalloc = 0;
    static_cast<z_stream_s*>(pZStream)->zfree = 0;
    static_cast<z_stream_s*>(pZStream)->opaque = 0;
    static_cast<z_stream_s*>(pZStream)->avail_in = 0;
    static_cast<z_stream_s*>(pZStream)->next_in = 0;
    static_cast<z_stream_s*>(pZStream)->state = reinterpret_cast<internal_state*>(pBlock->kState);
    if (inflateInit_2(static_cast<z_stream_s*>(pZStream), "1.2.7", sizeof(z_stream_s)) != 0) {
        inflateEnd_2(static_cast<z_stream_s*>(pZStream));
        delete static_cast<ArchiveInflateStream*>(pZStream);
        pZStream = 0;
    } else {
        unsigned __int64 uiSize = uiUncompressedFileSize;
        uiUncompressedBufferSize = uiSize < ArchiveManager_uiArchiveFileBufferSizeS ? uiSize : ArchiveManager_uiArchiveFileBufferSizeS;
        pUncompressedBuffer = static_cast<char*>(HeapAllocate(uiUncompressedBufferSize));
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
    }
}
}   // namespace ns_CompressedArchiveFile_ctor
