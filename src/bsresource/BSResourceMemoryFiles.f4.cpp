// Functions of bsresource/BSResourceMemoryFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b8d1c0
namespace ns_BSResource_MemoryFileLocation_Remove {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apInitState);

inline void FreeMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : public FileID
    {
        uint32_t uiDir;
    };

    // A file held in memory, shared by reference count.
    class MemoryFileBuffer
    {
    public:
        static void operator delete(void* apMemory) { FreeMemory(apMemory); }

        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
            {
                this->~MemoryFileBuffer();
                operator delete(this);
            }
        }

        volatile long iRefCount;
        uint32_t uiSize;
        void* pData;
        BSFixedString Name;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(BSResource::MemoryFileBuffer* apObject)
    {
        apObject->DecRef();
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

struct BufferMapEntry;

// The scatter table behind BSTHashMap<ID, BSTSmartPointer<MemoryFileBuffer>>.
class BufferMapKernel
{
public:
    // Moves the removed entry's value into the smart pointer it was given.
    struct AlwaysMatchExtractValueFunctor
    {
        BSTSmartPointer<BSResource::MemoryFileBuffer>* pValue;
    };

    bool BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(BufferMapEntry* apEntries, unsigned int auiHash, const BSResource::ID& arKey,
                       AlwaysMatchExtractValueFunctor& arFunctor);

    bool RemoveAt(const BSResource::ID& arKey, BSTSmartPointer<BSResource::MemoryFileBuffer>& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(BSResource::ID), 0);
        AlwaysMatchExtractValueFunctor kExtract = { &arValue };
        return BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(pEntries, uiHash, arKey, kExtract);
    }

    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiCapacity;
    uint32_t uiPad14;
    BufferMapEntry* pSentinel;
    BufferMapEntry* pEntries;
};

namespace BSResource
{
    class MemoryFileLocation
    {
    public:
        void Remove(const ID& arID);

        void* pVTable;
        uint64_t uiLocationData;
        uint64_t uiMapHeader;
        BufferMapKernel BufferMap;
        BSReadWriteLock MapProtect;
        BSFixedString Name;
    };

    // src: PC_PDB_2019 0x141b8d1c0
    void MemoryFileLocation::Remove(const ID& arID)
    {
        BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(MapProtect);
        BSTSmartPointer<MemoryFileBuffer> spBuffer;
        BufferMap.RemoveAt(arID, spBuffer);
    }
}
}   // namespace ns_BSResource_MemoryFileLocation_Remove

// @f4 0x141b8d290
namespace ns_BSResource_MemoryFileLocation_CreateStream {
extern "C" void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

struct BSFixedString
{
    ~BSFixedString();
    const char* pData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint64_t uiLockData;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
        {
            pPtr->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
        {
            pPtr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            if (pPtr->DecRef() == 0)
            {
                delete pPtr;
            }
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            if (pPtr)
            {
                if (pPtr->DecRef() == 0)
                {
                    delete pPtr;
                }
            }
            pPtr = arOther.pPtr;
            if (pPtr)
            {
                pPtr->IncRef();
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiInitial);
}

inline void* operator new(size_t, void* apPlacement) { return apPlacement; }

namespace BSResource
{
    enum ErrorCode
    {
        E_NONE = 0,
        E_NOT_EXIST = 1
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    class MemoryFileBuffer
    {
    public:
        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        static void operator delete(void* apMem)
        {
            GetMemoryManager().Deallocate(apMem, false);
        }

        long uiRefCount;
        uint32_t uiPad04;
        uint64_t uiSize;
        BSFixedString kName;
    };

    class StreamBase
    {
    public:
        StreamBase(uint64_t auiTotalSize)
        {
            uiFlags = 0;
            uiTotalSize = static_cast<uint32_t>(auiTotalSize);
        }
        virtual ~StreamBase();

        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        Stream(uint64_t auiTotalSize) : StreamBase(auiTotalSize) {}
    };

    class MemoryFileStream : public Stream
    {
    public:
        MemoryFileStream(MemoryFileBuffer* apBuffer)
            : Stream(apBuffer->uiSize)
            , spBuffer(apBuffer)
            , uiPosition(0)
        {
        }

        static void* operator new(size_t auiSize)
        {
            return GetMemoryManager().Allocate(auiSize, 0, false);
        }

        BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> spBuffer;
        uint64_t uiPosition;
    };

    class Location
    {
    public:
        void* pVtable;
        uint64_t uiPad08;
    };
}

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    uint32_t uiPad0C;
    Value kValue;
};

extern "C" const BSTScatterTableEntry<BSResource::ID, BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> >*
BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(const void* apTable, const void* apEntries, unsigned int auiHash, const BSResource::ID& arKey);

template <class Key, class Value>
struct BSTScatterTableKernel
{
    uint64_t uiReserved00;
    uint64_t uiSize;
    uint64_t uiFreeCount;
    uint64_t uiFreeOffset;
    const BSTScatterTableEntry<Key, Value>* pEntries;

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(Key), 0);
        const BSTScatterTableEntry<Key, Value>* pEntry = BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(this, pEntries, uiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
        {
            arValue = pEntry->kValue;
        }
        return bFound;
    }
};

namespace BSResource
{
    class MemoryFileLocation : public Location
    {
    public:
        ErrorCode CreateStream(const ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);

        uint64_t uiMapHeader;
        BSTScatterTableKernel<ID, BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> > BufferMap;
        BSReadWriteLock MapProtect;
        BSFixedString Name;
    };
}

// src: PC_PDB_2019 0x141b8d290
BSResource::ErrorCode BSResource::MemoryFileLocation::CreateStream(
    const BSResource::ID& arID,
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream)
{
    BSTSmartPointer<MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount> spBuffer;
    ErrorCode eResult = E_NOT_EXIST;
    bool bFound;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(MapProtect);
        bFound = BufferMap.GetAt(arID, spBuffer);
    }
    if (bFound)
    {
        arspStream = new MemoryFileStream(spBuffer.pPtr);
        eResult = E_NONE;
    }
    return eResult;
}
}   // namespace ns_BSResource_MemoryFileLocation_CreateStream
