// Functions of shared/fileio/TESFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <errno.h>
#include <string.h>
#include "shared/BSStaticStringT.h"
#include "CHUNK_ID.h"
#include "enums/TES_RETURN_CODE.h"

// @f4 0x14012e4a0  shared/fileio/TESFile.cpp:556
extern __declspec(thread) unsigned etMemContextS;
extern bool bEnableFileStreamerForESM_uValue_str;
extern unsigned iESMFileStreamerPriority_uValue_str;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
class NiFile {
public:
  enum OpenMode { READ_ONLY, WRITE_ONLY, APPEND_ONLY, READ_WRITE };
};
class BSSystemFile {
public:
  enum AccessMode { Read };
  enum OpenMode { OpenExisting };
  struct Info {
    unsigned __int64 AccessTime, ModifyTime, CreateTime, uiFileSize;
  };
  unsigned uiFlags;
  void *hFile;
  BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64,
               bool);
  ~BSSystemFile();
  bool GetInfo(Info &);
};
namespace BSResource {
struct Info {
  unsigned __int64 ModifyTime, CreateTime, uiFileSize;
  Info() {
    uiFileSize = 0;
    ModifyTime = 0;
    CreateTime = 0;
  }
};
class Location {
public:
  virtual ~Location();
  virtual void DoMount();
  virtual void DoUnmount();
  virtual void DoCreateStream();
  virtual void DoCreateAsyncStream();
  virtual void DoTraversePrefix();
  virtual void DoGetInfo();
  virtual void DoGetInfoWithLocation();
  virtual void DoDelete();
  virtual const char *DoGetName() const;
};
} // namespace BSResource
extern void *operator_new(unsigned __int64 aSize);
class BSFile {
public:
  virtual ~BSFile();
  virtual operator bool() const;
  virtual void Seek(__int64);
  virtual size_t GetPosition() const;
  virtual void GetBufferInfo(void *);
  virtual size_t DoRead(void *, size_t);
  virtual size_t DoWrite(void const *, size_t);
  virtual void Seek(__int64, int);
  virtual size_t GetFileSize() const;
  virtual bool Open(bool, bool);
  virtual bool AttachFileStream(void *);
  virtual unsigned GetSize();
  char streamState[68];
  bool m_bGood;
  char rest[355];
  static void *operator new(size_t bytes) { return operator_new(bytes); }
  BSFile(char const *, NiFile::OpenMode, unsigned __int64, bool);
};
class TESFile;
extern bool FilePathUtilities_Join(char const *apDirPathStart, char const *apDirPathEnd,
                          void *arsReturnPath);
extern bool FilePathUtilities_NormPath(char const *apFilePath, void *arsNormPath,
                          bool abUseBackslashes);
extern char const *BSstristr_BGSModelMaterialSwap(char const *apString1, char const *apString2);
extern int BSResource_GetInfoAndLocation(char const *apNameText, void *arResult,
                         void *arpLocation, void *apOptionalStart);
extern int BSSystemFile_DoGetInfo(BSSystemFile const *self, void *arInfo);
inline bool BSSystemFile::GetInfo(Info &info) {
  unsigned error = BSSystemFile_DoGetInfo(this, &info);
  uiFlags = (uiFlags & 0x80000000) | error;
  return !error;
}
extern bool BSSystemFileStreamer_QEnabled();
extern void BSFile_EnableReadThroughStreamer(BSFile *self, bool abEnable,
                          unsigned int auiPriority);
extern void TESFile_TESRewind(TESFile *self, bool getform);
class TESFile {
  unsigned m_lastError;
  char parentAndCache[76];
  BSFile *m_pFile;
  void *pFormUserDataBitArray, *pFormVersionBitArray, *pFormIDBitArray;
  char m_Filename[260], m_Path[260], *m_pBuffer;
  unsigned m_uiBufferAllocSize;
  char cellAndForm[48];
  unsigned m_currentchunkID, m_actualChunkSize, m_filesize;
  char offsetsAndGroups[72];
  BSSystemFile::Info m_FileInfo;
  struct {
    float version;
    unsigned count, next;
  } fileHeaderInfo;

public:
  bool OpenTES(char const *, char const *, NiFile::OpenMode, bool);
};
// src: PC_PDB_2019 0x14012e4a0
bool TESFile::OpenTES(char const *apPath, char const *apFilename,
                      NiFile::OpenMode aeAccessmode, bool abLock) {
  if (!apPath || !apFilename)
    return false;
  MemoryContext context(9);
  if (abLock)
    aeAccessmode = NiFile::WRITE_ONLY;
  if (apPath != m_Path)
    strcpy_s(m_Path, sizeof(m_Path), apPath);
  if (m_Filename != apFilename)
    strcpy_s(m_Filename, sizeof(m_Filename), apFilename);
  if (!m_pFile) {
    BSStaticStringT<260> szFilename;
    FilePathUtilities_Join(apPath, apFilename, &szFilename);
    FilePathUtilities_NormPath(szFilename.c_str(), &szFilename, false);
    char const *path = szFilename.c_str();
    if (*path != '/' && !BSstristr_BGSModelMaterialSwap(path, ":")) {
      BSResource::Location *ploc = 0;
      BSResource::Info info;
      int error = BSResource_GetInfoAndLocation(szFilename.c_str(), &info, &ploc, 0);
      if (!error) {
        m_FileInfo.uiFileSize = info.uiFileSize;
        m_FileInfo.ModifyTime = info.ModifyTime;
        m_FileInfo.CreateTime = info.CreateTime;
        if (ploc) {
          FilePathUtilities_Join(ploc->DoGetName(), szFilename.c_str(), &szFilename);
          FilePathUtilities_NormPath(szFilename.c_str(), &szFilename, false);
        }
      } else {
        m_lastError = error == 1 ? TES_ERROR_NO_FILE : TES_ERROR_INVALID_FILE;
        return false;
      }
    } else {
      BSSystemFile infofile(szFilename.c_str(), BSSystemFile::Read,
                            BSSystemFile::OpenExisting, false, 0, false);
      if ((infofile.uiFlags & 0x3fffffff) || !infofile.GetInfo(m_FileInfo)) {
        m_lastError = (infofile.uiFlags & 0x3fffffff) == 2 ? TES_ERROR_NO_FILE : TES_ERROR_INVALID_FILE;
        return false;
      }
    }
    m_pFile = new BSFile(szFilename.c_str(), aeAccessmode, m_uiBufferAllocSize,
                         false);
    if (!m_pFile)
      return false;
    BSFile_EnableReadThroughStreamer(m_pFile, BSSystemFileStreamer_QEnabled() && bEnableFileStreamerForESM_uValue_str, iESMFileStreamerPriority_uValue_str);
    m_pFile->Open(true, false);
    if (!m_pFile->m_bGood) {
      switch (errno) {
      case 2:
        m_lastError = TES_ERROR_NO_FILE;
        break;
      case 13:
        m_lastError = TES_ERROR_FILE_OPEN;
        break;
      }
      return false;
    }
  }
  if (m_pFile->m_bGood)
    m_filesize = (unsigned)m_pFile->GetSize();
  else
    m_filesize = 0;
  bool getform = (aeAccessmode == NiFile::READ_WRITE) |
                 (aeAccessmode == NiFile::READ_ONLY);
  TESFile_TESRewind(this, getform);
  bool result = true;
  if (getform && m_currentchunkID != HEDR_ID &&
      0.85f != fileHeaderInfo.version) {
    fileHeaderInfo.version = 0.85f;
    result = OpenTES(apPath, apFilename, aeAccessmode, false);
  }
  return result;
}
