// Functions of bsresource/BSResourceLooseFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x141b83bb0
namespace ns_BSResource_LooseFileLocation_CreateStreamFromNames {
// src: PC_PDB_2019 0x141b83bb0

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

namespace BSResource {

enum ErrorCode {
    RC_OK = 0,
    RC_NOT_EXIST = 1
};

class Stream {
public:
    virtual ~Stream();
};

class Location {
public:
    virtual ~Location();

    bool bMounted;
};

class LooseFileLocation;

// The stream over one loose file.
class BSResource_LooseFileStream_ctor_BSResourceLooseFiles_ : public Stream {
public:
    BSResource_LooseFileStream_ctor_BSResourceLooseFiles_(const BSFixedString& arPrefix, const BSFixedString& arDirName, const BSFixedString& arFileName, uint32_t auiTotalSize, bool abWritable, Location* apLocation);

    char pad08[0x58];
};

class LooseFileLocation : public Location {
public:
    ErrorCode CreateStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<Stream>& apResult, Location*& arpLocation, bool abWritable);

protected:
    static bool FileExists(const char* apPath, uint32_t& auiSize);

public:
    BSFixedString Prefix;
    uint32_t uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

ErrorCode LooseFileLocation::CreateStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<Stream>& apResult, Location*& arpLocation, bool abWritable)
{
    uint32_t uitotalSize = 0;
    char path[260];
    const char* pPrefix = Prefix.QString();
    path[0] = '\0';
    if (pPrefix)
        strcat_s(path, sizeof(path), pPrefix);
    if (apDirName)
        strcat_s(path, sizeof(path), apDirName);
    if (apFileName)
        strcat_s(path, sizeof(path), apFileName);
    ErrorCode eResult = RC_NOT_EXIST;
    if (abWritable || FileExists(path, uitotalSize)) {
        MemoryContextScope context(9);
        Stream* pStream = new (MemoryManager::GetSingleton().Allocate(sizeof(BSResource_LooseFileStream_ctor_BSResourceLooseFiles_), 0, false))
            BSResource_LooseFileStream_ctor_BSResourceLooseFiles_(BSFixedString(Prefix), BSFixedString(apDirName), BSFixedString(apFileName), uitotalSize, abWritable, this);
        apResult = pStream;
        arpLocation = this;
        eResult = RC_OK;
    }
    return eResult;
}

}
}   // namespace ns_BSResource_LooseFileLocation_CreateStreamFromNames

// @f4 0x141b83dd0
namespace ns_BSResource_LooseFileLocation_CreateAsyncStreamFromNames {
// src: PC_PDB_2019 0x141b83dd0

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

namespace BSResource {

enum ErrorCode {
    RC_OK = 0,
    RC_NOT_EXIST = 1,
    RC_UNSUPPORTED = 8
};

class Stream {
public:
    virtual ~Stream();
};

class AsyncStream {
public:
    virtual ~AsyncStream();
};

class Location {
public:
    virtual ~Location();

    bool bMounted;
};

class LooseFileLocation;

// The asynchronous stream over one loose file.
class BSResource_LooseFileAsyncStream_ctor_ : public AsyncStream {
public:
    BSResource_LooseFileAsyncStream_ctor_(const BSFixedString& arPrefix, const BSFixedString& arDirName, const BSFixedString& arFileName, uint32_t auiTotalSize, bool abWritable, Location* apLocation);

