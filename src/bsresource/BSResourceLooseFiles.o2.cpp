// Functions of bsresource/BSResourceLooseFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b85140
namespace ns_BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncChild {
// src: PC_PDB_2019 0x141b85140 (LooseFileAsyncChild copy constructor in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

// src: PC_PDB_2019 (BSSystemFileAsyncFunctor)
class BSSystemFileAsyncFunctor
{
public:
    // The request the functor carries.
    struct Request
    {
        void* pBuffer;              // 0x00
        unsigned __int64 uiBytes;   // 0x08
        unsigned __int64 uiOffset;  // 0x10
        const void* pFile;          // 0x18
    };

    BSSystemFileAsyncFunctor() : uiState(0), kRequest() {}
    virtual ~BSSystemFileAsyncFunctor();
    virtual void Execute() = 0;

    volatile unsigned int uiState;     // 0x08
    unsigned int uiRequestingThread;   // 0x0c
    Request kRequest;                  // 0x10
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSTAtomicValue<unsigned int>)
struct AtomicUInt
{
    ~AtomicUInt() {}
    AtomicUInt() : uiValue(0) {}

    volatile unsigned int uiValue;
};

// src: PC_PDB_2019 (BSSystemFileStreamer::AsyncParams)
struct AsyncParams
{
    AsyncParams() : pEventFlag(0), uiRead(0), uiPriority(0), uiSignalsToWait(0), bCache(false) {}

    BSEventFlag* pEventFlag;           // 0x00
    unsigned __int64 uiRead;           // 0x08
    AtomicUInt kSignal;                // 0x10
    unsigned int uiPriority;           // 0x14
    unsigned int uiSignalsToWait;      // 0x18
    bool bCache;                       // 0x1c
};

// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID(const ID& arRhs) : uiID(arRhs.uiID) {}
    ~ID();

    unsigned int uiID;
};
}

namespace BSResource
{
// src: PC_PDB_2019 (BSResource::StreamBase): the top bits of the flags count references
class StreamBase
{
public:
    StreamBase(const StreamBase& arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & 1) {}
    virtual ~StreamBase();

    void IncRef()
    {
        unsigned int uiOld = uiFlags;
        unsigned int uiExpected;
        do
        {
            uiExpected = uiOld;
            uiOld = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiExpected + 0x1000, uiExpected);
        } while (uiOld != uiExpected);
    }

    unsigned int uiTotalSize;   // 0x08
    unsigned int uiFlags;       // 0x0c
};

// src: PC_PDB_2019 (BSResource::AsyncStream)
class AsyncStream : public StreamBase
{
public:
    struct PacketAlignedBuffer;

    AsyncStream(const AsyncStream& arRhs) : StreamBase(arRhs), uiMinPacketSize(arRhs.uiMinPacketSize) {}
    virtual ~AsyncStream();

    unsigned int uiMinPacketSize;   // 0x10
};

namespace
{
// The asynchronous reads of a loose file.
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        FunctorType() : uiTransferred(0) {}
        virtual void Execute();

        unsigned __int64 uiTransferred;   // 0x30
    };

    // A new reader of the same file: shares only the path id.
    explicit LooseFileAsyncBase(const LooseFileAsyncBase* apOther)
        : PathID(apOther->PathID), pCurrentBuffer(0), bUseStreamer(false)
    {
    }

    FunctorType Functor;                                  // 0x00
    BSSystemFileStreamer::AsyncParams Params;             // 0x38
    BSSystemFileStreamer::ID PathID;                      // 0x58
    AsyncStream::PacketAlignedBuffer* pCurrentBuffer;     // 0x60
    bool bUseStreamer;                                    // 0x68
};

// A second reader of an open asynchronous loose-file stream; keeps the stream it came from alive.
class LooseFileAsyncChild : public LooseFileAsyncBase, public AsyncStream
{
public:
    LooseFileAsyncChild(const LooseFileAsyncChild& arRhs);
    virtual ~LooseFileAsyncChild();

    AsyncStream* pParent;   // 0x88
};

