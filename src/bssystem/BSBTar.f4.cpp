// Functions of bssystem/BSBTar in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b61c30  bssystem/BSBTar.cpp:331
class FixedStringBuffer260 {
public:
  char pMemberString[260];
  char *pString;
  unsigned length;
  FixedStringBuffer260() : pString(0), length(0) {}
  const char *c_str() const { return pString ? pString : ""; }
};
extern int BSStringT_char_FixedLengthMemoryManagementPol_SPrintF(FixedStringBuffer260 *, const char *, ...);

class BSFixedString {
public:
  void *pData;
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const char *apString);
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const;
  virtual size_t GetPosition() const;
  virtual BSStorageDefs::ErrorCode Seek(size_t aOffset, int aSeekMode) const;
  virtual BSStorageDefs::ErrorCode Read(size_t aNumBytes, void *apBytes) const;
};
template <class T> class BSScrapArray;

namespace BTar {
enum Result { SUCCESS = 0, BAD_HEADER = 1, NO_FILES = 2, CANT_READ = 3 };
Result Extract(const BSStorage &aSource, const char *apDestinationFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest);
}
extern int ExtractFile(const BSStorage &aBTarFile, const BSFixedString &aFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest);

template <class T> static inline BTar::Result ReadValue(const BSStorage &aSource, T &aValue) {
  T value;
  BSStorageDefs::ErrorCode error = aSource.Read(sizeof(T), &value);
  if (error == BSStorageDefs::kNone)
    aValue = value;
  return error == BSStorageDefs::kNone ? BTar::SUCCESS : BTar::CANT_READ;
}
template <class T> static inline BTar::Result ReadValue2(const BSStorage &aSource, T &aValue) {
  T value;
  if (aSource.Read(sizeof(T), &value) == BSStorageDefs::kNone) {
    aValue = value;
    return BTar::SUCCESS;
  }
  return BTar::CANT_READ;

}

static inline BTar::Result ReadHeader(const BSStorage &aSource, unsigned short &arFileCount) {
  unsigned int magic = 0;
  BTar::Result result = ReadValue(aSource, magic);
  if (result == BTar::SUCCESS) {
    if (magic != 0x52415442)
      result = BTar::BAD_HEADER;
    else {
      unsigned short version;
      if (ReadValue2(aSource, version) != BTar::SUCCESS)
        result = BTar::CANT_READ;
      else if (version != 1)
        result = BTar::BAD_HEADER;
      else if (ReadValue2(aSource, arFileCount) != BTar::SUCCESS)
        result = BTar::CANT_READ;
    }
  }
  return result;
}

// src: PC_PDB_2019 0x141b61c30
BTar::Result BTar::Extract(const BSStorage &aSource, const char *apDestinationFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest) {
  unsigned short fileCount;
  Result continueReading = ReadHeader(aSource, fileCount);
  if (continueReading == SUCCESS) {
    if (fileCount == 0)
      return NO_FILES;
    BSFixedString folderWithSlash;
  if (apDestinationFolder && *apDestinationFolder) {
    char lastChar = apDestinationFolder[strlen(apDestinationFolder) - 1];
    if (lastChar == '\\' || lastChar == '/')
      folderWithSlash = apDestinationFolder;
    else {
      FixedStringBuffer260 folderBuffer;
      BSStringT_char_FixedLengthMemoryManagementPol_SPrintF(&folderBuffer, "%s/", apDestinationFolder);
      folderWithSlash = folderBuffer.c_str();
    }
  }
  for (int curFileIndex = 0; curFileIndex < fileCount && continueReading == SUCCESS; ++curFileIndex)
    continueReading = (Result)ExtractFile(aSource, folderWithSlash, apExtensionBlacklist, apFileManifest);
  }
  return continueReading;
}