    char pad08[0xb8];
};

class LooseFileLocation : public Location {
public:
    ErrorCode CreateAsyncStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<AsyncStream>& arspResult, Location*& arpLocation, bool abWritable);

protected:
    static bool FileExists(const char* apPath, uint32_t& auiSize);

public:
    BSFixedString Prefix;
    uint32_t uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

ErrorCode LooseFileLocation::CreateAsyncStreamFromNames(const char* apDirName, const char* apFileName, BSTSmartPointer<AsyncStream>& arspResult, Location*& arpLocation, bool abWritable)
{
    ErrorCode eResult = RC_UNSUPPORTED;
    if (bAsyncSupported) {
        uint32_t uitotalSize = 0;
        char path[260];
        const char* pPrefix = Prefix.QString();
        path[0] = '\0';
        if (pPrefix)
            strcat_s(path, sizeof(path), pPrefix);
        if (apDirName)
            strcat_s(path, sizeof(path), apDirName);
        if (apFileName)
            strcat_s(path, sizeof(path), apFileName);
        bool bexists = true;
        if (!abWritable)
            bexists = FileExists(path, uitotalSize);
        if (bexists != true) {
            if (!bexists)
                eResult = RC_NOT_EXIST;
        } else {
            MemoryContextScope context(9);
            AsyncStream* pStream = new (MemoryManager::GetSingleton().Allocate(sizeof(BSResource_LooseFileAsyncStream_ctor_), 0, false))
                BSResource_LooseFileAsyncStream_ctor_(BSFixedString(Prefix), BSFixedString(apDirName), BSFixedString(apFileName), uitotalSize, abWritable, this);
            arspResult = pStream;
            arpLocation = this;
            eResult = RC_OK;
        }
    }
    return eResult;
}

}
}   // namespace ns_BSResource_LooseFileLocation_CreateAsyncStreamFromNames

// @f4 0x141b84690
namespace ns_BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser {
struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};
typedef _FILETIME FILETIME;

namespace BSResource {

enum ErrorCode : int
{
    EC_NONE = 0,
    EC_NOT_EXIST = 1,
    EC_INVALID_PATH = 2,
    EC_FILE_ERROR = 3,
    EC_INVALID_TYPE = 4,
    EC_MEMORY_ERROR = 5,
    EC_BUSY = 6,
    EC_INVALID_PARAM = 7,
    EC_UNSUPPORTED = 8
};

struct Info
{
    FILETIME ModifyTime;
    FILETIME CreateTime;
    unsigned __int64 uiFileSize;
};

struct Location
{
    virtual ~Location();
    bool bMounted;
};

struct LocationTraverser
{
    virtual ~LocationTraverser();
    virtual void ProcessName(const char* apPath, Location& arLocation);
};

struct TranslatedPath
{
    char Buffer[0x104];
    const char* pFileName;
    const char* pEnd;
};

struct LooseFileLocation : Location
{
    virtual ErrorCode DoGetInfo(const char* apPath, Info& arResult, LocationTraverser* apTraverser);
    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

}

struct BSSystemFile
{
    enum ErrorCode : int
    {
        EC_NONE = 0,
        EC_INVALID_FILE = 1,
        EC_NOT_EXIST = 2,
        EC_ALREADY_EXISTS = 3,
        EC_INVALID_PATH = 4,
        EC_NO_PERMISSION = 5,
        EC_FAILED = 6
    };

    struct Info
    {
        FILETIME AccessTime;
        FILETIME ModifyTime;
        FILETIME CreateTime;
        unsigned __int64 uiFileSize;
    };

    enum AccessMode { AM_RDONLY, AM_RDWR, AM_WRONLY };
    enum OpenMode { OM_NONE, OM_APPEND, OM_CREAT, OM_TRUNC, OM_EXCL };
    BSSystemFile(const char* path, AccessMode accessMode, OpenMode openMode,
                 bool allowAsync, unsigned __int64 initialSizeHint, bool allowNoSystemCache);
    ~BSSystemFile();
    unsigned int uiFlags;
    void* hFile;
};

extern "C" BSSystemFile::ErrorCode BSSystemFile_DoGetInfo(BSSystemFile* apFile, BSSystemFile::Info* apInfo);
extern "C" void BSResource_TranslatedPath_TranslatePath(const char* apPath, char* apBuffer, const char** appFileName,
                              const char** appEnd);

static inline unsigned int ToResourceError(int aeError)
{
    switch (aeError)
    {
    case BSSystemFile::EC_NONE:
        return BSResource::EC_NONE;
    case BSSystemFile::EC_INVALID_FILE:
        return BSResource::EC_FILE_ERROR;
    case BSSystemFile::EC_NOT_EXIST:
        return BSResource::EC_NOT_EXIST;
    case BSSystemFile::EC_INVALID_PATH:
        return BSResource::EC_INVALID_PATH;
    default:
        return BSResource::EC_FILE_ERROR;
    }
}

BSResource::ErrorCode BSResource::LooseFileLocation::DoGetInfo(
    const char* apPath, BSResource::Info& arResult, BSResource::LocationTraverser* apTraverser)
{
    BSResource::ErrorCode resultCode;

    BSSystemFile::Info info;
    BSResource::TranslatedPath path;
    int status;

    resultCode = EC_NOT_EXIST;
    path.pFileName = apPath;
    path.pEnd = apPath;
    const char* prefix = Prefix.QString();
    strcpy_s(path.Buffer, sizeof(path.Buffer), prefix);
    BSResource_TranslatedPath_TranslatePath(apPath, path.Buffer + Prefix.QLength(), &path.pFileName, &path.pEnd);
    BSSystemFile file(path.Buffer, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, false, 0, false);

    if ((file.uiFlags & 0x3fffffffu) == 0)
    {
        status = BSSystemFile_DoGetInfo(&file, &info);
        file.uiFlags = status | (file.uiFlags & 0x80000000u);
        resultCode = static_cast<BSResource::ErrorCode>(ToResourceError(status));
    }
    if (resultCode == EC_NONE)
    {
        arResult.ModifyTime = info.ModifyTime;
        arResult.CreateTime = info.CreateTime;
        arResult.uiFileSize = info.uiFileSize;
        if (apTraverser != nullptr)
            apTraverser->ProcessName(apPath, *this);
    }

    return resultCode;
}
}   // namespace ns_BSResource_LooseFileLocation_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser

// @f4 0x141b85410
namespace ns_BSResource_LooseFileStream_ctor_BSResourceLooseFiles {
// Source: disassembly of 0x141b85410 (and the sibling constructors 0x141b85350, 0x141b85510) + PDB class layouts
// (LooseFileStream, LooseFileStreamBase, Stream, StreamBase, BSSystemFile, BSSystemFileStreamer::ID) and PDB function
// facts (parameter names); callee names from the symbol map.

// src: Windows SDK _FILETIME (two 32-bit halves)
struct _FILETIME {
    unsigned long dwLowDateTime;    // 0x0
    unsigned long dwHighDateTime;   // 0x4
};

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet); methods by
// their symbol-map names
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 BSSystemFile (16 bytes)
class BSSystemFile {
public:
    BSSystemFile();
    ~BSSystemFile();

    uint32_t uiFlags;   // 0x0
    void* hFile;        // 0x8
};

namespace BSSystemFileStreamer {
// src: PC_PDB_2019 BSSystemFileStreamer::ID (4 bytes)
struct ID {
    // src: reasoned (a new ID is invalid)
    ID() : uiID(0xFFFFFFFF) {}

    uint32_t uiID;   // 0x0
};
}

namespace BSResource {
class Location;

// src: PC_PDB_2019 BSResource::StreamBase (16 bytes, vtable)
class StreamBase {
public:
    // src: reasoned (size and the writable flag)
    StreamBase(unsigned int auiTotalSize, bool abWritable) : uiTotalSize(auiTotalSize), uiFlags(abWritable ? 1 : 0) {}
    virtual ~StreamBase();

    unsigned int uiTotalSize;   // 0x08
    unsigned int uiFlags;       // 0x0c
};

// src: PC_PDB_2019 BSResource::Stream (16 bytes, base StreamBase)
class Stream : public StreamBase {
public:
    Stream(unsigned int auiTotalSize, bool abWritable) : StreamBase(auiTotalSize, abWritable) {}   // src: reasoned
};

namespace {
struct LooseFileSBTraits;   // src: PC_PDB_2019 type name of pBuffer
template <class Traits>
class StreamBuffer;

// src: PC_PDB_2019 BSResource::(anonymous)::LooseFileStreamBase (48 bytes); body as 0x141b85510
class LooseFileStreamBase {
public:
    LooseFileStreamBase(const BSFixedString& aPrefix, const BSFixedString& aDirName, const BSFixedString& aFileName)
        : Prefix(aPrefix), DirName(aDirName), FileName(aFileName)
    {
    }

    BSFixedString Prefix;               // 0x00
    BSFixedString DirName;              // 0x08
    BSFixedString FileName;             // 0x10
    BSSystemFile File;                  // 0x18
    BSSystemFileStreamer::ID PathID;    // 0x28
};

// src: PC_PDB_2019 BSResource::(anonymous)::LooseFileStream (96 bytes: LooseFileStreamBase at 0x10, Stream at 0)
class LooseFileStream : public LooseFileStreamBase, public Stream {
public:
    LooseFileStream(const BSFixedString& aPrefix, const BSFixedString& aDirName, const BSFixedString& aFileName,
                    unsigned int auiTotalSize, bool abWritable, Location* apLocation);