LooseFileAsyncChild::LooseFileAsyncChild(const LooseFileAsyncChild& arRhs)
    : LooseFileAsyncBase(&arRhs), AsyncStream(arRhs), pParent(arRhs.pParent)
{
    if (arRhs.pParent)
        arRhs.pParent->IncRef();
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncChild

// @f4 0x141b85220
namespace ns_BSResource_LooseFileAsyncStream_ctor {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source);

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019, symbol map
class BSSystemFile
{
public:
    BSSystemFile();

private:
    HANDLE fileHandle;
    void* fileState;
};

// src: RTTI, base and loose-file completion dispatch tables
struct AsyncFunctorDispatch;
extern "C" const AsyncFunctorDispatch BSSystemFileAsyncFunctor_vftable;
extern "C" const AsyncFunctorDispatch BSResource_LooseFileAsyncBase_FunctorType_vftable;

// src: RTTI
class BSSystemFileAsyncFunctor
{
public:
    void InitializeCompletion()
    {
        completionDispatch = &BSSystemFileAsyncFunctor_vftable;
        result = 0;
        memset(&overlapped, 0, sizeof(overlapped));
        completionEvent = 0;
    }

protected:
    const AsyncFunctorDispatch* completionDispatch;

private:
    volatile unsigned int result; // src: reasoned from asynchronous completion and waiting
    OVERLAPPED overlapped;
    HANDLE completionEvent;
};

namespace BSResource
{
// src: PC_PDB_2019, class layout
class Location
{
public:
    virtual ~Location();
    virtual void Mount();
    virtual void Unmount();
    virtual void CreateStream();
    virtual void CreateAsyncStream();
    virtual void TraversePrefix();
    virtual void GetInfo();
    virtual void GetName();
    virtual void GetNameForFile();
    virtual void DeleteFile();
    virtual void RenameFile();
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;

private:
    bool bMounted;
};

// src: RTTI, async stream and loose-file stream dispatch tables
struct StreamDispatch;
extern "C" const StreamDispatch BSResource_AsyncStream_vftable;
extern "C" const StreamDispatch BSResource_LooseFileAsyncStream_vftable;

// src: RTTI and stream size and access fields
class AsyncStream
{
protected:
    void Initialize(bool writable, Location* location)
    {
        flags = writable ? 1u : 0u;
        dispatch = &BSResource_AsyncStream_vftable;
        minimumAsyncPacketSize = location->DoGetMinimumAsyncPacketSize();
    }

    const StreamDispatch* dispatch;
    unsigned int totalSize;
    unsigned int flags;
    unsigned int minimumAsyncPacketSize;
};

namespace
{
// src: RTTI
struct LooseFileStreamBase
{
    LooseFileStreamBase(const BSFixedString& prefix, const BSFixedString& directory, const BSFixedString& filename)
        : prefix(prefix), directory(directory), filename(filename), file(), fileIndex(-1)
    {}

    BSFixedString prefix;
    BSFixedString directory;
    BSFixedString filename;
    BSSystemFile file;
    int fileIndex;
};

// src: RTTI
struct LooseFileAsyncBase
{
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        void Initialize()
        {
            InitializeCompletion();
            completionDispatch = &BSResource_LooseFileAsyncBase_FunctorType_vftable;
        }
    };

#pragma pack(push, 4)
    struct TransferProgress
    {
        uint64_t transferredBytes;
    };
#pragma pack(pop)

    void InitializeRequests(const int& fileIndex)
    {
        pendingRequest = 0;
        requestBuffer = 0;
        requestSize = 0;
        progress.transferredBytes = 0;
        pending = false;
        requestFileIndex = fileIndex;
    }

    FunctorType completionFunctor;
    void* pendingRequest;
    void* requestBuffer;
    unsigned int requestSize;
    TransferProgress progress;
    bool pending;
    int requestFileIndex;
    struct RequestCancellation
    {
        void Reset()
        {
            context = 0;
            requested = false;
        }

        void* context;
        bool requested;
    };

    RequestCancellation cancellation;
};

class LooseFileAsyncStream : public AsyncStream, private LooseFileStreamBase, private LooseFileAsyncBase
{
public:
    LooseFileAsyncStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
        const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable, Location* apLocation);

private:
    unsigned int streamOffset;
};

// src: PC_PDB_2019 0x141b85220
LooseFileAsyncStream::LooseFileAsyncStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
    const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable, Location* apLocation)
    : LooseFileStreamBase(aPrefix, aDirName, aFileName)
{
    completionFunctor.Initialize();
    InitializeRequests(fileIndex);
    const unsigned int size = auiTotalSize;
    cancellation.Reset();
    totalSize = size;
    Initialize(abWritable, apLocation);
    streamOffset = 0;
    dispatch = &BSResource_LooseFileAsyncStream_vftable;
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncStream_ctor

// @f4 0x141b85350
namespace ns_BSResource_LooseFileStream_ctor_BSResource_LooseFileStream {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs) throw();
    ~BSFixedString();
    void* pData;
};

