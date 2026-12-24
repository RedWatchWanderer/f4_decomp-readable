// Functions of bsresource/BSResourceLooseFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141b84010
namespace ns_BSResource_LooseFileLocation_BuildCannonicalNames {
namespace BSResource {

// The real type lives in an anonymous namespace of BSResourceLooseFiles.cpp: the translated path text, plus two
// pointers that TranslatePath sets (both start at the untranslated path).
struct TranslatedPath {
    // TranslatedPath::TranslatePath (anonymous namespace)
    static void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char*& arpFirst, const char*& arpSecond);

    TranslatedPath(const char* apPath) : pFirst(apPath), pSecond(apPath)
    {
        BSResource_TranslatedPath_TranslatePath(apPath, Buffer, pFirst, pSecond);
    }

    char Buffer[260];
    const char* pFirst;
    const char* pSecond;
};

class Location {
public:
    virtual ~Location();

    void* pUnknown08;
};

class LooseFileLocation : public Location {
public:
    static void BuildCannonicalNames(const char* apPath, char* apDirName, char* apFileName);
};

// src: PC_PDB_2019 0x141b84010
void LooseFileLocation::BuildCannonicalNames(const char* apPath, char* apDirName, char* apFileName)
{
    TranslatedPath path(apPath);

    const unsigned int uiDirLength = static_cast<unsigned int>(path.pFirst - apPath);
    if (uiDirLength) {
        path.Buffer[uiDirLength] = '\0';
        strcpy_s(apDirName, 260, path.Buffer);
    } else {
        *apDirName = '\0';
    }

    if (path.pSecond != path.pFirst) {
        strcpy_s(apFileName, 260, path.pFirst);
    } else {
        *apFileName = '\0';
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_LooseFileLocation_BuildCannonicalNames

// @f4 0x141b840c0
namespace ns_BSResource_LooseFileLocation_RenameFile {
class BSFixedString {
public:
    const char* QString() const;
};

class BSSystemFile {
public:
    enum ErrorCode { SYSERR_NONE = 0 };
    static ErrorCode RenameFile(const char* apSource, const char* apDest, bool abOverwrite);
};

namespace BSResource {
    enum ErrorCode {
        // enumerator names after the community CommonLibF4 headers (guess, not from the pdb)
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2,
        kFileError = 3
    };

    unsigned int QPathSeparator();

    class Location {
    public:
        virtual ~Location();
        virtual void Unused08();
        unsigned long long uiUnknown08;
    };

    class LooseFileLocation : public Location {
    public:
        BSFixedString Prefix;
        unsigned int uiMinimumAsyncPacketSize;
        bool bAsyncSupported;

        ErrorCode RenameFile(char const* apSourcePath, char const* apDestPath);
    };
}

// src: PC_PDB_2019 0x141b840c0
BSResource::ErrorCode BSResource::LooseFileLocation::RenameFile(char const* apSourcePath, char const* apDestPath)
{
    char sourcePath[259];
    char destPath[259];

    strcpy_s(sourcePath, 259, Prefix.QString());
    strcat_s(sourcePath, 259, apSourcePath);
    {
        const char* pSrc = sourcePath;
        char* pDst = sourcePath;
        int c;
        while ((c = *pSrc++) != 0) {
            if (c == '/' || c == '\\')
                *pDst++ = (char)BSResource::QPathSeparator();
            else
                *pDst++ = (char)c;
        }
    }

    strcpy_s(destPath, 259, Prefix.QString());
    strcat_s(destPath, 259, apDestPath);
    {
        const char* pSrc = destPath;
        char* pDst = destPath;
        int c;
        while ((c = *pSrc++) != 0) {
            if (c == '/' || c == '\\')
                *pDst++ = (char)BSResource::QPathSeparator();
            else
                *pDst++ = (char)c;
        }
    }

    switch (BSSystemFile::RenameFile(sourcePath, destPath, true)) {
    case 0: return kNone;
    case 1: return kFileError;
    case 2: return kNotExist;
    case 4: return kInvalidPath;
    default: return kFileError;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_RenameFile

// @f4 0x141b84210
namespace ns_BSResource_LooseFileLocation_DeleteFileA {
const char* BSFixedString_QString(void* p);
char BSResource_QPathSeparator();
int BSSystemFile_DeleteFileA(const char* path);

struct PathOwner {
    char pad[0x10];
    char root[16];

    int BSResource_LooseFileLocation_DeleteFileA(const char* relative);
};

int PathOwner::BSResource_LooseFileLocation_DeleteFileA(const char* relative)
{
    char path[0x103];
    strcpy_s(path, 0x103, BSFixedString_QString(root));
    strcat_s(path, 0x103, relative);
    int c = path[0];
    const char* read = path;
    char* write = path;
    while (c != 0) {
        ++read;
        if (c == '/' || c == 0x5c)
            *write = BSResource_QPathSeparator();
        else
            *write = (char)c;
        c = *read;
        ++write;
    }
    switch (BSSystemFile_DeleteFileA(path)) {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_DeleteFileA

// @f4 0x141b84300
namespace ns_BSResource_LooseFileLocation_ConvertSeparators {
char BSResource_QPathSeparator();

void BSResource_LooseFileLocation_ConvertSeparators(char* dest, const char* source)
{
    int c = *source;
    const char* read = source;
    char* write = dest;
    while (c != 0) {
        ++read;
        if (c == '/' || c == 0x5c)
            *write = BSResource_QPathSeparator();
        else
            *write = (char)c;
        c = *read;
        ++write;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_ConvertSeparators

// @f4 0x141b84350
namespace ns_BSResource_LooseFileLocation_DoCreateStream {
// src: PC_PDB_2019 0x141b84350
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

namespace BSResource {

enum ErrorCode { kErrorNone = 0 };
class Stream;
class Location;

class LocationTraverser
{
public:
    virtual ~LocationTraverser();
    virtual void FoundStream(const char* apPath, Location* apLocation); // slot 1
};

struct TranslatedPath_141b84350
{
    char acBuffer[0x108];
    const char* pFileName;
    const char* pEnd;
};

void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char** appFileName, const char** appEnd); // `anonymous namespace'::TranslatedPath::TranslatePath

class Location
{
public:
    virtual ~Location();
    char pad08[8];
};

class LooseFileLocation : public Location
{
public:
    virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation, bool abWritable, LocationTraverser* apTraverser);
    ErrorCode CreateStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<Stream>& arStream, Location*& arpLocation, bool abWritable);
    char pad10[0x10];
};

ErrorCode LooseFileLocation::DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation, bool abWritable, LocationTraverser* apTraverser)
{
    TranslatedPath_141b84350 kPath;
    kPath.pFileName = apPath;
    kPath.pEnd = apPath;
    BSResource_TranslatedPath_TranslatePath(apPath, kPath.acBuffer, &kPath.pFileName, &kPath.pEnd);
    char dirName[0x104];
    char fileName[0x104];
    unsigned int uiDirLength = (unsigned int)(kPath.pFileName - apPath);
    if (uiDirLength)
    {
        kPath.acBuffer[uiDirLength] = 0;
        strcpy_s(dirName, 0x104, kPath.acBuffer);
    }
    else
        dirName[0] = 0;
    if (kPath.pEnd != kPath.pFileName)
        strcpy_s(fileName, 0x104, kPath.pFileName);
    else
        fileName[0] = 0;
    ErrorCode eResult = CreateStreamFromNames(dirName, fileName, arStream, arpLocation, abWritable);
    if (eResult == kErrorNone && apTraverser)
        apTraverser->FoundStream(apPath, this);
    return eResult;
}

}
}   // namespace ns_BSResource_LooseFileLocation_DoCreateStream

// @f4 0x141b84470
namespace ns_BSResource_LooseFileLocation_DoCreateAsyncStream {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    enum ErrorCode {
        E_ERROR_NONE = 0,
        E_ERROR_UNSUPPORTED = 8
    };

    class AsyncStream {};

    class Location {
    public:
        virtual ~Location();
        bool bMounted;
    };

    class LocationTraverser {
    public:
        virtual ~LocationTraverser();
        virtual void ProcessName(const char* apPath, Location* apLocation) throw();
    };

    class LooseFileLocation : public Location {
    public:
        ErrorCode CreateAsyncStreamFromNames(
            const char* apDirName,
            const char* apFileName,
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspResult,
            Location*& arpLocation,
            bool abWritable) throw();

        uint8_t padPrefix[8];
        unsigned int uiMinimumAsyncPacketSize;
        bool bAsyncSupported;

    private:
        virtual ErrorCode DoCreateAsyncStream(
            const char* apPath,
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspResult,
            Location*& arpLocation,
            bool abWritable,
            LocationTraverser* apTraverser);
    };
}

extern "C" void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char** appDirEnd, const char** appFileStart) throw();

namespace {
    struct TranslatedPath {
        TranslatedPath(const char* apPath) throw() : pDirEnd(apPath), pFileStart(apPath) {
            BSResource_TranslatedPath_TranslatePath(apPath, cBuffer, &pDirEnd, &pFileStart);
        }
        char cBuffer[260];
        const char* pDirEnd;
        const char* pFileStart;
    };
}

// src: PC_PDB_2019 0x141b84470
BSResource::ErrorCode BSResource::LooseFileLocation::DoCreateAsyncStream(
    const char* apPath,
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspResult,
    Location*& arpLocation,
    bool abWritable,
    LocationTraverser* apTraverser)
{
    ErrorCode eResult = E_ERROR_UNSUPPORTED;
    if (bAsyncSupported) {
        TranslatedPath translated(apPath);

        char dirName[260];
        const uint32_t dirLen = static_cast<uint32_t>(translated.pDirEnd - apPath);
        if (dirLen != 0) {
            translated.cBuffer[dirLen] = '\0';
            strcpy_s(dirName, sizeof(dirName), translated.cBuffer);
        } else {
            dirName[0] = '\0';
        }

        char fileName[260];
        if (translated.pFileStart != translated.pDirEnd) {
            strcpy_s(fileName, sizeof(fileName), translated.pDirEnd);
        } else {
            fileName[0] = '\0';
        }

        eResult = CreateAsyncStreamFromNames(dirName, fileName, arspResult, arpLocation, abWritable);
        if (eResult == E_ERROR_NONE && apTraverser) {
            apTraverser->ProcessName(apPath, this);
        }
    }
    return eResult;
}
}   // namespace ns_BSResource_LooseFileLocation_DoCreateAsyncStream

// @f4 0x141b845a0
namespace ns_BSResource_LooseFileLocation_DoTraversePrefix {
// src: PC_PDB_2019 0x141b845a0 (BSResource::LooseFileLocation::DoTraversePrefix)

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;
    unsigned int QLength() const;

    const char* pData;  // 00
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1
    };

    class LocationTraverser;

    // src: PC_PDB_2019 (BSResource::Location)
    class Location
    {
    public:
        virtual ~Location();

        bool bMounted;  // 08
    };

    // src: PC_PDB_2019 (BSResource::LooseFileLocation)
    class LooseFileLocation : public Location
    {
    public:
        virtual ErrorCode DoTraversePrefix(const char* apPrefix, LocationTraverser& arTraverser);

    protected:
        static bool DirectoryExists(const char* apPath);

    public:
        BSFixedString Prefix;                   // 10
        unsigned int uiMinimumAsyncPacketSize;  // 18
        bool bAsyncSupported;                   // 1c
    };
}

// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TranslatedPath, the path buffer and the cursors into the prefix)
struct TranslatedPath
{
    char acPath[260];         // 000
    const char* pFileName;    // 108
    const char* pEnd;         // 110
};

// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TranslatedPath::TranslatePath)
void BSResource_TranslatedPath_TranslatePath(const char* apSrc, char* apDest, const char*& arpFileName, const char*& arpEnd);
// src: PC_PDB_2019 (BSResource::`anonymous namespace'::TraversePath)
void BSResource_TraversePath(char* apPath, char* apRelative, char* apFileName, BSResource::LocationTraverser& arTraverser,
    BSResource::LooseFileLocation& arLocation);

BSResource::ErrorCode BSResource::LooseFileLocation::DoTraversePrefix(const char* apPrefix, LocationTraverser& arTraverser)
{
    TranslatedPath path;
    path.pFileName = apPrefix;
    path.pEnd = apPrefix;
    strcpy_s(path.acPath, Prefix.QString());
    BSResource_TranslatedPath_TranslatePath(apPrefix, path.acPath + Prefix.QLength(), path.pFileName, path.pEnd);
    char* pRelative = path.acPath + Prefix.QLength();
    unsigned int uiDirLength = (unsigned int)(path.pFileName - apPrefix);
    pRelative[uiDirLength] = 0;
    if (DirectoryExists(path.acPath)) {
        BSResource_TraversePath(path.acPath, pRelative, pRelative + uiDirLength, arTraverser, *this);
        return kNone;
    }
    return kNotExist;
}
}   // namespace ns_BSResource_LooseFileLocation_DoTraversePrefix

// @f4 0x141b847f0
namespace ns_BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_Location {
int BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser(void* object, void* a, void* b, void* c);

// src: reasoned; stores the object in *result when BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser succeeds (returns 0). Name unknown.
void BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_Location(void* object, void* a, void* b, void** result)
{
    if (BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser(object, a, b, 0) == 0) {
        *result = object;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_Location

// @f4 0x141b84820
namespace ns_BSResource_LooseFileLocation_DoDelete {
// src: reasoned name unknown; kept as the placeholder.
// Builds a path from the object's name plus an entry written by BSResource_TranslatedPath_TranslatePath, then maps the path's kind
// (BSSystemFile_DeleteFileA) to 0 (none), 1, 2 or 3 (anything else).

struct Name
{
    void* data;
};

const char* BSFixedString_QString(const Name* name);
uint32_t BSFixedString_QLength(const Name* name);
struct PathBuffer
{
    char path[0x104];
    void* first;
    void* second;
};

void BSResource_TranslatedPath_TranslatePath(void* entry, char* buffer, void** first, void** second);
int BSSystemFile_DeleteFileA(const char* path);

struct Folder
{
    void* unk00;
    void* unk08;
    Name name;

    int BSResource_LooseFileLocation_DoDelete(void* entry);
};

int Folder::BSResource_LooseFileLocation_DoDelete(void* entry)
{
    PathBuffer buffer;
    buffer.first = entry;
    buffer.second = entry;
    strcpy_s(buffer.path, 0x104, BSFixedString_QString(&name));
    BSResource_TranslatedPath_TranslatePath(entry, buffer.path + BSFixedString_QLength(&name), &buffer.first, &buffer.second);
    switch (BSSystemFile_DeleteFileA(buffer.path))
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileLocation_DoDelete

// @f4 0x141b84900
namespace ns_BSResource_LooseFileLocation_DoGetName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSFixedString_QString(void*);

void BSResource_LooseFileLocation_DoGetName(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m10);
}
}   // namespace ns_BSResource_LooseFileLocation_DoGetName

// @f4 0x141b84910
namespace ns_BSResource_LooseFileLocation_DoGetMinimumAsyncPacketSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BSResource_LooseFileLocation_DoGetMinimumAsyncPacketSize(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace ns_BSResource_LooseFileLocation_DoGetMinimumAsyncPacketSize

// @f4 0x141b84920
namespace ns_UnitTestBSResourceLooseFiles {
// Does nothing (an empty override or callback).
void UnitTestBSResourceLooseFiles()
{
}
}   // namespace ns_UnitTestBSResourceLooseFiles

// @f4 0x141b84930
namespace ns_BSResource_BuildLooseFilePath {
struct Object;

struct Object
{
	unsigned char u0;
};

extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

void BSResource_BuildLooseFilePath(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u0 = 0;
	if (auiArg2)
	{
	strcat_s((char*)apThis, (unsigned int)auiArg1, (const char*)auiArg2);
	}
	if (auiArg3)
	{
	strcat_s((char*)apThis, (unsigned __int64)((unsigned int)auiArg1), (const char*)auiArg3);
	}
	if (auiArg4)
	{
	strcat_s((char*)apThis, (unsigned __int64)((unsigned int)auiArg1), (const char*)auiArg4);
	}
}
}   // namespace ns_BSResource_BuildLooseFilePath

// @f4 0x141b849a0
namespace ns_BSResource_PrefetchFromSystemFile {
uint64_t BSSystemFileStreamer_RequestAt(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BSSystemFileStreamer_Signal();

extern __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

void BSResource_PrefetchFromSystemFile(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult211 = BSSystemFileStreamer_RequestAt(arg1, arg2, arg3, arg4, static_cast<uint32_t>(arg5), 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint8_t value541 = BSResource_bEnableSignalOnPrefetch;
        if (!(value541 == 0)) {
            BSSystemFileStreamer_Signal();
        } else {
            BSResource_PrefetchedWhileDisabled = (BSResource_PrefetchedWhileDisabled + 1);
        }
    }
}
}   // namespace ns_BSResource_PrefetchFromSystemFile

// @f4 0x141b84a00
namespace ns_BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncStream {
// src: PC_PDB_2019 0x141b84a00
// BSResource::`anonymous namespace'::LooseFileAsyncChild::LooseFileAsyncChild
extern "C" char BSSystemFileAsyncFunctor_vftable[];
extern "C" char BSResource_LooseFileAsyncBase_FunctorType_vftable[];
extern "C" char BSResource_StreamBase_vftable[];
extern "C" char BSResource_AsyncStream_vftable[];
extern "C" char BSResource_LooseFileAsyncChild_vftable[];

typedef struct {
    char pad0[8];
    unsigned int f08;
    volatile long f0c;
    unsigned int f10;
    char pad1[0x2c];
    unsigned int f40;
} LooseFileAsyncStream;

typedef struct {
    char pad00[0x18];
    void* vptrA;
    unsigned int f20;
    unsigned long long f28;
    unsigned long long f30;
    unsigned long long f38;
    unsigned long long f40;
    unsigned long long f48;
    unsigned long long f50;
    unsigned long long f58;
    unsigned int f60;
    unsigned long long f64;
    unsigned char f6c;
    unsigned int f70;
    unsigned long long f78;
    unsigned char f80;
    void* vptr0;
    unsigned int f08;
    unsigned int f0c;
    unsigned int f10;
    void* vptrChild;
    void* source;
} LooseFileAsyncChild;

LooseFileAsyncChild* BSResource_LooseFileAsyncChild_Ctor(LooseFileAsyncChild* pthis, LooseFileAsyncStream* apSource)
{
    char* q = (char*)pthis;
    void** pv = (void**)(q + 0x18);
    *pv = BSSystemFileAsyncFunctor_vftable;
    *(unsigned int*)(q + 0x20) = 0;
    memset(q + 0x28, 0, 32);
    *(unsigned long long*)(q + 0x48) = 0;
    pv = (void**)(q + 0x18); *pv = BSResource_LooseFileAsyncBase_FunctorType_vftable;
    *(unsigned long long*)(q + 0x50) = 0;
    *(unsigned long long*)(q + 0x58) = 0;
    *(unsigned int*)(q + 0x60) = 0;
    *(unsigned long long*)(q + 0x64) = 0;
    *(unsigned char*)(q + 0x6c) = 0;
    const unsigned int src40 = apSource->f40;
    unsigned int* const pF70 = (unsigned int*)(q + 0x70);
    *pF70 = src40;
    *(unsigned long long*)(q + 0x78) = 0;
    *(unsigned char*)(q + 0x80) = 0;
    *(void**)(q + 0x00) = BSResource_StreamBase_vftable;
    *(unsigned int*)(q + 0x08) = apSource->f08;
    *(unsigned int*)(q + 0x0c) = apSource->f0c & 1;
    *(void**)(q + 0x00) = BSResource_AsyncStream_vftable;
    *(unsigned int*)(q + 0x10) = apSource->f10;
    *(void**)(q + 0x00) = BSResource_LooseFileAsyncChild_vftable;
    void** psrc = (void**)(q + 0x88); *psrc = apSource;
    LooseFileAsyncStream* s = apSource;
    long cur = s->f0c; long exp;
    do { exp = cur; cur = _InterlockedCompareExchange(&s->f0c, exp + 0x1000, exp); } while (cur != exp);
    return pthis;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncStream

// @f4 0x141b84ac0
namespace ns_BSResource_LooseFileAsyncChild_DoOpen {
extern "C" void BSSystemFileStreamer_ID_dtor(void* id);

// src: PDB 1.10.155
struct LooseFileAsyncStream
{
    virtual int slot0();
    virtual int DoOpen();

    unsigned char pad08[4];      // 0x08
    volatile long uiFlags;       // 0x0c
    unsigned char pad10[0x30];   // 0x10
    unsigned int pathID;         // 0x40
};

// src: PDB 1.10.155
struct LooseFileAsyncChild
{
    virtual int slot0();
    virtual int DoOpen();

    unsigned char pad08[0x68];         // 0x08
    unsigned int pathID;               // 0x70
    unsigned char pad74[0x14];         // 0x74
    LooseFileAsyncStream* spSource;    // 0x88
};

// src: PC_PDB_2019 0x141b84ac0
int BSResource_LooseFileAsyncChild_DoOpen(LooseFileAsyncChild* self)
{
    LooseFileAsyncStream* stream = self->spSource;

    for (;;)
    {
        long flags = stream->uiFlags;
        if (_InterlockedCompareExchange(&stream->uiFlags, flags | 8, flags) == flags)
            break;
    }

    int status = stream->DoOpen();
    unsigned int id = self->spSource->pathID;
    self->pathID = id;

    unsigned int temp = id;
    BSSystemFileStreamer_ID_dtor(&temp);
    return status;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoOpen

// @f4 0x141b84b30
namespace ns_BSResource_LooseFileAsyncChild_DoClose {
struct AsyncTarget {
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();

    uint32_t unk08;
    volatile long flags;
};

// BSResource_LooseFileAsyncChild_DoClose: LooseFileAsyncChild virtual function slot 2; clears three state bits of its target and notifies it.  src: RTTI (class and slot), placeholder name
void BSResource_LooseFileAsyncChild_DoClose(char* self)
{
    AsyncTarget* target = *(AsyncTarget**)(self + 0x88);
    long expected;
    do {
        expected = target->flags;
    } while (_InterlockedCompareExchange(&target->flags, expected & ~0xe, expected) != expected);
    target->slot10();
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoClose

// @f4 0x141b84b60
namespace ns_BSResource_LooseFileAsyncChild_DoClone {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern __declspec(thread) int etMemContextS_2;
void* BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncChild(void*, void*) throw();
void BSTSmartPointer_operator_assign_BSResource_AsyncStream(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = etMemContextS_2;
        etMemContextS_2 = val;
    }
    ~ScopedTracker() {
        etMemContextS_2 = old;
    }
};

void BSResource_LooseFileAsyncChild_DoClone(void* apArg1, void* apArg2)
{
    ScopedTracker tracker(9);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    if (p)
    {
        p = BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncChild(p, apArg1);
    }
    BSTSmartPointer_operator_assign_BSResource_AsyncStream(apArg2, p);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoClone

// @f4 0x141b84c10
namespace ns_BSResource_LooseFileAsyncChild_DoStartRead {
struct AsyncChildState
{
    uint8_t readState[0x70];
};

struct SharedReadState;

struct ParentFile
{
    uint8_t fileState[0x30];
    uint32_t readFlags;
};

struct LooseFileAsyncChild
{
    uint8_t streamState[0x18];
    AsyncChildState child;
    ParentFile* parent;

    uint32_t DoStartRead(void* buffer, uint64_t byteCount, uint64_t offset);
};

uint32_t BSResource_LooseFileAsyncBase_StartRead(AsyncChildState* child, void* buffer, uint64_t byteCount,
                       uint64_t offset, uint32_t* readFlags);

uint32_t LooseFileAsyncChild::DoStartRead(void* buffer, uint64_t byteCount, uint64_t offset)
{
    return BSResource_LooseFileAsyncBase_StartRead(&child, buffer, byteCount, offset, &parent->readFlags);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoStartRead

// @f4 0x141b84c40
namespace ns_BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead {
struct Block;

struct BlockRange
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
};

struct RangeOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BlockRange range;
};

int32_t BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(BlockRange* range, Block* block, uint32_t size, uint64_t address, BlockRange* ownerRange,
                      uint32_t alignment);

struct RangeAllocator
{
    void* unk00;
    void* unk08;
    uint32_t alignment;
    uint32_t unk14;
    BlockRange range;
    RangeOwner* owner;

    int32_t BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead(Block* block, uint32_t size, uint64_t address);
};

// Passes the request on to the range, together with the owner's range and the alignment.
int32_t RangeAllocator::BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead(Block* block, uint32_t size, uint64_t address)
{
    return BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(&range, block, size, address, &owner->range, alignment);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoStartPacketAlignedBufferedRead

// @f4 0x141b84c70
namespace ns_BSResource_LooseFileAsyncChild_DoStartWrite {
// Completion functor whose OVERLAPPED block the file write fills in.  src: RTTI (LooseFileAsyncBase::FunctorType)
struct AsyncFunctor {
    const void* const* vtable;   // 0x00
    uint32_t state;              // 0x08
    uint32_t threadID;           // 0x0C
    void* internal;              // 0x10  OVERLAPPED
    void* internalHigh;          // 0x18
    uint32_t offset;             // 0x20
    uint32_t offsetHigh;         // 0x24
    void* event;                 // 0x28
};

// Open file: last error in the low 31 bits, open flag in bit 31, then the handle.
struct AsyncFile {
    uint32_t state;   // 0x00
    void* handle;     // 0x08

    uint32_t BSSystemFile_DoWriteAsync(const void* buffer, uint32_t size, uint64_t offset, void* request);
    void SetError(uint32_t error)
    {
        state &= 0x80000000;
        state |= error;
    }
};

// The stream that owns the file.
struct AsyncStreamOwner {
    const void* const* vtable;   // 0x00
    uint32_t unk08;              // 0x08
    uint32_t unk0C;              // 0x0C
    void* unk10;                 // 0x10
    void* unk18;                 // 0x18
    void* unk20;                 // 0x20
    void* unk28;                 // 0x28
    AsyncFile file;              // 0x30
};

// Stream base of the child.
struct ChildStream {
    virtual ~ChildStream();
    uint32_t unk08;              // 0x08
    uint32_t unk0C;              // 0x0C
    void* unk10;                 // 0x10
};

// Request state shared by the loose-file async streams.  src: RTTI (LooseFileAsyncBase)
struct AsyncRequestBase {
    AsyncFunctor functor;        // 0x00
    void* unk30;                 // 0x30
    void* unk38;                 // 0x38
    void* unk40;                 // 0x40
    void* unk48;                 // 0x48
    void* unk50;                 // 0x50
    void* unk58;                 // 0x58
    void* unk60;                 // 0x60
    bool done;                   // 0x68

    uint32_t StartWrite(AsyncFile& file, const void* buffer, uint32_t size, uint64_t offset)
    {
        done = false;
        uint32_t error = file.BSSystemFile_DoWriteAsync(buffer, size, offset, this);
        file.SetError(error);
        return error;
    }
};

// Child stream issuing requests against its parent's file.  src: RTTI (LooseFileAsyncChild)
struct AsyncChild : ChildStream, AsyncRequestBase {
    AsyncStreamOwner* parent;    // 0x88

    uint32_t BSResource_LooseFileAsyncChild_DoStartWrite(const void* buffer, uint32_t size, uint64_t offset);
};

// Starts an overlapped write and maps the file error to the stream's result code.
uint32_t AsyncChild::BSResource_LooseFileAsyncChild_DoStartWrite(const void* buffer, uint32_t size, uint64_t offset)
{
    uint32_t error = StartWrite(parent->file, buffer, size, offset);
    switch (error) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 1;
    case 4: return 2;
    }
    return 3;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoStartWrite

// @f4 0x141b84ce0
namespace ns_BSResource_LooseFileAsyncChild_DoTruncate {
struct StreamState
{
    uint32_t statusAndFlags;
};

struct StreamHandle
{
    uint8_t handleState[0x30];
    StreamState stream;
};

struct StreamReader
{
    uint8_t readerState[0x88];
    StreamHandle* handle;

    uint32_t BSResource_LooseFileAsyncChild_DoTruncate(int64_t distance);
};

uint32_t BSSystemFile_DoTruncate(StreamState* stream, int64_t distance);

uint32_t StreamReader::BSResource_LooseFileAsyncChild_DoTruncate(int64_t distance)
{
    StreamHandle* current = handle;
    uint32_t status = BSSystemFile_DoTruncate(&current->stream, distance);
    current->stream.statusAndFlags &= 0x80000000u;
    current->stream.statusAndFlags |= status;
    uint32_t result;
    switch (status)
    {
    case 0: result = 0; break;
    case 1: result = 3; break;
    case 2: result = 1; break;
    case 4: result = 2; break;
    default: result = 3; break;
    }
    return result;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoTruncate

// @f4 0x141b84d40
namespace ns_BSResource_LooseFileAsyncChild_DoWait {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void BSResource_LooseFileAsyncBase_WaitOperation(void*);

void BSResource_LooseFileAsyncChild_DoWait(Object* apArg1)
{
    BSResource_LooseFileAsyncBase_WaitOperation(&apArg1->m18);
}
}   // namespace ns_BSResource_LooseFileAsyncChild_DoWait

// @f4 0x141b84d50
namespace ns_BSResource_LooseFileAsyncChild_DoGetInfo {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct Obj {
    char m_pad[0x88];
    Base* m_obj;
};

void BSResource_LooseFileAsyncChild_DoGetInfo(Obj* self) { self->m_obj->target(); }
}   // namespace ns_BSResource_LooseFileAsyncChild_DoGetInfo

// @f4 0x141b84d70
namespace ns_BSResource_TraversePath {
extern unsigned char string_3[];
extern unsigned char pcReplaceWith_part[];
extern unsigned char string_699[];
extern unsigned char op_part[];
extern unsigned char op_part_2[];
extern unsigned char cSep[];
extern unsigned char cSep_1[];
extern unsigned char S1_BSResourceLooseFiles[];
void BSSystemDir_ctor(__int64, __int64);
void BSSystemDir_dtor(__int64);
int BSSystemDir_NextEntry(__int64, __int64);
void BSResource_TraversePath(__int64, __int64, __int64, __int64, __int64);
extern "C" char BSResource_QPathSeparator();
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

void BSResource_TraversePath(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
    struct { __int64 q[78]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1023;
    unsigned int v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    unsigned int v1044;
    __int64 v1053;
    unsigned int v1054;
    unsigned int v1055;
    unsigned int v1056;
    unsigned char v1057;
    unsigned char v1058;
    size_t v1061;
    __int64 v1062;
    __int64 v1064;
    __int64 v1065;
    __int64 v1067;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1117;
    __int64 v1118;
    __int64 v1119;
    __int64 v1133;
    __int64 v1135;
    __int64 v1150;
    __int64 v1151;
    __int64 v1165;
    unsigned int t3;
    unsigned int t9;
    unsigned int t28;
    v1005 = a0;
    v1006 = a0;
    v1007 = (__int64)&lframe + 16;
    v1008 = a3;
    v1009 = a2;
    *(unsigned char*)((char*)&lframe) = 0;
    BSSystemDir_ctor(v1007, v1006);
    v1023 = *(unsigned int*)S1_BSResourceLooseFiles;
    t3 = (unsigned char)(v1023 & 1u);
    if (t3 == 0) {
        v1024 = v1023 | 1u;
        *(unsigned int*)S1_BSResourceLooseFiles = v1024;
        v1029 = (unsigned char)BSResource_QPathSeparator();
        *(unsigned char*)cSep_1 = 0;
        *(unsigned char*)cSep = v1029;
    }
    v1038 = (__int64)&lframe;
    v1039 = (__int64)&lframe + 16;
    v1044 = (unsigned int)BSSystemDir_NextEntry(v1039, v1038);
    if (*(unsigned char*)((char*)&lframe) == 0) {
        v1053 = a4;
        L141b84df1:;
        if (v1044 == 0) {
            v1054 = *(unsigned int*)((char*)&lframe + 288);
            v1055 = v1054;
            v1056 = (unsigned int)(v1055 >> 4);
            t9 = (unsigned char)(v1056 & 1u);
            if (t9 != 0) {
                v1057 = *(unsigned char*)((char*)&lframe + 332);
                v1058 = *(unsigned char*)((char*)&lframe + 333);
                if (v1057 == string_3[0] && v1058 == pcReplaceWith_part[0]) goto L141b84ecc;
                if (v1057 == string_699[0] && v1058 == op_part[0]) {
                    if (memcmp((const char*)&lframe + 334, (const char*)op_part_2, 1) == 0) goto L141b84ecc;
                }
                v1061 = strlen((const char*)((char*)&lframe + 332));
                ++v1061;
                v1062 = v1005;
                v1064 = v1009;
                v1065 = v1062 - v1009;
                v1067 = v1065 + 260;
                strcpy_s((char*)v1064, (size_t)v1067, (const char*)((char*)&lframe + 332));
                strcat_s((char*)v1009, (size_t)(v1061 + 1), (const char*)cSep);
                v1097 = a4;
                v1098 = a1;
                v1099 = (__int64)v1061 + v1009;
                v1100 = v1008;
                v1101 = v1005;
                BSResource_TraversePath(v1101, v1098, v1099, v1100, v1097);
                v1053 = a4;
                goto L141b84f06;
            }
            L141b84ecc:;
            t28 = v1054 & 672u;
            if (t28 != 0) {
                v1115 = v1005;
                v1116 = (__int64)&lframe + 332;
                v1117 = v1009;
                v1118 = v1115 - v1009;
                v1119 = v1118 + 260;
                strcpy_s((char*)v1117, (size_t)v1119, (const char*)v1116);
                v1133 = *(unsigned __int64*)(v1008);
                v1135 = v1053;
                ((void (*)(__int64, __int64, __int64))(*(unsigned __int64*)((char*)v1133 + 8)))(v1008, a1, v1135);
            }
            L141b84f06:;
            v1150 = (__int64)&lframe;
            v1151 = (__int64)&lframe + 16;
            v1044 = (unsigned int)BSSystemDir_NextEntry(v1151, v1150);
            if (*(unsigned char*)((char*)&lframe) == 0) goto L141b84df1;
        }
    }
    v1165 = (__int64)&lframe + 16;
    BSSystemDir_dtor(v1165);
    return;
}
}   // namespace ns_BSResource_TraversePath

// @f4 0x141b84ff0
namespace ns_BSResource_AsyncStream_ctor {
struct AsyncStream;

struct IStreamSource {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual uint32_t unk58();
};

extern uint8_t BSResource_AsyncStream_vftable;

struct AsyncStream {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

AsyncStream* BSResource_AsyncStream_ctor(AsyncStream* self, uint32_t id, bool flag, IStreamSource* source)
{
    self->unk08 = id;
    self->unk0C = flag ? 1 : 0;
    self->vtable = &BSResource_AsyncStream_vftable;
    self->unk10 = source->unk58();
    return self;
}
}   // namespace ns_BSResource_AsyncStream_ctor

// @f4 0x141b86000
namespace ns_BSResource_LooseFileStream_DoGetInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSResource_LooseFileStreamBase_GetFileInfo(void*);

void BSResource_LooseFileStream_DoGetInfo(Object* apArg1)
{
    BSResource_LooseFileStreamBase_GetFileInfo(&apArg1->m10);
}
}   // namespace ns_BSResource_LooseFileStream_DoGetInfo

// @f4 0x141b86010
namespace ns_BSResource_LooseFileStream_DoGetKey {
namespace BSResource {

// Loose-file backed resource stream.  // src: RTTI
class LooseFileStream {
public:
    virtual ~LooseFileStream();

    uint64_t DoGetKey();

    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
    uint32_t unk38;
};

// Virtual function slot 3: promotes the cached dword into the high half of a
// 64-bit result.
uint64_t LooseFileStream::DoGetKey()
{
    return (uint64_t)unk38 << 32;
}

}
}   // namespace ns_BSResource_LooseFileStream_DoGetKey

// @f4 0x141b86020
namespace ns_BSResource_LooseFileStream_DoGetName {
struct OwnerState;

struct Object {
    char* data;
    Object& BSFixedString_operator_shl(const char* str);
};

struct Source {
    uint8_t unk00[0x18];
    Object first;
    Object second;
};
void* BSFixedString_QString(OwnerState*);
extern "C" int (*imp_strcpy_s)(char* dest, size_t size, const char* src);
extern "C" int (*imp_strcat_s)(char* dest, size_t size, const char* src);

bool BSResource_LooseFileStream_DoGetName(Source* source, Object* result)
{
    if (reinterpret_cast<const char*>(BSFixedString_QString(reinterpret_cast<OwnerState*>(&source->first))) == 0 ||
        reinterpret_cast<const char*>(BSFixedString_QString(reinterpret_cast<OwnerState*>(&source->second))) == 0)
        return false;

    char buffer[0x104];
    imp_strcpy_s(buffer, sizeof(buffer), reinterpret_cast<const char*>(BSFixedString_QString(reinterpret_cast<OwnerState*>(&source->first))));
    imp_strcat_s(buffer, sizeof(buffer), reinterpret_cast<const char*>(BSFixedString_QString(reinterpret_cast<OwnerState*>(&source->second))));
    result->BSFixedString_operator_shl(buffer);
    return true;
}
}   // namespace ns_BSResource_LooseFileStream_DoGetName

// @f4 0x141b86150
namespace ns_BSResource_LooseFileStream_DoOpen {
struct Target {
    uint8_t unk00[0x18];
};

struct FileState {
    uint32_t status;
    uint8_t unk04[0x0c];
};

struct FileInfo {
    uint8_t unk00[0x08];
    FILETIME modifiedTime;
    uint8_t unk10[0x08];
    uint32_t version;
};

struct StreamId {
    uint32_t version;
    uint8_t unk04[0x04];
};

struct Stream {
    uint8_t unk000[0x08];
    uint32_t infoVersion;
    uint32_t flags;
    Target target;
    FileState file;
    StreamId id;
    FILETIME modifiedTime;
    uint8_t unk048[0x08];
    void* handle;
};

uint32_t BSResource_LooseFileStreamBase_OpenFile(Target* target, bool readOnly, uint32_t mode);
uint32_t BSSystemFile_DoGetInfo(FileState* file, FileInfo* info);
void BSSystemFileStreamer_ID_dtor(StreamId* id);
void BSSystemFileStreamer_UpdateFileVersion(StreamId* id);
void BSResource_LooseFileStream_CreateBuffer(Stream* stream);

extern LONG (*imp_CompareFileTime)(const FILETIME*, const FILETIME*);

// src: PC_PDB_2019 0x141b86150
uint32_t BSResource_LooseFileStream_DoOpen(Stream* stream)
{
    uint32_t flagBits = stream->flags;
    uint32_t error = BSResource_LooseFileStreamBase_OpenFile(&stream->target, (flagBits & 1) != 0, 0);
    stream->handle = 0;

    if (error == 0) {
        FileInfo info;
        error = BSSystemFile_DoGetInfo(&stream->file, &info);
        stream->file.status = (stream->file.status & 0x80000000) | error;
        if (error == 0) {
            stream->infoVersion = info.version;
            uint32_t idVersion = stream->id.version;

            StreamId tempId;
            tempId.version = 0xffffffff;
            BSSystemFileStreamer_ID_dtor(&tempId);

            if (idVersion != 0xffffffff) {
                if (imp_CompareFileTime(&stream->modifiedTime, &info.modifiedTime) != 0) {
                    stream->modifiedTime = info.modifiedTime;
                    BSSystemFileStreamer_UpdateFileVersion(&stream->id);
                }
            } else if (stream->flags & 2) {
                BSResource_LooseFileStream_CreateBuffer(stream);
            }
        }
    }

    switch (error) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 1;
    case 4: return 2;
    default: return 3;
    }
}
}   // namespace ns_BSResource_LooseFileStream_DoOpen

// @f4 0x141b86250
namespace ns_BSResource_LooseFileAsyncStream_DoPrefetchAt {
// The base object with the byte flag at .tls+0x9d8.  src: reasoned name
struct LooseFileAsyncStream {
    char pad00[0x30];  // +0x000
    char sub30[0x70];  // +0x030
    char fieldA0[1];   // +0x0a0
};

// Runs the base read on the stream's sub-object.  src: reasoned name
extern "C" bool BSSystemFileStreamer_RequestAt(void* self, void* destination, void* argument1,
                              void* argument2, uint32_t argument3, void* argument4);

// Handles the failure path.  src: reasoned name
extern "C" void BSSystemFileStreamer_Signal();

// Per-thread state: a flag byte and a counter four bytes later.
// src: reasoned name
extern "C" __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern "C" __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

// Reads into the caller's destination while updating the thread state.
// src: reasoned name (LooseFileAsyncStream, virtual slot 10)
int32_t ReadAsync(LooseFileAsyncStream* self, void* argument1, void* argument2,
                  uint32_t argument3)
{
    if (!BSSystemFileStreamer_RequestAt((char*)self + 0x30, (char*)self + 0xa0, argument1,
                       argument2, argument3, NULL))
        return 0;

    if (BSResource_bEnableSignalOnPrefetch != 0) {
        BSSystemFileStreamer_Signal();
        return 0;
    }

    ++BSResource_PrefetchedWhileDisabled;
    return 0;
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoPrefetchAt

// @f4 0x141b862c0
namespace ns_BSResource_LooseFileStream_DoPrefetchAt {
uint64_t BSSystemFileStreamer_RequestAt(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BSSystemFileStreamer_Signal();

extern __declspec(thread) uint8_t BSResource_bEnableSignalOnPrefetch;
extern __declspec(thread) uint32_t BSResource_PrefetchedWhileDisabled;

uint32_t BSResource_LooseFileStream_DoPrefetchAt(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult351 = BSSystemFileStreamer_RequestAt((arg1 + 0x28), arg1 + 0x38, arg2, arg3, static_cast<uint32_t>(arg4), 0);
    if (!(static_cast<uint8_t>(callResult351) == 0)) {
        const uint8_t value681 = BSResource_bEnableSignalOnPrefetch;
        if (!(value681 == 0)) {
            BSSystemFileStreamer_Signal();
        } else {
            BSResource_PrefetchedWhileDisabled = (BSResource_PrefetchedWhileDisabled + 1);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_LooseFileStream_DoPrefetchAt

// @f4 0x141b86330
namespace ns_BSResource_LooseFileStream_DoQTaggedPrioritizedReadSupported {
void BSSystemFileStreamer_ID_dtor(int* value);

struct Object {
    char unk00[0x38];
    int handle;  // 38
};

// src: reasoned; true when the object has a handle (BSSystemFileStreamer_ID_dtor runs on a scratch -1 first). Name unknown.
bool BSResource_LooseFileStream_DoQTaggedPrioritizedReadSupported(const Object* object)
{
    int handle = object->handle;
    int scratch = -1;
    BSSystemFileStreamer_ID_dtor(&scratch);
    return handle != -1;
}
}   // namespace ns_BSResource_LooseFileStream_DoQTaggedPrioritizedReadSupported

// @f4 0x141b86360
namespace ns_BSResource_LooseFileStream_DoRead {
class BSEventFlag;
namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    enum ErrorCode : int { kSuccess = 0 };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
};

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int value;
        ID() : value(~0u) {}
        ~ID();
    };

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile*, const ID&, void*, uint64_t,
        uint64_t, uint64_t&, unsigned int, bool, BSEventFlag*);
}

namespace BSResource {
    // Enumerator names are inferred from the file error mapping.
    enum ErrorCode { kSuccess, kNotExist, kInvalidPath, kFileError };

    namespace { struct LooseFileSBTraits; }
    template <class Traits> class StreamBuffer;
}

BSResource::ErrorCode BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(BSResource::StreamBuffer<BSResource::LooseFileSBTraits>*,
    void*, uint64_t, uint64_t, uint64_t&);

namespace BSResource {
namespace {
    // Name inferred from the shared loose-file error mapping.
    inline ErrorCode ConvertErrorCode(BSSystemFile::ErrorCode error)
    {
        switch (error) {
        case 0: return kSuccess;
        case 1: return kFileError;
        case 2: return kNotExist;
        case 4: return kInvalidPath;
        default: return kFileError;
        }
    }

    class LooseFileStream {
    public:
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

        // Field names inferred from the file operations.
        mutable unsigned int uiSize;
        unsigned int uiFlags;
        BSFixedString prefix;
        BSFixedString directory;
        BSFixedString name;
        BSSystemFile file;
        BSSystemFileStreamer::ID id;
        FILETIME modificationTime;
        void* uiUnknown48; // meaning unknown
        mutable uint64_t uiPosition;
        StreamBuffer<LooseFileSBTraits>* pBuffer;
    };
}
}

// src: PC_PDB_2019 0x141b86360
BSResource::ErrorCode BSResource::LooseFileStream::DoRead(void* apBuffer, uint64_t auiBytes,
    uint64_t& auiRead) const
{
    ErrorCode result;
    if (pBuffer) {
        result = BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(pBuffer, apBuffer, uiPosition, auiBytes, auiRead);
    } else {
        unsigned int streamID = id.value;
        unsigned int invalidID = BSSystemFileStreamer::ID().value;
        result = kSuccess;
        if (streamID != invalidID && BSSystemFileStreamer::ReadAt(&file, id, apBuffer, auiBytes, uiPosition,
                auiRead, 0, true, 0) == BSSystemFile::kSuccess) {
            auiRead = auiRead < auiBytes ? auiRead : auiBytes;
        } else {
            BSSystemFile::ErrorCode error = file.DoRead(apBuffer, auiBytes, auiRead);
            file.uiFlags = (file.uiFlags & 0x80000000u) | error;
            result = ConvertErrorCode(static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu));
        }
    }
    uiPosition += auiRead;
    uint64_t position = uiPosition;
    if (position > uiSize)
        uiSize = static_cast<unsigned int>(position);
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoRead

// @f4 0x141b864a0
namespace ns_BSResource_LooseFileStream_DoReadAt {
class BSStringPool { public: class Entry; };
class BSFixedString { BSStringPool::Entry* pData; };
class BSEventFlag;
namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    enum ErrorCode { kSuccess };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
};

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int uiID;
        ID() : uiID(~0u) {}
        ~ID();
    };

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile*, const ID&, void*, uint64_t,
        uint64_t, uint64_t&, unsigned int, bool, BSEventFlag*);
}

namespace BSResource {
    // Reasoned names: values 1-3 are what system file errors 2, 4 and others map to.
    enum ErrorCode { kSuccess, kMissing, kBadPath, kFailed };
    namespace { struct LooseFileSBTraits; }
    template<class Traits> class StreamBuffer;
    class LooseFileLocation;
}

BSResource::ErrorCode BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(BSResource::StreamBuffer<BSResource::LooseFileSBTraits>*,
    void*, uint64_t, uint64_t, uint64_t&);

namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase();
        mutable uint32_t size;
        uint32_t flags;
    };

    class Stream : public StreamBase {
    public:
        virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
    };

namespace {
    // Field names inferred from loose file open, clone, seek and read operations.
    struct LooseFileStreamBase {
        BSFixedString prefix;
        BSFixedString directory;
        BSFixedString name;
        BSSystemFile file;
        BSSystemFileStreamer::ID id;
    };

    class LooseFileStream : public Stream, public LooseFileStreamBase {
    public:
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        uint64_t uiUnknown40; // meaning unknown
        LooseFileLocation* location;
        uint64_t position;
        StreamBuffer<LooseFileSBTraits>* buffer;
    };
}
}

// src: PC_PDB_2019 0x141b864a0
BSResource::ErrorCode BSResource::LooseFileStream::DoReadAt(void* apBuffer, uint64_t auiBytes,
    uint64_t auiPos, uint64_t& auiRead) const
{
    ErrorCode result;
    if (buffer) {
        result = BSResource_StreamBuffer_BSResource_LooseFileSBTraits_ReadAt(buffer, apBuffer, auiPos, auiBytes, auiRead);
    } else {
        unsigned int streamID = id.uiID;
        unsigned int invalidID = BSSystemFileStreamer::ID().uiID;
        result = kSuccess;
        if (streamID == invalidID || BSSystemFileStreamer::ReadAt(&file, id, apBuffer,
                auiBytes, auiPos, auiRead, 0, true, 0) != BSSystemFile::kSuccess) {
            BSSystemFile::ErrorCode error = file.DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
            file.uiFlags = (file.uiFlags & 0x80000000u) | error;
            error = static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu);
            switch (error) {
            case 0: result = kSuccess; break;
            case 1: result = kFailed; break;
            case 2: result = kMissing; break;
            case 4: result = kBadPath; break;
            default: result = kFailed; break;
            }
        }
    }
    uint64_t end = auiPos + auiRead;
    if (end > size)
        size = static_cast<uint32_t>(end);
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoReadAt

// @f4 0x141b865e0
namespace ns_BSResource_LooseFileStream_DoSeek {
namespace BSSystemFileStreamer {
    struct ID {
        unsigned int value;
        ID() : value(~0u) {}
        ~ID();
    };
}

namespace BSResource { namespace { class LooseFileStream; } }

class BSSystemFile {
public:
    // Enumerator names inferred from the seek and error mappings.
    enum SeekMode { kBegin, kCurrent, kEnd };
    enum ErrorCode { kSuccess };
    mutable unsigned int uiFlags;
    void* hFile;
private:
    friend class BSResource::LooseFileStream;
    ErrorCode DoSeek(int64_t, SeekMode, uint64_t&) const;
};

namespace BSResource {
    // Enumerator names inferred from the seek and error mappings.
    enum ErrorCode { kSuccess, kNotExist, kInvalidPath, kFileError };
    enum SeekMode { kBegin, kCurrent, kEnd };
    template<class Traits> class StreamBuffer;
    namespace {
        struct LooseFileSBTraits;

        class LooseFileStream {
        public:
            virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const;

            // Field names inferred from the file operations.
            mutable unsigned int uiSize;
            unsigned int uiFlags;
            BSFixedString prefix;
            BSFixedString directory;
            BSFixedString name;
            BSSystemFile file;
            BSSystemFileStreamer::ID id;
            uint64_t uiUnknown40; // meaning unknown
            uint64_t uiUnknown48; // meaning unknown
            mutable uint64_t uiPosition;
            StreamBuffer<LooseFileSBTraits>* pBuffer;
        };
    }
}

// src: PC_PDB_2019 0x141b865e0
BSResource::ErrorCode BSResource::LooseFileStream::DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const
{
    ErrorCode result = kSuccess;
    bool useFile = false;
    if (!pBuffer) {
        unsigned int streamID = id.value;
        unsigned int invalidID = BSSystemFileStreamer::ID().value;
        if (streamID == invalidID)
            useFile = true;
    }
    if (useFile) {
        BSSystemFile::SeekMode mode = BSSystemFile::kCurrent;
        switch (aeWhence) {
        case kBegin: mode = BSSystemFile::kBegin; break;
        case kCurrent: mode = BSSystemFile::kCurrent; break;
        case kEnd: mode = BSSystemFile::kEnd; break;
        }
        BSSystemFile::ErrorCode error = file.DoSeek(aiOffset, mode, uiPosition);
        file.uiFlags = (file.uiFlags & 0x80000000u) | error;
        BSSystemFile::ErrorCode fileError = static_cast<BSSystemFile::ErrorCode>(file.uiFlags & 0x3fffffffu);
        ErrorCode converted;
        switch (fileError) {
        case 0: converted = kSuccess; break;
        case 1: converted = kFileError; break;
        case 2: converted = kNotExist; break;
        case 4: converted = kInvalidPath; break;
        default: converted = kFileError; break;
        }
        result = converted;
    } else {
        int64_t position = uiPosition;
        int64_t size = uiSize;
        switch (aeWhence) {
        case kBegin: position = aiOffset; break;
        case kCurrent: position += aiOffset; break;
        case kEnd: position = size + aiOffset; break;
        }
        if (position < 0)
            position = 0;
        else if (position >= size)
            position = size;
        uiPosition = position;
    }
    auiPos = uiPosition;
    uint64_t position = uiPosition;
    if (position > uiSize)
        uiSize = static_cast<unsigned int>(position);
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoSeek

// @f4 0x141b86720
namespace ns_BSResource_LooseFileStream_DoSetEndOfStream {
// src: PC_PDB_2019 0x141b86720

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

namespace BSResource
{
namespace
{
class LooseFileSBTraits;
class LooseFileStream;
}
}

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4
    };

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    friend class BSResource::LooseFileSBTraits;
    friend class BSResource::LooseFileStream;

    ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
    ErrorCode DoSetEndOfFile() const;
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID() : uiID(0xffffffff) {}
    ~ID();
    bool operator!=(const ID& arOther) const { return uiID != arOther.uiID; }

    unsigned int uiID;
};

BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                               unsigned __int64 auiPos, unsigned __int64& auiRead, unsigned int auiFlags, bool abWait,
                               BSEventFlag* apFlag);
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_PARAM = 8
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);
    ErrorCode Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten);

    BSSystemFileStreamer::ID kStreamerID;   // 0x00
};

inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSF_NONE:
        return RESOURCE_NONE;
    case BSSystemFile::BSSF_NOT_EXIST:
        return RESOURCE_FILE_ERROR;
    case BSSystemFile::BSSF_INVALID_PATH:
        return RESOURCE_NOT_EXIST;
    case BSSystemFile::BSSF_INVALID_TYPE:
        return RESOURCE_INVALID_PATH;
    default:
        return RESOURCE_FILE_ERROR;
    }
}

// src: PC_PDB_2019 (BSResource::Stream), the part this function uses
class Stream
{
public:
    virtual ~Stream();
    virtual ErrorCode DoSetEndOfStream() = 0;

    unsigned int uiTotalSize;     // 0x08
};

// A stream over a loose file on disk.
class LooseFileStream : public Stream
{
public:
    virtual ErrorCode DoSetEndOfStream();

    unsigned char pad10[0x18];
    BSSystemFile kFile;           // 0x28
    unsigned char pad38[0x18];
    unsigned int uiPosition;      // 0x50
};

// Ends the file at the current position.
ErrorCode LooseFileStream::DoSetEndOfStream()
{
    BSSystemFile::ErrorCode eError = kFile.DoSetEndOfFile();
    kFile.uiFlags &= 0x80000000;
    kFile.uiFlags |= eError;
    ErrorCode eResult = ConvertError(eError);
    if (eResult == RESOURCE_NONE)
        uiTotalSize = uiPosition;
    return eResult;
}
}
}
}   // namespace ns_BSResource_LooseFileStream_DoSetEndOfStream

// @f4 0x141b867a0
namespace ns_BSResource_LooseFileAsyncStream_DoStartPacketAlignedBufferedRead {
struct ReadRequest;
struct ReadCompletion
{
    void* callback;
    void* context;
    void* state;
};

struct AlignedReader
{
    void* stream;
};

struct StreamReader
{
    const void* dispatchTable;
    void* source;
    uint32_t alignment;
    uint32_t flags;
    uint64_t streamOffset;
    uint64_t streamLength;
    void* readState;
    ReadCompletion completion;
    AlignedReader reader;
};

uint32_t BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(AlignedReader* reader, ReadRequest* request, uint32_t length,
                       uint64_t offset, ReadCompletion* completion, uint32_t alignment);

uint32_t BSResource_LooseFileAsyncStream_DoStartPacketAlignedBufferedRead(StreamReader* reader, ReadRequest* request, uint32_t length, uint64_t offset)
{
    return BSResource_LooseFileAsyncBase_StartPacketAlignedBufferedRead(&reader->reader, request, length, offset,
                         &reader->completion, reader->alignment);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoStartPacketAlignedBufferedRead

// @f4 0x141b867d0
namespace ns_BSResource_LooseFileAsyncStream_DoStartRead {
struct Request;

struct Reader
{
    uint32_t BSResource_LooseFileAsyncBase_StartRead(void* buffer, uint64_t bytes, uint64_t* read, Request* request);
};

struct Request
{
    uint8_t unk00[0x18];
};

struct Stream
{
    uint32_t BSResource_LooseFileAsyncStream_DoStartRead(void* buffer, uint64_t bytes, uint64_t* read);

    uint8_t           unk00[0x30];
    Request request; // 0x30
    Reader  reader;  // 0x48
};

// Reads through the stream's reader, using the stream's own request block.
uint32_t Stream::BSResource_LooseFileAsyncStream_DoStartRead(void* buffer, uint64_t bytes, uint64_t* read)
{
    return reader.BSResource_LooseFileAsyncBase_StartRead(buffer, bytes, read, &request);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoStartRead

// @f4 0x141b867f0
namespace ns_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead {
struct Part28_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead { void* a; void* b; };
struct Part38_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead { void* a; };

uint32_t BSSystemFileStreamer_ReadAtAsync(Part28_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead* first, Part38_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead* second, void* a, void* b, void* c,
                       uint32_t d, void* e, void* f, void* g, bool flag, void* zero);

class Holder_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead {
public:
    uint32_t BSResource_LooseFileStream_DoStartTaggedPrioritizedRead(void* a, void* b, void* c, uint32_t d, void* e, void* f, void* g);

    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    Part28_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead part28;
    Part38_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead part38;
};

uint32_t Holder_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead::BSResource_LooseFileStream_DoStartTaggedPrioritizedRead(void* a, void* b, void* c, uint32_t d, void* e, void* f, void* g)
{
    uint32_t result = 8;
    if (!BSSystemFileStreamer_ReadAtAsync(&part28, &part38, a, b, c, d, e, f, g, true, 0))
        result = 0;
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoStartTaggedPrioritizedRead

// @f4 0x141b86870
namespace ns_BSResource_LooseFileAsyncStream_DoStartWrite {
struct Inner
{
    char unk00[0x68];
    bool flag;
};

struct State
{
    char unk00[0x30];
    uint32_t status;
    char unk34[0x14];
    Inner inner;
};

uint32_t BSSystemFile_DoWriteAsync(uint32_t* status, void* arg2, void* arg3, void* arg4, Inner* inner);

uint32_t BSResource_LooseFileAsyncStream_DoStartWrite(State* state, void* arg2, void* arg3, void* arg4)
{
    Inner* inner = &state->inner;
    uint32_t* status = &state->status;
    inner->flag = false;
    uint32_t result = BSSystemFile_DoWriteAsync(status, arg2, arg3, arg4, inner);
    *status &= 0x80000000;
    *status |= result;
    switch (result)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoStartWrite

// @f4 0x141b868d0
namespace ns_BSResource_LooseFileAsyncStream_DoTruncate {
// The animation sub-object the object holds at 0x30.  src: reasoned name
struct AnimState {
    uint32_t flags;  // +0x00
};

// The object being re-evaluated.  src: reasoned name
struct AnimObject {
    char pad00[0x30];
    AnimState state;  // +0x30
};

// Re-evaluates the state and returns its new flag word.  src: reasoned name
extern "C" uint32_t BSSystemFile_DoTruncate(AnimState* state);

// Updates the state's flag word and maps the value to its result code.
// src: reasoned name
uint32_t BSResource_LooseFileAsyncStream_DoTruncate(AnimObject* self)
{
    uint32_t value = BSSystemFile_DoTruncate(&self->state);
    self->state.flags = (self->state.flags & 0x80000000) | value;

    switch (value)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 1;
    case 4:
        return 2;
    default:
        return 3;
    }
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoTruncate

// @f4 0x141b86920
namespace ns_BSResource_LooseFileAsyncStream_DoWait {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void BSResource_LooseFileAsyncBase_WaitOperation(void*);

void BSResource_LooseFileAsyncStream_DoWait(Object* apArg1)
{
    BSResource_LooseFileAsyncBase_WaitOperation(&apArg1->m48);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoWait

// @f4 0x141b86930
namespace ns_BSResource_LooseFileStream_DoWaitTags {
extern "C" bool BSSystemFileStreamer_QEnabled(void* self);
extern "C" void BSSystemFileStreamer_WaitOnSignalCount(void* self, uint32_t a, bool b, void* c);

extern "C" uint32_t BSResource_LooseFileStream_DoWaitTags(void* self, void* a, uint32_t b, void* c)
{
    if (BSSystemFileStreamer_QEnabled(self)) {
        BSSystemFileStreamer_WaitOnSignalCount(a, b, true, c);
        return 0;
    }
    return 8;
}
}   // namespace ns_BSResource_LooseFileStream_DoWaitTags

// @f4 0x141b86990
namespace ns_BSResource_LooseFileStream_DoWrite {
struct Stream
{
    uint8_t pad0[0x8];
    uint32_t maxSize;
    uint8_t padc[0x1c];
    uint32_t status;
    uint8_t pad2c[0x24];
    uint64_t offset;
    void* writer;
};

extern "C" uint32_t __cdecl BSSystemFile_DoWrite(uint32_t* status);
extern "C" uint32_t __cdecl BSResource_StreamBuffer_BSResource_LooseFileSBTraits_WriteAt(void* writer, const void* buffer, uint64_t bytes, uint64_t count, uint64_t* written);

uint32_t BSResource_LooseFileStream_DoWrite(Stream* a1, const void* a2, uint64_t a3, uint64_t* a4)
{
    uint32_t result;
    if (a1->writer != 0)
    {
        result = BSResource_StreamBuffer_BSResource_LooseFileSBTraits_WriteAt(a1->writer, a2, a1->offset, a3, a4);
    }
    else
    {
        uint32_t error = BSSystemFile_DoWrite(&a1->status);
        (&a1->status)[0] &= 0x80000000u;
        (&a1->status)[0] |= error;
        int32_t iState = (int32_t)(a1->status & 0x3FFFFFFFu);
        switch (iState)
        {
        case 0:
            result = 0;
            break;
        case 1:
            result = 3;
            break;
        case 2:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        default:
            result = 3;
            break;
        }
    }
    a1->offset += *a4;
    uint64_t currentOffset = a1->offset;
    uint32_t limit = a1->maxSize;
    if (currentOffset <= limit)
        return result;
    (&a1->maxSize)[0] = (uint32_t)currentOffset;
    return result;
}
}   // namespace ns_BSResource_LooseFileStream_DoWrite

// @f4 0x141b86a30
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Fill {
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSYSTEMFILE_ERROR_NONE = 0,
        BSSYSTEMFILE_ERROR_NOT_EXIST = 1,
        BSSYSTEMFILE_ERROR_INVALID_PATH = 2,
        BSSYSTEMFILE_ERROR_FILE_LOCKED = 4
    };

    // low 31 bits: the last error; the top bit is a separate flag
    unsigned int uiErrorAndFlag;

private:
    friend struct BSSystemFileReader;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const;
};

namespace BSResource
{
    enum ErrorCode
    {
        RESOURCE_ERROR_NONE = 0,
        RESOURCE_ERROR_NOT_FOUND = 1,
        RESOURCE_ERROR_INVALID_PATH = 2,
        RESOURCE_ERROR_FILE_ERROR = 3
    };

    namespace
    {
        struct LooseFileSBTraits
        {
            unsigned int uiStreamerID;
        };
    }

    template <class Traits>
    class StreamBuffer : public Traits
    {
    public:
        ErrorCode Fill(void*& apBuffer, unsigned __int64& auiAvailBytes);

        BSSystemFile& rStream;
        unsigned __int64 uiStartPosInStream;
        unsigned __int64 uiEndPosInStream;
        unsigned __int64 uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;
    };
}

// BSResource::`anonymous namespace'::LooseFileSBTraits::ReadAt
int BSResource_LooseFileSBTraits_ReadAt(BSResource::LooseFileSBTraits* apTraits, BSSystemFile& arStream, void* apBuffer, unsigned int auiBytes,
                  unsigned __int64 auiPos, unsigned __int64& auiRead);

struct BSSystemFileReader
{
    static BSSystemFile::ErrorCode Read(BSSystemFile& arFile, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead)
    {
        BSSystemFile::ErrorCode eResult = arFile.DoRead(apBuffer, auiBytes, auiRead);
        arFile.uiErrorAndFlag = (arFile.uiErrorAndFlag & 0x80000000) | eResult;
        return eResult;
    }
};

inline BSResource::ErrorCode ConvertSystemFileError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSYSTEMFILE_ERROR_NONE:
        return BSResource::RESOURCE_ERROR_NONE;
    case BSSystemFile::BSSYSTEMFILE_ERROR_NOT_EXIST:
        return BSResource::RESOURCE_ERROR_FILE_ERROR;
    case BSSystemFile::BSSYSTEMFILE_ERROR_INVALID_PATH:
        return BSResource::RESOURCE_ERROR_NOT_FOUND;
    case BSSystemFile::BSSYSTEMFILE_ERROR_FILE_LOCKED:
        return BSResource::RESOURCE_ERROR_INVALID_PATH;
    default:
        return BSResource::RESOURCE_ERROR_FILE_ERROR;
    }
}

// src: PC_PDB_2019 0x141b86a30
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::Fill(void*& apBuffer, unsigned __int64& auiAvailBytes)
{
    unsigned __int64 uimoved = 0;
    ErrorCode eResult = (ErrorCode)BSResource_LooseFileSBTraits_ReadAt(this, rStream, pBuffer, uiBufferSize, uiPosInStream, uimoved);
    if (eResult)
    {
        eResult = ConvertSystemFileError(BSSystemFileReader::Read(rStream, pBuffer, uiBufferSize, uimoved));
    }
    auiAvailBytes = (unsigned int)uimoved;
    apBuffer = pBuffer;
    if (uimoved)
    {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream = uiPosInStream + uimoved;
        uiEndPosInStream = uiPosInStream;
    }
    return eResult;
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Fill

// @f4 0x141b86b10
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush {
// src: PC_PDB_2019 0x141b86b10

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

namespace BSResource
{
namespace
{
class LooseFileSBTraits;
}
}

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4
    };

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    friend class BSResource::LooseFileSBTraits;

    ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID() : uiID(0xffffffff) {}
    ~ID();
    bool operator!=(const ID& arOther) const { return uiID != arOther.uiID; }

    unsigned int uiID;
};

BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 auiBytes,
                               unsigned __int64 auiPos, unsigned __int64& auiRead, unsigned int auiFlags, bool abWait,
                               BSEventFlag* apFlag);
}

namespace BSResource
{
enum ErrorCode
{
    RESOURCE_NONE = 0,
    RESOURCE_NOT_EXIST = 1,
    RESOURCE_INVALID_PATH = 2,
    RESOURCE_FILE_ERROR = 3,
    RESOURCE_INVALID_PARAM = 8
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);
    ErrorCode Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten);

    BSSystemFileStreamer::ID kStreamerID;   // 0x00
};

inline ErrorCode ConvertError(BSSystemFile::ErrorCode aeError)
{
    switch (aeError)
    {
    case BSSystemFile::BSSF_NONE:
        return RESOURCE_NONE;
    case BSSystemFile::BSSF_NOT_EXIST:
        return RESOURCE_FILE_ERROR;
    case BSSystemFile::BSSF_INVALID_PATH:
        return RESOURCE_NOT_EXIST;
    case BSSystemFile::BSSF_INVALID_TYPE:
        return RESOURCE_INVALID_PATH;
    default:
        return RESOURCE_FILE_ERROR;
    }
}

inline ErrorCode LooseFileSBTraits::Write(BSSystemFile& arStream, const void* apBuffer, unsigned __int64 auiBytes,
                                         unsigned __int64& auiWritten)
{
    BSSystemFile::ErrorCode eError = arStream.DoWrite(apBuffer, auiBytes, auiWritten);
    arStream.uiFlags &= 0x80000000;
    arStream.uiFlags |= eError;
    return ConvertError(eError);
}

template <class Traits>
class StreamBuffer : public Traits
{
public:
    ErrorCode Flush();

    BSSystemFile& rStream;                 // 0x08
    unsigned __int64 uiStartPosInStream;   // 0x10
    unsigned __int64 uiEndPosInStream;     // 0x18
    unsigned __int64 uiPosInStream;        // 0x20
    unsigned int uiBufferSize;             // 0x28
    void* pBuffer;                         // 0x30
    unsigned int uiFlags;                  // 0x38: 2 = the buffer holds data to write
};

// Writes the buffered bytes back to the stream.
template <>
ErrorCode StreamBuffer<LooseFileSBTraits>::Flush()
{
    ErrorCode eResult = RESOURCE_INVALID_PARAM;
    if (uiFlags & 2)
    {
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream)
        {
            unsigned __int64 uiwrite = 0;
            eResult = this->Write(rStream, pBuffer, uiPosInStream - uiStartPosInStream, uiwrite);
        }
        else
        {
            eResult = RESOURCE_NONE;
        }
    }
    return eResult;
}
}
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush

// @f4 0x141b86de0
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtRead {
namespace BSResource {
    namespace { struct LooseFileSBTraits; }
    template<class Traits> struct StreamBuffer;
}

class BSSystemFile {
public:
    enum ErrorCode { kOK };  // values guessed
    unsigned int uiFlags;
private:
    template<class Traits> friend struct BSResource::StreamBuffer;
    ErrorCode DoRead(void*, uint64_t, uint64_t&) const;
};

namespace BSSystemFileStreamer {
    struct ID { unsigned int uiID; };
}

namespace BSResource {
    enum ErrorCode { kOK, kError1, kError2, kError3 };  // value names guessed
    namespace {
        struct LooseFileSBTraits { BSSystemFileStreamer::ID streamID; };  // field name guessed
    }

    template<class Traits>
    struct StreamBuffer : Traits {
        BSSystemFile& rStream;
        uint64_t uiStartPosInStream;
        uint64_t uiEndPosInStream;
        uint64_t uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;

        ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition);
    };
}

BSResource::ErrorCode BSResource_LooseFileSBTraits_ReadAt(const BSSystemFileStreamer::ID&, BSSystemFile&, void*, uint64_t, uint64_t, uint64_t&);
BSResource::ErrorCode BSResource_LooseFileSBTraits_MovePosition(BSSystemFile&, int64_t, uint64_t&);

namespace BSResource {
// src: PC_PDB_2019 0x141b86de0
template<>
ErrorCode StreamBuffer<LooseFileSBTraits>::LockAtRead(void*& apBuffer, uint64_t& auiAvailBytes, uint64_t auiPosition)
{
    uiFlags |= 1;
    ErrorCode result = kOK;
    if (uiEndPosInStream == uiStartPosInStream || auiPosition < uiStartPosInStream || auiPosition >= uiEndPosInStream) {
        uint64_t aligned = auiPosition - auiPosition % uiBufferSize;
        if (aligned < uiStartPosInStream || aligned >= uiEndPosInStream) {
            uint64_t uimoved = 0;
            result = BSResource_LooseFileSBTraits_ReadAt(streamID, rStream, pBuffer, uiBufferSize, aligned, uimoved);
            if (result == kOK) {
                if (uimoved) {
                    uiStartPosInStream = aligned;
                    uiPosInStream = aligned + uimoved;
                    uiEndPosInStream = uiPosInStream;
                }
            } else {
                int64_t delta = aligned - uiPosInStream;
                if (delta) {
                    result = BSResource_LooseFileSBTraits_MovePosition(rStream, delta, uiPosInStream);
                    if (result != kOK)
                        return result;
                }
                BSSystemFile& file = rStream;
                BSSystemFile::ErrorCode error = file.DoRead(pBuffer, uiBufferSize, uimoved);
                file.uiFlags = (file.uiFlags & 0x80000000u) | error;
                switch (error) {
                case 0: result = kOK; break;
                case 1: result = kError3; break;
                case 2: result = kError1; break;
                case 4: result = kError2; break;
                default: result = kError3; break;
                }
                if (uimoved) {
                    uiStartPosInStream = uiPosInStream;
                    uiPosInStream += uimoved;
                    uiEndPosInStream = uiPosInStream;
                }
            }
        }
    }
    if (result == kOK) {
        if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition && auiPosition < uiEndPosInStream) {
            apBuffer = static_cast<char*>(pBuffer) + (auiPosition - uiStartPosInStream);
            auiAvailBytes = uiEndPosInStream - auiPosition;
        } else {
            auiAvailBytes = 0;
        }
    }
    return result;
}
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtRead

// @f4 0x141b86f80
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtWrite {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void *file;
};
enum BufferResult { Success, FileNotFound, InvalidPath, FileError };
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, FilePosition,
                         FilePosition &);
extern int BSSystemFile_DoSeek(BSSystemFile *, __int64, unsigned, FilePosition &);
extern int BSSystemFile_DoRead(BSSystemFile *, void *, FilePosition, FilePosition &);
struct BufferedFile {
  void *methods;
  BSSystemFile *file;
  FilePosition start, end, position;
  unsigned capacity;
  char *buffer;
  unsigned flags;
};
extern BufferResult BSResource_LooseFileSBTraits_ReadAt(BufferedFile *, BSSystemFile *, char *,
                                  unsigned, FilePosition, FilePosition &);
inline BufferResult recordStatus(BSSystemFile *file, int code) {
  file->state = (file->state & 0x80000000u) | code;
  BufferResult result;
  switch (code) {
  case 0:
    result = Success;
    break;
  case 2:
    result = FileNotFound;
    break;
  case 4:
    result = InvalidPath;
    break;
  case 1:
    result = FileError;
    break;
  default:
    result = FileError;
    break;
  }
  return result;
}
BufferResult BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtWrite(BufferedFile *stream, char *&data,
                           FilePosition &available, FilePosition requested) {
  BufferResult result = Success;
  stream->flags |= 1;
  if (requested < stream->start || stream->end <= requested) {
    if (stream->start < stream->position && stream->position <= stream->end) {
      FilePosition written = 0;
      BSSystemFile *file = stream->file;
      result = recordStatus(
          file, BSSystemFile_DoWrite(file, stream->buffer,
                              stream->position - stream->start, written));
    }
    if (result == Success) {
      if (requested != stream->end) {
        FilePosition within = requested % stream->capacity;
        FilePosition aligned = requested - within;
        __int64 distance = aligned - stream->position;
        if (distance) {
          BSSystemFile *file = stream->file;
          result = recordStatus(
              file, BSSystemFile_DoSeek(file, distance, 1, stream->position));
          if (result == Success && within) {
            FilePosition bytes = 0;
            result = BSResource_LooseFileSBTraits_ReadAt(stream, stream->file, stream->buffer,
                                   stream->capacity, stream->position, bytes);
            if (result != Success) {
              file = stream->file;
              result =
                  recordStatus(file, BSSystemFile_DoRead(file, stream->buffer,
                                                   stream->capacity, bytes));
              if (result == Success && bytes) {
                file = stream->file;
                result = recordStatus(
                    file, BSSystemFile_DoSeek(file, -static_cast<__int64>(bytes), 1,
                                        aligned));
              }
            }
          }
          stream->start = aligned;
          stream->end = aligned + stream->capacity;
          stream->position = requested;
        }
      } else {
        stream->start = stream->position;
        stream->end = stream->start + stream->capacity;
      }
    }
  }
  if (result == Success) {
    if (stream->start < stream->end && stream->start <= requested &&
        requested < stream->end) {
      data = stream->buffer + (requested - stream->start);
      available = stream->end - requested;
    } else
      available = 0;
  }
  return result;
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_LockAtWrite