    _FILETIME ModifyTime;                       // 0x40
    Location* pLocation;                        // 0x48
    uint64_t uiFilePos;                         // 0x50
    StreamBuffer<LooseFileSBTraits>* pBuffer;   // 0x58
};

// src: PC_PDB_2019 0x141b85410 (params aPrefix, aDirName, aFileName, auiTotalSize, abWritable, apLocation)
LooseFileStream::LooseFileStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
                                 const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable,
                                 Location* apLocation)
    : LooseFileStreamBase(aPrefix, aDirName, aFileName), Stream(auiTotalSize, abWritable), pLocation(apLocation),
      uiFilePos(0), pBuffer(0)
{
    memset(&ModifyTime, 0, sizeof(ModifyTime));   // Q14: zeroed in the body after pLocation (stores keep the game's order)
}

}
}
}   // namespace ns_BSResource_LooseFileStream_ctor_BSResourceLooseFiles

// @f4 0x141b85830
namespace ns_BSResource_LooseFileStream_dtor {
struct BSFixedString
{
    ~BSFixedString();
    const char* data;
};

class BSSystemFile
{
public:
    BSSystemFile();
    BSSystemFile& operator=(BSSystemFile&& aRhs);
    ~BSSystemFile();

    uint64_t uiFlags;
    void* pHandle;
};

namespace BSSystemFileStreamer
{
    struct ID
    {
        ~ID();
        uint64_t uiValue;
    };
}

namespace BSResource
{
    class StreamBase
    {
    public:
        virtual ~StreamBase() {}

        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    class Stream : public StreamBase
    {
    };

    namespace
    {
        struct LooseFileStreamBase
        {
            ~LooseFileStreamBase()
            {
                kFile = BSSystemFile();
            }

            BSFixedString kPrefix;
            BSFixedString kDirName;
            BSFixedString kFileName;
            BSSystemFile kFile;
            BSSystemFileStreamer::ID kStreamID;
        };

        class LooseFileStream : public LooseFileStreamBase, public Stream
        {
        public:
            virtual ~LooseFileStream();
            void DestroyBuffer();
        };

        // src: PC_PDB_2019 0x141b85830
        LooseFileStream::~LooseFileStream()
        {
            DestroyBuffer();
        }
    }
}
}   // namespace ns_BSResource_LooseFileStream_dtor

// @f4 0x141b858b0
namespace ns_BSResource_LooseFileStreamBase_dtor {
// src: PC_PDB_2019 0x141b858b0
// BSResource::(anonymous namespace)::LooseFileStreamBase::~LooseFileStreamBase() (BSResource/BSResourceLooseFiles.cpp):
// closes the file by moving an empty BSSystemFile into it, then destroys the members.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    BSSystemFile();
    ~BSSystemFile();
    BSSystemFile& operator=(BSSystemFile&& arFile);

    uint32_t uiError;      // +00
    uint32_t uiMode;       // +04
    void* hFile;           // +08
};

namespace BSSystemFileStreamer
{
    // src: PC_PDB_2019 (BSSystemFileStreamer::ID)
    struct ID
    {
        ~ID();
        uint8_t ucID;
    };
}

namespace BSResource
{
    namespace
    {
        // src: PC_PDB_2019 (BSResource::LooseFileStreamBase)
        class LooseFileStreamBase
        {
        public:
            ~LooseFileStreamBase();

            BSFixedString strPrefix;            // +00
            BSFixedString strDirName;           // +08
            BSFixedString strFileName;          // +10
            BSSystemFile File;                  // +18
            BSSystemFileStreamer::ID PathID;    // +28
        };

        LooseFileStreamBase::~LooseFileStreamBase()
        {
            File = BSSystemFile();
        }
    }
}
}   // namespace ns_BSResource_LooseFileStreamBase_dtor

// @f4 0x141b85bb0
namespace ns_BSResource_LooseFileStream_CreateBuffer {
extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's current memory context

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