class BSSystemFile
{
public:
    BSSystemFile() throw();
    ~BSSystemFile();
    uint64_t hFile;
    uint32_t uiFlags;
};

namespace BSResource
{
    class Location;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual int DoClone(StreamBase*& arOut) const = 0;
        StreamBase(const StreamBase& arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & 1) {}
        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    namespace
    {
        // The file's identity: its names and the open handle.
        struct LooseFileData
        {
            LooseFileData(const LooseFileData& arRhs) : Prefix(arRhs.Prefix), Name(arRhs.Name), Extension(arRhs.Extension), uiOffset(arRhs.uiOffset) {}
            BSFixedString Prefix;
            BSFixedString Name;
            BSFixedString Extension;
            BSSystemFile File;
            uint32_t uiOffset;
        };

        class LooseFileStream : public LooseFileData, public StreamBase
        {
        public:
            LooseFileStream(const LooseFileStream& arRhs);
            virtual ~LooseFileStream();
            virtual int DoClone(StreamBase*& arOut) const;

            uint64_t uiStart;
            uint64_t uiSize;
            void* pBuffer;
            uint64_t uiPos;
        };

// src: PC_PDB_2019 0x141b85350
        LooseFileStream::LooseFileStream(const LooseFileStream& arRhs) : LooseFileData(arRhs), StreamBase(arRhs), uiStart(arRhs.uiStart), uiSize(arRhs.uiSize), pBuffer(0), uiPos(0) {}
    }
}
}   // namespace ns_BSResource_LooseFileStream_ctor_BSResource_LooseFileStream

// @f4 0x141b854c0
namespace ns_BSResource_LooseFileStreamBase_ctor_BSResource_LooseFileStreamBase {
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);
extern "C" void BSSystemFile_ctor_void(void* dst);

struct Cls {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" Cls* BSResource_LooseFileStreamBase_ctor_BSResource_LooseFileStreamBase(Cls* self, Cls* other)
{
    uint8_t* d = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(other);
    BSFixedString_ctor_BSFixedString(d, s);
    BSFixedString_ctor_BSFixedString(d + 8, s + 8);
    BSFixedString_ctor_BSFixedString(d + 0x10, s + 0x10);
    BSSystemFile_ctor_void(d + 0x18);
    self->unk28 = other->unk28;
    return self;
}
}   // namespace ns_BSResource_LooseFileStreamBase_ctor_BSResource_LooseFileStreamBase

// @f4 0x141b85510
namespace ns_BSResource_LooseFileStreamBase_ctor_BSFixedString_BSFixedString_BSFixedString {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* src);
extern "C" void BSSystemFile_ctor_void(void* self);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" Cls* BSResource_LooseFileStreamBase_ctor_BSFixedString_BSFixedString_BSFixedString(Cls* self, void* a2, void* a3, void* a4)
{
    BSFixedString_ctor_BSFixedString(self, a2);
    BSFixedString_ctor_BSFixedString(&self->unk08, a3);
    BSFixedString_ctor_BSFixedString(&self->unk10, a4);
    BSSystemFile_ctor_void(&self->unk18);
    self->unk28 = 0xFFFFFFFFU;
    return self;
}
}   // namespace ns_BSResource_LooseFileStreamBase_ctor_BSFixedString_BSFixedString_BSFixedString

// @f4 0x141b85570
namespace ns_BSResource_TranslatedPath_ctor_BSFixedString_char {
struct PathString;

struct LooseFileInfo {
    char path[0x104];
    uint32_t field104;
    void* firstSlot;
    void* secondSlot;
};

const char* BSFixedString_QString(const PathString* source);
uint32_t BSFixedString_QLength(const PathString* source);
void BSResource_TranslatedPath_TranslatePath(void* target, char* tail, void** first, void** second);

LooseFileInfo* BSResource_TranslatedPath_ctor_BSFixedString_char(LooseFileInfo* self, const PathString* source, void* target)
{
    self->firstSlot = target;
    self->secondSlot = target;
    strcpy_s(self->path, sizeof(self->path), BSFixedString_QString(source));
    size_t length = BSFixedString_QLength(source);
    BSResource_TranslatedPath_TranslatePath(target, self->path + length, &self->firstSlot, &self->secondSlot);
    return self;
}
}   // namespace ns_BSResource_TranslatedPath_ctor_BSFixedString_char

