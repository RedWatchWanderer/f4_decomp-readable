// Functions of gamebryo/corelibs/nimain/BSResourceNiBinaryStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "shared/NiBinaryStream.h"
#include "enums/BSResource.h"

// @f4 0x141b93840  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:96
namespace ns_BSResourceNiBinaryStream_ctor_BSTSmartPointer {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSResource {
    enum ErrorCode {
        RE_NONE = 0
    };

    // A stream keeps its reference count in the upper 20 bits of its flags word.
    class Stream {
    public:
        virtual ~Stream();
        virtual ErrorCode DoOpen();

        void IncRef()
        {
            uint32_t uiExpected = uiFlags;
            uint32_t uiOld;
            do {
                uiOld = uiExpected;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld + 0x1000, uiOld);
            } while (uiExpected != uiOld);
        }

        void SetFlags(uint32_t auiFlags)
        {
            uint32_t uiOld;
            do {
                uiOld = uiFlags;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | auiFlags, uiOld)) != uiOld);
        }

        uint32_t uiTotalSize;   // 0x8
        uint32_t uiFlags;       // 0xc
    };

    namespace ReadBuffer {
        void* Allocate(unsigned __int64 auiSize);
    }
}

void* ourMalloc(unsigned __int64 auiSize);

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr) { if (arPointer.pPtr) arPointer.pPtr->IncRef(); }
    ~BSTSmartPointer();

    T* pPtr;
};

// src: PC_PDB_2019 (NiBinaryStream, 16 bytes: the read position at +8)
class NiBinaryStream {
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x8
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    struct BufferType {
        BufferType(BSResource::Stream* apStream, uint32_t auiSize, uint32_t auiFlags)
            : rStream(apStream), uiStartPosInStream(0), uiEndPosInStream(0), uiPosInStream(0), uiBufferSize(auiSize), pBuffer(reinterpret_cast<char*>(this + 1)), uiFlags((static_cast<unsigned char>(auiFlags) & 1) * 2) {}

        BSResource::Stream* rStream;   // 0x0
        uint64_t uiStartPosInStream;                // 0x8
        uint64_t uiEndPosInStream;              // 0x10
        uint64_t uiPosInStream;                // 0x18
        uint32_t uiBufferSize;               // 0x20
        char* pBuffer;                   // 0x28
        uint32_t uiFlags;              // 0x30
    };

    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream, bool abFullReadHint, bool abUseOwnBuffer);
    virtual ~BSResourceNiBinaryStream();

    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;   // 0x10
    BufferType* pBuffer;                // 0x18
    unsigned __int64 uiStreamPos;       // 0x20
    BSResource::ErrorCode eLastError;   // 0x28
};

// src: PC_PDB_2019 0x141b93840
BSResourceNiBinaryStream::BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream, bool abFullReadHint, bool abUseOwnBuffer)
    : spStream(arpStream), pBuffer(0), uiStreamPos(0), eLastError(BSResource::RE_NONE)
{
    MemoryContextScope kContext(0xb);
    if (abUseOwnBuffer) {
        BSResource::Stream* pStream = arpStream.pPtr;
        pStream->SetFlags(8);
        eLastError = pStream->DoOpen();
        if (eLastError == ::BSResource::EC_NONE) {
            uint32_t uibuffersize;
            if (!(arpStream.pPtr->uiFlags & 1)) {
                if (abFullReadHint)
                    uibuffersize = arpStream.pPtr->uiTotalSize;
                else
                    uibuffersize = Min(arpStream.pPtr->uiTotalSize, 0x10000u);
            } else {
                uibuffersize = 0x10000;
            }
            if (uibuffersize) {
                unsigned __int64 uiAllocSize = uibuffersize + sizeof(BufferType);
                void* pMemory = 0;
                if (abFullReadHint)
                    pMemory = BSResource::ReadBuffer::Allocate(static_cast<unsigned int>(uiAllocSize));
                if (!pMemory)
                    pMemory = ourMalloc(uiAllocSize);
                if (pMemory) {
                    pBuffer = static_cast<BufferType*>(pMemory);
                    if (pBuffer)
                        new (pBuffer) BufferType(arpStream.pPtr, uibuffersize, arpStream.pPtr->uiFlags);
                }
            }
        }
    } else {
        BSResource::Stream* pStream = arpStream.pPtr;
        // Q14: the open flags in a local (passing the conditional directly swaps the or operands in the flag loop)
        uint32_t uiOpenFlags = abFullReadHint ? 0xe : 8;
        pStream->SetFlags(uiOpenFlags);
        eLastError = pStream->DoOpen();
    }
}
}   // namespace ns_BSResourceNiBinaryStream_ctor_BSTSmartPointer

// @f4 0x141b93a00  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:162
namespace ns_BSResourceNiBinaryStream_dtor {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

namespace BSResource {
enum ErrorCode { kSuccess };
struct Info;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);

    void Close() {
        long before;
        do { before = flags; }
        while (_InterlockedCompareExchange(&flags, before & ~14L, before) != before);
        DoClose();
    }
    void DecRef() {
        long observed = flags;
        long before, remaining;
        do {
            before = observed;
            remaining = static_cast<long>(static_cast<unsigned long>(before) - 0x1000);
            observed = _InterlockedCompareExchange(&flags, remaining, before);
        } while (observed != before);
        if (!(remaining & ~0xfffL))
            delete this;
    }
    unsigned totalSize;
    long flags;
};
class Stream : public StreamBase {
public:
    virtual void DoClone() const = 0;
    virtual ErrorCode DoRead(void*, size_t, size_t&) = 0;
    virtual ErrorCode DoReadAt(void*, size_t, size_t, size_t&) = 0;
    virtual ErrorCode DoWrite(const void*, size_t, size_t&) = 0;

    void Write(const void* data, size_t size, size_t& written) {
        if (flags & 1)
            DoWrite(data, size, written);
    }
};
namespace ReadBuffer {
bool Contains(void*);
void Deallocate(void*);
}
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) { pointer->DecRef(); }
};
template <class T, class Policy> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if (pPtr) Policy::Release(pPtr); }
    T* get() const { return pPtr; }
private:
    T* pPtr;
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
private:
    struct Buffer {
        BSResource::Stream* rStream;
        size_t uiStartPosInStream;
        size_t uiEndPosInStream;
        size_t uiPosInStream;
        size_t capacity;
        char* pBuffer;
        unsigned uiFlags;

        void Flush() {
            if ((uiFlags & 2) && uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream) {
                size_t written = 0;
                rStream->Write(pBuffer, uiPosInStream - uiStartPosInStream, written);
            }
        }
    };
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    Buffer* pBuffer;
};

// src: PC_PDB_2019 0x141b93a00
BSResourceNiBinaryStream::~BSResourceNiBinaryStream()
{
    if (pBuffer) {
        pBuffer->Flush();
        if (BSResource::ReadBuffer::Contains(pBuffer))
            BSResource::ReadBuffer::Deallocate(pBuffer);
        else {
            Buffer* allocation = pBuffer;
            MemoryManager::GetSingleton().Deallocate(allocation, false);
        }
    }
    if (spStream.get())
        spStream.get()->Close();
}
}   // namespace ns_BSResourceNiBinaryStream_dtor