    unsigned int uiPreviousContext;
};

enum
{
    MEMORY_CONTEXT_FILES = 0xb,
};

namespace BSSystemFileStreamer
{
    // src: PC_PDB_2019 (BSSystemFileStreamer::ID: a streamer file id, -1 when none)
    struct ID
    {
        ID() : uiID(0xffffffff) {}
        ID(const ID& arID) : uiID(arID.uiID) {}
        ~ID();
        // Returns a copy (the copy is made and destroyed after the store).
        ID operator=(const ID& arID)
        {
            uiID = arID.uiID;
            return *this;
        }

        unsigned int uiID;
    };
}

namespace BSResource
{
    namespace ReadBuffer
    {
        void* Allocate(unsigned __int64 auiSize);
    }

    // src: PC_PDB_2019 (the file whose size the stream reads)
    class LooseFile
    {
    public:
        virtual void Unknown00();
        virtual void Unknown08();
        virtual void Unknown10();
        virtual void Unknown18();
        virtual void Unknown20();
        virtual void Unknown28();
        virtual void Unknown30();
        virtual void Unknown38();
        virtual void Unknown40();
        virtual void Unknown48();
        virtual unsigned int GetSize();   // slot 10
    };

    namespace
    {
        class LooseFileStream;

        // src: PC_PDB_2019 (the read buffer of a loose file stream; its data follows it)
        struct Buffer
        {
            Buffer(LooseFileStream& arStream, unsigned int auiSize, unsigned int auiFlags);

            BSSystemFileStreamer::ID kID;   // 0x00
            void* pOwner;                   // 0x08
            void* pData10;                  // 0x10
            void* pData18;                  // 0x18
            void* pData20;                  // 0x20
            unsigned int uiSize;            // 0x28
            char* pData;                    // 0x30
            unsigned int uiMode;            // 0x38
        };

        // src: PC_PDB_2019 (LooseFileStream)
        class LooseFileStream
        {
        public:
            static void CreateBuffer(LooseFileStream& arStream);

            char cData00[0x08];
            unsigned int uiSize;                 // 0x08
            unsigned int uiFlags;                // 0x0c
            char cData10[0x28 - 0x10];
            char cOwner[0x38 - 0x28];            // 0x28
            BSSystemFileStreamer::ID kFileID;    // 0x38
            char cData3C[0x48 - 0x3c];
            LooseFile* pFile;                    // 0x48
            char cData50[0x58 - 0x50];
            Buffer* pBuffer;                     // 0x58
        };

        inline Buffer::Buffer(LooseFileStream& arStream, unsigned int auiSize, unsigned int auiFlags)
            : pOwner(arStream.cOwner), pData10(0), pData18(0), pData20(0), uiSize(auiSize),
              pData(reinterpret_cast<char*>(this) + sizeof(Buffer)), uiMode((static_cast<unsigned char>(auiFlags) & 1) * 2)
        {
        }

        // Allocates the stream's buffer: from the read buffers when the stream may use them, otherwise from the heap
        // with room for the whole file.
        // src: PC_PDB_2019 0x141b85bb0
        void LooseFileStream::CreateBuffer(LooseFileStream& arStream)
        {
            ScopedMemoryContext kContext(MEMORY_CONTEXT_FILES);
            unsigned int uiBufferSize;
            void* pMemory = 0;
            if (arStream.uiFlags & 4)
            {
                uiBufferSize = arStream.uiSize;
                pMemory = ReadBuffer::Allocate(uiBufferSize + 0x40);
            }
            if (!pMemory)
            {
                ScopedMemoryContext kHeapContext(MEMORY_CONTEXT_FILES);
                uiBufferSize = arStream.pFile->GetSize();
                const unsigned __int64 uiAllocSize = uiBufferSize + sizeof(Buffer);   // Q14: 64-bit size local, as the game keeps it
                pMemory = MemoryManager::Instance().Allocate(uiAllocSize, 0, false);
            }
            arStream.pBuffer = static_cast<Buffer*>(pMemory);
            if (pMemory)
                new (pMemory) Buffer(arStream, uiBufferSize, arStream.uiFlags);
            arStream.pBuffer->kID = arStream.kFileID;
        }
    }
}
}   // namespace ns_BSResource_LooseFileStream_CreateBuffer