// @f4 0x141b85600
namespace ns_BSResource_TranslatedPath_ctor_char {
uint64_t BSResource_TranslatedPath_TranslatePath(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResource_TranslatedPath_ctor_char(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = arg2;
    BSResource_TranslatedPath_TranslatePath(arg2, arg1, arg1 + 0x108, arg1 + 0x110);
    return arg1;
}
}   // namespace ns_BSResource_TranslatedPath_ctor_char

// @f4 0x141b85680
namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_dtor {
void BSSystemFileStreamer_ID_dtor(void*);
void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(void*);

void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_dtor(void* apArg1)
{
    BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(apArg1);
    BSSystemFileStreamer_ID_dtor(apArg1);
}
}   // namespace ns_BSResource_StreamBuffer_BSResource_LooseFileSBTraits_dtor

// @f4 0x141b856b0
namespace ns_BSResource_LooseFileAsyncBase_dtor {
struct Member38
{
	char data[0x20];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
	Member58 k58;
};
void BSSystemFileStreamer_ID_dtor(void* apThis);
void BSSystemFileStreamer_AsyncParams_dtor(void* apThis);
extern void* BSResource_LooseFileAsyncBase_FunctorType_vftable[];
void BSSystemFileAsyncFunctor_dtor(Object* apThis);

void BSResource_LooseFileAsyncBase_dtor(Object* apThis)
{
	BSSystemFileStreamer_ID_dtor(&apThis->k58);
	BSSystemFileStreamer_AsyncParams_dtor(&apThis->k38);
	apThis->pVtable = BSResource_LooseFileAsyncBase_FunctorType_vftable;
	BSSystemFileAsyncFunctor_dtor(apThis);
}
}   // namespace ns_BSResource_LooseFileAsyncBase_dtor

// @f4 0x141b856f0
namespace ns_BSResource_LooseFileAsyncChild_dtor {
// src: PC_PDB_2019
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor() throw();

private:
    void* operation;
    void* completionEvent;
    void* buffer;
    uint64_t offset;
    uint64_t size;
    uint64_t bytesTransferred;
};

// src: PC_PDB_2019
namespace BSSystemFileStreamer
{
struct AsyncParams
{
    void Wait() const volatile throw();

    ~AsyncParams() throw()
    {
        Wait();
    }

    void* request;
    void* eventFlag;
    uint64_t offset;
    uint64_t size;
};

struct ID
{
    ~ID() throw();

    uint64_t fileKey;
    uint64_t directoryKey;
    const char* path;
};
}

// src: RTTI
namespace BSResource
{
class StreamBase
{
public:
    virtual ~StreamBase() throw() {}

    // src: reference count occupies the upper bits of the stream flags
    void DecRef() throw()
    {
        const long refCountStep = 0x1000;
        const unsigned long refCountMask = 0xfffff000;
        long previous = flags;
        long expected;
        long remaining;
        do {
            expected = previous;
            remaining = previous - refCountStep;
            previous = _InterlockedCompareExchange(&flags, remaining, expected);
        } while (previous != expected);

        if ((remaining & refCountMask) == 0)
            delete this;
    }

private:
    uint32_t totalSize;
    long flags;
};

class AsyncStream : public StreamBase
{
public:
    virtual ~AsyncStream() throw() {}

private:
    void* location;
};

namespace
{
// src: the leading dispatch slot in a polymorphic object
struct VirtualDispatch
{
    const void* const* vtable;
};

extern "C" const void* const BSResource_LooseFileAsyncChild_vftable; // src: RTTI, LooseFileAsyncChild
extern "C" const void* const BSResource_LooseFileAsyncBase_FunctorType_vftable; // src: RTTI, FunctorType

struct LooseFileAsyncBase
{
    ~LooseFileAsyncBase() throw() {}

    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        virtual ~FunctorType() throw()
        {
            reinterpret_cast<VirtualDispatch*>(this)->vtable = &BSResource_LooseFileAsyncBase_FunctorType_vftable;
        }
    };

