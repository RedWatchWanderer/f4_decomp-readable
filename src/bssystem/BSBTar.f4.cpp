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
extern int FormatFixedString260(FixedStringBuffer260 *, const char *, ...);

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
enum Result { kSuccess = 0, kBadFormat = 1, NO_FILES = 2, kReadError = 3 };
Result Extract(const BSStorage &aSource, const char *apDestinationFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest);
}
extern int ExtractFile(const BSStorage &aBTarFile, const BSFixedString &aFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest);

template <class T> static inline BTar::Result ReadValue(const BSStorage &aSource, T &aValue) {
  T value;
  BSStorageDefs::ErrorCode error = aSource.Read(sizeof(T), &value);
  if (error == BSStorageDefs::kNone)
    aValue = value;
  return error == BSStorageDefs::kNone ? BTar::kSuccess : BTar::kReadError;
}
template <class T> static inline BTar::Result ReadValue2(const BSStorage &aSource, T &aValue) {
  T value;
  if (aSource.Read(sizeof(T), &value) == BSStorageDefs::kNone) {
    aValue = value;
    return BTar::kSuccess;
  }
  return BTar::kReadError;

}

static inline BTar::Result ReadHeader(const BSStorage &aSource, unsigned short &arFileCount) {
  unsigned int magic = 0;
  BTar::Result result = ReadValue(aSource, magic);
  if (result == BTar::kSuccess) {
    if (magic != 0x52415442)
      result = BTar::kBadFormat;
    else {
      unsigned short version;
      if (ReadValue2(aSource, version) != BTar::kSuccess)
        result = BTar::kReadError;
      else if (version != 1)
        result = BTar::kBadFormat;
      else if (ReadValue2(aSource, arFileCount) != BTar::kSuccess)
        result = BTar::kReadError;
    }
  }
  return result;
}

// src: PC_PDB_2019 0x141b61c30
BTar::Result BTar::Extract(const BSStorage &aSource, const char *apDestinationFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest) {
  unsigned short fileCount;
  Result continueReading = ReadHeader(aSource, fileCount);
  if (continueReading == kSuccess) {
    if (fileCount == 0)
      return NO_FILES;
    BSFixedString folderWithSlash;
  if (apDestinationFolder && *apDestinationFolder) {
    char lastChar = apDestinationFolder[strlen(apDestinationFolder) - 1];
    if (lastChar == '\\' || lastChar == '/')
      folderWithSlash = apDestinationFolder;
    else {
      FixedStringBuffer260 folderBuffer;
      FormatFixedString260(&folderBuffer, "%s/", apDestinationFolder);
      folderWithSlash = folderBuffer.c_str();
    }
  }
  for (int curFileIndex = 0; curFileIndex < fileCount && continueReading == kSuccess; ++curFileIndex)
    continueReading = (Result)ExtractFile(aSource, folderWithSlash, apExtensionBlacklist, apFileManifest);
  }
  return continueReading;
}