// @f4 0x141b87280
namespace ns_BSResource_LooseFileStreamBase_OpenFile {
// src: PC_PDB_2019 0x141b87280

class BSFixedString {
public:
    const char* QString() const;
    const char* data;
};

class BSSystemFile {
public:
    enum AccessMode {
        ACCESS_READ = 0,
        ACCESS_WRITE = 1
    };

    enum OpenMode {
        OPEN_EXISTING = 0,
        CREATE_ALWAYS = 1
    };

    enum ErrorCode {
        ERROR_NONE = 0
    };

    BSSystemFile(const char* apName, AccessMode aeAccess, OpenMode aeOpen, bool abAsync, unsigned __int64 auiSize, bool abStreamed) throw();
    ~BSSystemFile() throw();
    BSSystemFile& operator=(BSSystemFile&& arOther) throw();

    uint32_t error : 30;
    uint32_t flags : 2;
    uint32_t pad04;
    void* handle;
};

namespace BSSystemFileStreamer {
struct ID {
    ID() : id(-1) {}
    ~ID() throw();
    ID operator=(const ID& rhs) {
        id = rhs.id;
        return *this;
    }

    int32_t id;
};

bool QEnabled();
void GetIDForPath(ID& arID, const char* apPath);
} // namespace BSSystemFileStreamer

namespace BSResource {
namespace {

class LooseFileStreamBase {
public:
    BSSystemFile::ErrorCode OpenFile(bool abWriteable, bool abAsync);

    BSFixedString prefix;
    BSFixedString dirName;
    BSFixedString fileName;
    BSSystemFile file;
    BSSystemFileStreamer::ID streamerId;
};

BSSystemFile::ErrorCode LooseFileStreamBase::OpenFile(bool abWriteable, bool abAsync)
{
    const char* fileStr = fileName.QString();
    const char* dirStr = dirName.QString();
    const char* prefixStr = prefix.QString();

    char path[259];
    path[0] = '\0';
    if (prefixStr) {
        strcat_s(path, prefixStr);
    }
    if (dirStr) {
        strcat_s(path, dirStr);
    }
    if (fileStr) {
        strcat_s(path, fileStr);
    }

    if (abWriteable) {
        file = BSSystemFile(path, BSSystemFile::ACCESS_WRITE, BSSystemFile::CREATE_ALWAYS, abAsync, 0, false);
        streamerId = BSSystemFileStreamer::ID();
    } else {
        bool streamerEnabled = BSSystemFileStreamer::QEnabled();
        file = BSSystemFile(path, BSSystemFile::ACCESS_READ, BSSystemFile::OPEN_EXISTING, streamerEnabled | abAsync, 0, streamerEnabled);
        if (file.error == 0) {
            BSSystemFileStreamer::GetIDForPath(streamerId, path);
        }
    }

    return static_cast<BSSystemFile::ErrorCode>(file.error);
}

} // namespace
} // namespace BSResource
}   // namespace ns_BSResource_LooseFileStreamBase_OpenFile

// @f4 0x141b877f0
namespace ns_BSResource_LooseFileSBTraits_ReadAt {
// src: PC_PDB_2019 0x141b877f0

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
    RESOURCE_FILE_ERROR = 3
};

namespace
{
// The stream behaviour of loose files: read through the file streamer when the file has one.
class LooseFileSBTraits
{
public:
    ErrorCode ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                     unsigned __int64& auiRead);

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

// src: PC_PDB_2019 0x141b877f0
ErrorCode LooseFileSBTraits::ReadAt(BSSystemFile& arStream, void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                                    unsigned __int64& auiRead)
{
    BSSystemFile::ErrorCode eError =
        kStreamerID != BSSystemFileStreamer::ID()
            ? BSSystemFileStreamer::ReadAt(&arStream, kStreamerID, apBuffer, auiBytes, auiPos, auiRead, 0, true, 0)
            : BSSystemFile::BSSF_NOT_EXIST;
    if (eError != BSSystemFile::BSSF_NONE)
    {
        eError = arStream.DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
        arStream.uiFlags &= 0x80000000;
        arStream.uiFlags |= eError;
    }
    return ConvertError(eError);
}
}
}
}   // namespace ns_BSResource_LooseFileSBTraits_ReadAt