    FunctorType functor;
    BSSystemFileStreamer::AsyncParams asyncParams;
    BSSystemFileStreamer::ID fileID;
};

class LooseFileAsyncChild : public LooseFileAsyncBase, public AsyncStream
{
public:
    virtual ~LooseFileAsyncChild() throw();

private:
    AsyncStream* parentStream;
};

// src: PC_PDB_2019 0x141b856f0
LooseFileAsyncChild::~LooseFileAsyncChild() throw()
{
    reinterpret_cast<VirtualDispatch*>(this)->vtable = &BSResource_LooseFileAsyncChild_vftable;
    if (parentStream)
        parentStream->DecRef();
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncChild_dtor

// @f4 0x141b85780
namespace ns_BSResource_LooseFileAsyncStream_dtor {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString() throw();

    BSStringPool::Entry* pData;   // 0x0
};

class BSSystemFile
{
public:
    BSSystemFile() throw();
    ~BSSystemFile() throw();
    BSSystemFile& operator=(BSSystemFile&& arFile) throw();

    unsigned char pad00[0x10];
};

class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor() throw();

    unsigned char pad08[0x30];
};

class BSSystemFileStreamer
{
public:
    class ID
    {
    public:
        ~ID() throw();

        unsigned int uiID;
        unsigned int pad04;
    };

    class AsyncParams
    {
    public:
        ~AsyncParams() { Wait(); }
        void Wait() const volatile throw();

        unsigned char pad00[0x20];
    };
};

namespace BSResource
{
class StreamBase
{
public:
    virtual ~StreamBase() {}

    unsigned int uiTotalSize;
    unsigned int uiFlags;
};

class AsyncStream : public StreamBase
{
public:
    virtual ~AsyncStream() {}
};

namespace
{
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        virtual ~FunctorType() throw() {}
    };

    ~LooseFileAsyncBase()
    {
        kFile = BSSystemFile();
    }

    void* pLocation;                          // 0x10
    BSFixedString kPrefix;                    // 0x18
    BSFixedString kBaseName;                  // 0x20
    BSFixedString kFullName;                  // 0x28
    BSSystemFile kFile;                       // 0x30
    BSSystemFileStreamer::ID kFileID;         // 0x40
};

// src: reasoned layout; the request members are destroyed after the stream base and before LooseFileAsyncBase,
// so they sit in a base declared between the two (name not in the facts)
class LooseFileAsyncRequest
{
public:
    LooseFileAsyncBase::FunctorType kFunctor;     // 0x48
    BSSystemFileStreamer::AsyncParams kParams;    // 0x80
    BSSystemFileStreamer::ID kRequestID;          // 0xa0
};

class LooseFileAsyncStream : public LooseFileAsyncBase, public LooseFileAsyncRequest, public AsyncStream
{
public:
    virtual ~LooseFileAsyncStream();
};

// src: PC_PDB_2019 0x141b85780
LooseFileAsyncStream::~LooseFileAsyncStream()
{
}
}
}
}   // namespace ns_BSResource_LooseFileAsyncStream_dtor

// @f4 0x141b85950
namespace ns_BSResource_LooseFileAsyncBase_FunctorType_operator_call {
// mov qword ptr [rcx + 0x30], r8. // src: reasoned name

void BSResource_LooseFileAsyncBase_FunctorType_operator_call(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x30) = a3;
}
}   // namespace ns_BSResource_LooseFileAsyncBase_FunctorType_operator_call

// @f4 0x141b85960
namespace ns_BSResource_LocationTraverser_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSResource_LocationTraverser_operator_call(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace ns_BSResource_LocationTraverser_operator_call

// @f4 0x141b85970
namespace ns_BSResource_StreamBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSystemFileStreamer_ID_dtor(void*);
void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(void*, int);

void* BSResource_StreamBuffer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(apArg1, apArg2);
    BSSystemFileStreamer_ID_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_StreamBuffer_scalar_deleting_dtor

// @f4 0x141b859d0
namespace ns_BSResource_LooseFileAsyncBase_FunctorType_scalar_deleting_dtor {
extern const void* const BSResource_LooseFileAsyncBase_FunctorType_vftable[];
void BSSystemFileAsyncFunctor_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSResourceLooseFileAsyncBaseFunctorType; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceLooseFileAsyncBaseFunctorType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSResource_LooseFileAsyncBase_FunctorType_vftable;
    BSSystemFileAsyncFunctor_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_LooseFileAsyncBase_FunctorType_scalar_deleting_dtor

// @f4 0x141b85a30
namespace ns_BSResource_LooseFileAsyncChild_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_LooseFileAsyncChild_dtor(void*, int);

void* BSResource_LooseFileAsyncChild_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_LooseFileAsyncChild_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_LooseFileAsyncChild_scalar_deleting_dtor

// @f4 0x141b85a90
namespace ns_BSResource_LooseFileAsyncStream_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_LooseFileAsyncStream_dtor(void*, int);

void* BSResource_LooseFileAsyncStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_LooseFileAsyncStream_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_LooseFileAsyncStream_scalar_deleting_dtor

// @f4 0x141b85af0
namespace ns_BSResource_LooseFileStream_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_LooseFileStream_dtor(void*, int);

void* BSResource_LooseFileStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_LooseFileStream_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_LooseFileStream_scalar_deleting_dtor

// @f4 0x141b85b80
namespace ns_BSResource_LooseFileStreamBase_CloseFile {
struct Localm18;
struct Object;

struct Localm18
{
	char pad00[0x10];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

unsigned __int64 BSSystemFile_ctor_void(void*);
void BSSystemFile_operator_assign_BSSystemFile_Win32_2(void*, unsigned __int64);
void BSSystemFile_dtor(void*);

void BSResource_LooseFileStreamBase_CloseFile(Object* apThis)
{
	Localm18 kLocalm18;
	unsigned __int64 r0 = BSSystemFile_ctor_void(&kLocalm18);
	BSSystemFile_operator_assign_BSSystemFile_Win32_2(&apThis->k18, r0);
	BSSystemFile_dtor(&kLocalm18);
}
}   // namespace ns_BSResource_LooseFileStreamBase_CloseFile

// @f4 0x141b85cd0
namespace ns_BSResource_LooseFileStream_DestroyBuffer {
extern "C" {
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
    extern __declspec(thread) int etMemContextS_2;

    void BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(void* pBuffer);
    void BSSystemFileStreamer_ID_dtor(void* pBuffer);
    bool BSResource_ReadBuffer_Contains(void* pBuffer);
    void BSResource_ReadBuffer_Deallocate(void* pBuffer);
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned* uiinitFence);
    void MemoryManager_Deallocate(void* cbuffer, void* pBuffer, bool bAligned);
}

struct LooseFileStream {
    char pad00[0x58];
    void* pBuffer;
};

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS_2) { etMemContextS_2 = aTag; }
};

// BSResource::LooseFileStream::DestroyBuffer  // src: PC_PDB_2019 0x141b85cd0
void BSResource_LooseFileStream_DestroyBuffer(LooseFileStream* arStream)
{
    if (arStream->pBuffer != nullptr)
    {
        AllocationTagScope scope(11);

        void* pBuffer = arStream->pBuffer;
        BSResource_StreamBuffer_BSResource_LooseFileSBTraits_Flush(pBuffer);
        BSSystemFileStreamer_ID_dtor(pBuffer);

        if (BSResource_ReadBuffer_Contains(arStream->pBuffer))
        {
            BSResource_ReadBuffer_Deallocate(arStream->pBuffer);
        }
        else
        {
            void* block = arStream->pBuffer;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
        }

        arStream->pBuffer = nullptr;
        etMemContextS_2 = scope.saved;
    }
}
}   // namespace ns_BSResource_LooseFileStream_DestroyBuffer

// @f4 0x141b85da0
namespace ns_BSResource_LooseFileAsyncStream_DoClone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

void* BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncStream(void* memory, void* source);
void BSTSmartPointer_operator_assign_BSResource_AsyncStream(void* target, void* object);

void BSResource_LooseFileAsyncStream_DoClone(void* source, void* target)
{
    ContextSave context(9);
    void* object = HeapAllocate(0x90);
    if (object) {
        object = BSResource_LooseFileAsyncChild_ctor_BSResource_LooseFileAsyncStream(object, source);
    }
    BSTSmartPointer_operator_assign_BSResource_AsyncStream(target, object);
    context.Restore();
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoClone

// @f4 0x141b85e50
namespace ns_BSResource_LooseFileStream_DoClone {
// BSResource::`anonymous namespace'::LooseFileStream::DoClone
// src: PC_PDB_2019 0x141b85e50
extern __declspec(thread) unsigned int etMemContextS_2; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
    unsigned int previous;
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

extern char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apPtr) throw();
    T* pPtr;
};

namespace BSResource {

class Stream
{
public:
    virtual ~Stream();
};

namespace {

class LooseFileStream : public Stream
{
public:
    LooseFileStream* BSResource_LooseFileStream_ctor_BSResource_LooseFileStream(const LooseFileStream& arOther) throw(); // copy constructor
    virtual void DoClone(BSTSmartPointer<Stream>& arspStream) const;
    char pad08[0x58];
};

void LooseFileStream::DoClone(BSTSmartPointer<Stream>& arspStream) const
{
    MemoryContextScope scope(9);
    void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(LooseFileStream), 0, false);
    LooseFileStream* pClone = pMemory ? ((LooseFileStream*)pMemory)->BSResource_LooseFileStream_ctor_BSResource_LooseFileStream(*this) : NULL;
    arspStream = pClone;
}

}
}
}   // namespace ns_BSResource_LooseFileStream_DoClone

// @f4 0x141b85f00
namespace ns_BSResource_LooseFileAsyncStream_DoClose {
struct ResourceHandle
{
    uint32_t state;
    uint64_t handle;
};

struct SharedResource
{
    void* dispatch;
    void* owner;
    void* manager;
    uint64_t resourceId;
    uint64_t loadState;
    void* callback;
    ResourceHandle resource;
    uint8_t resourceState[0x78];
    long references;

    void BSResource_LooseFileAsyncStream_DoClose();
};

ResourceHandle* BSSystemFile_ctor_void(ResourceHandle* handle);
ResourceHandle* BSSystemFile_operator_assign_BSSystemFile_Win32_2(ResourceHandle* destination, ResourceHandle* source);
void BSSystemFile_dtor(ResourceHandle* handle);

void SharedResource::BSResource_LooseFileAsyncStream_DoClose()
{
    if (!_InterlockedDecrement(&references))
    {
        ResourceHandle empty;
        BSSystemFile_operator_assign_BSSystemFile_Win32_2(&resource, BSSystemFile_ctor_void(&empty));
        BSSystemFile_dtor(&empty);
    }
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoClose

// @f4 0x141b85f40
namespace ns_BSResource_LooseFileStream_DoClose {
extern "C" void BSResource_LooseFileStream_DestroyBuffer(void* self);
extern "C" void* BSSystemFile_ctor_void(void* self);
extern "C" void BSSystemFile_operator_assign_BSSystemFile_Win32_2(void* self, void* other);
extern "C" void BSSystemFile_dtor(void* self);

extern "C" void BSResource_LooseFileStream_DoClose(void* self)
{
    BSResource_LooseFileStream_DestroyBuffer(self);
    uint8_t tmp[0x10];
    void* result = BSSystemFile_ctor_void(tmp);
    BSSystemFile_operator_assign_BSSystemFile_Win32_2(reinterpret_cast<uint8_t*>(self) + 0x28, result);
    BSSystemFile_dtor(tmp);
}
}   // namespace ns_BSResource_LooseFileStream_DoClose

// @f4 0x141b85f80
namespace ns_BSResource_LooseFileStream_DoCreateAsync {
__int64 BSFixedString_QString(__int64);
__int64 BSResource_LooseFileLocation_CreateAsyncStreamFromNames(__int64, __int64, __int64, __int64, __int64, unsigned char);

__int64 BSResource_LooseFileStream_DoCreateAsync(__int64 obj, __int64 value)
{
    __int64 value6;
    unsigned int value2 = *(int*)((char*)obj + 0xc);
    __int64 value3 = BSFixedString_QString(obj + 32);
    __int64 value4 = BSFixedString_QString(obj + 24);
    __int64 value5 = (__int64)&value6;
    unsigned char flag = (unsigned char)((unsigned char)value2 & 1);
    __int64 value7 = *(__int64*)((char*)obj + 0x48);
    return BSResource_LooseFileLocation_CreateAsyncStreamFromNames(value7, value4, value3, value, value5, flag);
}
}   // namespace ns_BSResource_LooseFileStream_DoCreateAsync

// @f4 0x141b85ff0
namespace ns_BSResource_LooseFileAsyncStream_DoGetInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void BSResource_LooseFileStreamBase_GetFileInfo(void*);

void BSResource_LooseFileAsyncStream_DoGetInfo(Object* apArg1)
{
    BSResource_LooseFileStreamBase_GetFileInfo(&apArg1->m18);
}
}   // namespace ns_BSResource_LooseFileAsyncStream_DoGetInfo
