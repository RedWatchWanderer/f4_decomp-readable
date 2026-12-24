// Functions of bsgraphics/win32/BSD3DResourceCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <windows.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141d48dd0
namespace ns_BSD3DResourceCreator_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct LockedHandle;
void LockedHandle_Close(LockedHandle* apHandle);

class BSThread
{
public:
    virtual ~BSThread();
    char pad08[0x48];
};

class BSEventFlag
{
public:
    ~BSEventFlag() { CloseHandle(hEvent); }
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

class BSSemaphore
{
public:
    ~BSSemaphore() { CloseHandle(hSemaphore); }

    HANDLE hSemaphore;
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    class ImmutableConstantBuffer;
    class StructuredBuffer;
    class DeferredTextureCopyInfo;

    class IResourcePool
    {
    public:
        virtual ~IResourcePool();
    };

    template <class T>
    class ResourceCache
    {
    public:
        void Shutdown()
        {
            pPool->~IResourcePool();
            pPool = 0;
        }

        char pad00[0x40];
        IResourcePool* pPool;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();
        char pad08[0x38];
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    virtual ~BSD3DResourceCreator();

    class BufferAllocator
    {
    public:
        class D3DBufferHeap
        {
        public:
            D3DBufferHeap();
            ~D3DBufferHeap();
            char pad00[0x130];
        };

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        D3DBufferHeap Heaps[8];
        BSSmallBlockAllocatorUtil::UserPoolBase Pool;
    };

    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;   // 50
    char pad098[0x68];
    char ResourceRequestQueue[0x58400];                             // 100
    char EscalatedResourceQueue[0xa00];                             // 58500
    char DeferredTextureCopyQueue[0x40100];                         // 58f00
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;      // 99000
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;  // 99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;  // 99090
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;  // 990d8
    BufferAllocator* pBufferAllocator;          // 99120
    BSEventFlag* pEventFlagsA;                  // 99128
    BSGraphics::Buffer* pIssueCopyHead;         // 99130
    BSGraphics::Buffer** ppIssueCopyTail;       // 99138
    void* pCopyBuffer;                          // 99140
    BSSemaphore RequestAvailable;               // 99148
    BSEventFlag RequestAdded;                   // 99150
    unsigned __int64 CurrentEventFlagIndex;     // 99158
    unsigned int IssueCopyLock;                 // 99160
    unsigned int CopyBufferPos;                 // 99164
    volatile bool bRunThread;                   // 99168
    volatile bool bActive;                      // 99169
};

// src: PC_PDB_2019 0x141d48dd0
BSD3DResourceCreator::~BSD3DResourceCreator()
{
    bRunThread = false;
    RequestAdded.Set();
    while (bActive)
    {
        Sleep(16);
    }

    BufferCache.Shutdown();
    ImmutableConstantBufferCache.Shutdown();
    StructuredBufferCache.Shutdown();
    TextureCache.Shutdown();
    DeferredTextureCopyCache.Shutdown();

    for (unsigned int i = 0; i < 4096; ++i)
    {
        pEventFlagsA[i].~BSEventFlag();
    }
    BSEventFlag* pEventFlags = pEventFlagsA;
    MemoryManager::GetSingleton().Deallocate(pEventFlags, false);

    LockedHandle_Close((LockedHandle*)this);

    delete pBufferAllocator;
}
}   // namespace ns_BSD3DResourceCreator_dtor

// @f4 0x141d48fb0
namespace ns_BSD3DResourceCreator_EscalatePriorityForResource {
namespace BSGraphics {
class Buffer;
class StructuredBuffer;
}

namespace BSTLocklessQueue {
template <class T, unsigned int Capacity, bool MultiConsumer> class PtrMultiProdCons {
public:
    void Add(T* value);
    T* Next();

private:
    T* entries[Capacity];
    unsigned char cursorStorage[0x200];
};
}

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { kBuffer, kStructuredBuffer };

    struct ResourceToEscalatePriority {
        EscalationResourceId resourceId;
        union {
            const BSGraphics::Buffer* buffer;
            const BSGraphics::StructuredBuffer* structuredBuffer;
        };
    };

    void EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId);

private:
    typedef BSTLocklessQueue::PtrMultiProdCons<ResourceToEscalatePriority, 64, true> EscalationQueue;
    unsigned char precedingState[0x58700];
    EscalationQueue pendingEscalations;
    EscalationQueue freeEscalations;
};

// src: PC_PDB_2019 0x141d48fb0
void BSD3DResourceCreator::EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId)
{
    ResourceToEscalatePriority* request = freeEscalations.Next();
    if (request) {
        request->resourceId = resourceId;
        switch (resourceId) {
        case kBuffer:
            request->buffer = static_cast<const BSGraphics::Buffer*>(resource);
            break;
        case kStructuredBuffer:
            request->structuredBuffer = static_cast<const BSGraphics::StructuredBuffer*>(resource);
            break;
        }
        pendingEscalations.Add(request);
    }
}
}   // namespace ns_BSD3DResourceCreator_EscalatePriorityForResource

// @f4 0x141d49010
namespace ns_BSD3DResourceCreator_AddBufferToCreate {
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Manual-reset event wrapper.  src: PC_PDB_2019 (class name)
class BSEventFlag {
public:
    void Reset() { ResetEvent(event); }
    void Set() { SetEvent(event); }

    HANDLE event;
};

// src: PC_PDB_2019 (class name)
class BSSemaphore {
public:
    void Wait() { WaitForSingleObject(semaphore, INFINITE); }

    HANDLE semaphore;
};

// An integer updated with interlocked operations.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTAtomicValue {
    explicit BSTAtomicValue(T initial) : value(initial) {}
    T operator++() { return static_cast<T>(_InterlockedIncrement(reinterpret_cast<long*>(&value))); }

    T value;
};

namespace BSGraphics {
    // src: PC_PDB_2019
    class Buffer {
    public:
        Buffer() :
            pBuffer(nullptr), pData(nullptr), pNext(nullptr), pShaderResource(nullptr), pUnorderedAccess(nullptr),
            pRequestEventToWait(nullptr), uiMaxDataSize(0xffffffff), uiDataSize(0), uiRefCount(0), SRAcquire(0),
            UAVAcquire(0), PendingRequests(0), DataOffset(0), InvalidCpuData(false), HeapAllocated(false),
            PendingCopy(false)
        {
        }

        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire;
        BSTAtomicValue<unsigned int> UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
    };

    struct ResourceCacheAllocator;
}

class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil {
    // src: PC_PDB_2019 (class name)
    template <unsigned int Size, class Allocator, class Lock>
    class TLockingUserPool {
    public:
        void* Allocate();
    };
}

namespace BSTLocklessQueue {
    // src: PC_PDB_2019 (class name)
    template <class T, unsigned int Capacity, unsigned int Consumers>
    class PtrMultiProdCons {
    public:
        void Add(T* item);
        T* Next();
    };
}

// src: PC_PDB_2019 (field offsets of the members used here)
class BSD3DResourceCreator {
public:
    struct BufferCreationRequest {
        BSGraphics::Buffer* pBufferToProcess;
        unsigned int TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;

        // Copies everything but the buffer.
        void CopySettings(const BufferCreationRequest& other)
        {
            TypeToCreate = other.TypeToCreate;
            DataSize = other.DataSize;
            bBypassHeap = other.bBypassHeap;
        }
    };

    // One queued creation job (0x38 bytes).
    struct Request {
        unsigned int eKind;            // 0: buffer
        BSEventFlag* pDoneEvent;
        void* pReserved;
        BufferCreationRequest Data;
        uint8_t unk30[0x38 - 0x30];
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest& arRequest, const void* apSrcData);

private:
    typedef BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> RequestQueue;

    uint8_t unk00000[0x38100];
    RequestQueue PendingRequests;      // ResourceRequestQueue (+0x100) work queue
    uint8_t unk38101[0x48300 - 0x38101];
    RequestQueue FreeRequests;         // ResourceRequestQueue free list
    uint8_t unk48301[0x99040 - 0x48301];
    // BufferCache (+0x99000) block pool
    BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pBufferPool;
    uint8_t unk99048[0x99128 - 0x99048];
    BSEventFlag* pEventFlagsA;
    uint8_t unk99130[0x99148 - 0x99130];
    BSSemaphore RequestAvailable;
    BSEventFlag RequestAdded;
    volatile long long CurrentEventFlagIndex;
};

// src: PC_PDB_2019 0x141d49010
BSGraphics::Buffer* BSD3DResourceCreator::AddBufferToCreate(const BufferCreationRequest& arRequest, const void* apSrcData)
{
    RequestAvailable.Wait();
    Request* request = FreeRequests.Next();
    request->eKind = 0;
    request->Data.CopySettings(arRequest);

    BSGraphics::Buffer* buffer = new (pBufferPool->Allocate()) BSGraphics::Buffer();
    buffer->uiRefCount = 2;
    unsigned int dataSize = arRequest.DataSize;
    unsigned int alignedSize = (dataSize + 3) & ~3u;
    buffer->uiDataSize = alignedSize;
    buffer->uiMaxDataSize = alignedSize;
    if (apSrcData) {
        // Keep a CPU copy of the initial contents for the upload.
        buffer->pData = MemoryManager::GetSingleton().Allocate(alignedSize, 0, false);
        memcpy_s(buffer->pData, alignedSize, apSrcData, dataSize);
        buffer->PendingCopy = true;
    }
    request->Data.pBufferToProcess = buffer;

    unsigned long long index = (_InterlockedExchangeAdd64(&CurrentEventFlagIndex, 1) + 1) & 0xfff;
    BSEventFlag* doneEvent = &pEventFlagsA[index];
    doneEvent->Reset();
    buffer->pRequestEventToWait = doneEvent;
    ++buffer->PendingRequests;
    request->pDoneEvent = buffer->pRequestEventToWait;
    PendingRequests.Add(request);
    RequestAdded.Set();
    return buffer;
}
}   // namespace ns_BSD3DResourceCreator_AddBufferToCreate

// @f4 0x141d49310
namespace ns_BSD3DResourceCreator_AddStructuredBufferToCreate {
// src: PC_PDB_2019 0x141d49310

typedef void* HANDLE;
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(HANDLE hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* _Dst, size_t _DstSize, const void* _Src, size_t _MaxCount);

struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;

class BSEventFlag
{
public:
    HANDLE hEvent;
};

class BSSemaphore
{
public:
    HANDLE hSemaphore;
};

template <class T> class BSTAtomicValue
{
public:
    BSTAtomicValue() : value(0) {}
    explicit BSTAtomicValue(T aValue) : value(aValue) {}

    T operator++() { return (T)_InterlockedIncrement((long*)&value); }
    T value;
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        StructuredBuffer() : pBuffer(0), pShaderResource(0), pUnorderedAccess(0), pReadBackBuffer(0), pQuery(0), pRequestEventToWait(0), PendingRequests(0), uiElements(0), uiRefCount(0) {}

        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    struct ResourceCacheAllocator;
}

class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int SIZE, class ALLOC, class LOCK> class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

inline void* operator new(size_t, void* pPlace) { return pPlace; }
inline void operator delete(void*, void*) {}

namespace BSTLocklessQueue
{
    template <class T, unsigned int SIZE, unsigned int N> class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();
    };
}

class BSD3DResourceCreator
{
public:
    struct StructuredBufferCreationRequest
    {
        BSGraphics::StructuredBuffer* pBufferToProcess;
        void* pSrcData;
        unsigned int ElementSize;
        unsigned int ElementCount;
        bool CreateUAV;
        bool CPUReadback;
        bool Dynamic;
    };

    struct Request
    {
        unsigned int eType;
        BSEventFlag* pEventFlag;
        void* pad10;
        StructuredBufferCreationRequest StructuredBufferRequest;
    };

    BSGraphics::StructuredBuffer* AddStructuredBufferToCreate(const StructuredBufferCreationRequest& arRequest, const void* apSrcData);

    char pad0[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> RequestQueue;       // 0x38100
    char pad38101[0x48300 - 0x38101];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> FreeRequests;       // 0x48300
    char pad48301[0x990d0 - 0x48301];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pStructuredBufferPool;   // 0x990d0
    char pad990d8[0x99128 - 0x990d8];
    BSEventFlag* pEventFlagsA;                  // 0x99128
    char pad99130[0x18];
    BSSemaphore RequestAvailable;               // 0x99148
    BSEventFlag RequestAdded;                   // 0x99150
    volatile __int64 CurrentEventFlagIndex;     // 0x99158
};

// src: PC_PDB_2019 0x141d49310
BSGraphics::StructuredBuffer* BSD3DResourceCreator::AddStructuredBufferToCreate(const StructuredBufferCreationRequest& arRequest, const void* apSrcData)
{
    WaitForSingleObject(RequestAvailable.hSemaphore, 0xffffffff);
    Request* pRequest = FreeRequests.Next();
    pRequest->eType = 2;
    pRequest->StructuredBufferRequest.pBufferToProcess = 0;
    pRequest->StructuredBufferRequest.pSrcData = 0;
    pRequest->StructuredBufferRequest.ElementSize = arRequest.ElementSize;
    pRequest->StructuredBufferRequest.ElementCount = arRequest.ElementCount;
    pRequest->StructuredBufferRequest.CreateUAV = arRequest.CreateUAV;
    pRequest->StructuredBufferRequest.CPUReadback = arRequest.CPUReadback;
    pRequest->StructuredBufferRequest.Dynamic = arRequest.Dynamic;

    BSGraphics::StructuredBuffer* pBuffer = new (pStructuredBufferPool->Allocate()) BSGraphics::StructuredBuffer();
    pBuffer->uiRefCount = 2;
    unsigned int uiElements = arRequest.ElementCount;
    pBuffer->pBuffer = 0;
    pBuffer->pShaderResource = 0;
    pBuffer->pUnorderedAccess = 0;
    pBuffer->pReadBackBuffer = 0;
    pBuffer->uiElements = uiElements;


    if (apSrcData)
    {
        unsigned int uiSize = arRequest.ElementCount * arRequest.ElementSize;
        void* pData = MemoryManager::Instance().Allocate(uiSize, 0, false);
        pRequest->StructuredBufferRequest.pSrcData = pData;
        memcpy_s(pData, uiSize, apSrcData, uiSize);
    }
    else
    {
        pRequest->StructuredBufferRequest.pSrcData = 0;
    }
    pRequest->StructuredBufferRequest.pBufferToProcess = pBuffer;

    unsigned __int64 uiIndex = (_InterlockedExchangeAdd64(&CurrentEventFlagIndex, 1) + 1) & 0xfff;
    BSEventFlag* pEvent = &pEventFlagsA[uiIndex];
    ResetEvent(pEvent->hEvent);
    pBuffer->pRequestEventToWait = pEvent;
    ++pBuffer->PendingRequests;
    pRequest->pEventFlag = pBuffer->pRequestEventToWait;
    RequestQueue.Add(pRequest);
    SetEvent(RequestAdded.hEvent);
    return pBuffer;
}
}   // namespace ns_BSD3DResourceCreator_AddStructuredBufferToCreate

// @f4 0x141d494b0
namespace ns_BSD3DResourceCreator_AddTextureToCreate {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

struct D3D11_SUBRESOURCE_DATA;
struct D3D11_TEXTURE2D_DESC;

namespace BSGraphics {
    // src: PC_PDB_2019 (class name).  Reasoned layout: the creation event and the pending-use count.
    class Texture {
    public:
        uint8_t pad00[0x20];
        void** pCreationEvent;            // 20
        uint8_t pad28[0x30 - 0x28];
        volatile long iPendingCount;      // 30
    };

    // src: PC_PDB_2019 (class and member names)
    class Renderer {
    public:
        void IncRef(Texture* apTexture);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;  // the renderer

namespace BSTLocklessQueue {
    // src: PC_PDB_2019 (class and member names)
    template <class T, unsigned int SIZE, unsigned int TYPE>
    class PtrMultiProdCons {
    public:
        T* Next();
        void Add(T* apItem);
    };
}

// src: PC_PDB_2019 (class and member names, layout)
class BSD3DResourceCreator {
public:
    // src: PC_PDB_2019 (struct and member names, layout)
    struct TextureCreationRequest {
        BSGraphics::Texture* pTexture;               // 00
        D3D11_SUBRESOURCE_DATA* pSubResourceData;    // 08
        D3D11_TEXTURE2D_DESC* pDesc;                 // 10
    };

    // src: PC_PDB_2019 (struct name).  Reasoned layout.
    struct Request {
        enum Type { kType_Texture = 3 };

        int eType;                       // 00
        void** pEvent;                   // 08
        uint8_t pad10[0x18 - 0x10];
        TextureCreationRequest kTexture; // 18
    };

    void AddTextureToCreate(const TextureCreationRequest& arRequest);

    uint8_t pad00000[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 0x2000, 1> PendingRequests;  // 38100
    uint8_t pad38101[0x48300 - 0x38101];
    BSTLocklessQueue::PtrMultiProdCons<Request, 0x2000, 1> FreeRequests;     // 48300
    uint8_t pad48301[0x99128 - 0x48301];
    void** pCreationEvents;            // 99128
    uint8_t pad99130[0x99148 - 0x99130];
    void* hFreeRequestSemaphore;       // 99148
    void* hRequestEvent;               // 99150
    volatile __int64 iEventIndex;      // 99158
};

// src: PC_PDB_2019 0x141d494b0
void BSD3DResourceCreator::AddTextureToCreate(const TextureCreationRequest& arRequest)
{
    WaitForSingleObject(hFreeRequestSemaphore, 0xffffffff);
    Request* pRequest = FreeRequests.Next();
    pRequest->eType = Request::kType_Texture;
    TextureCreationRequest& rTexture = pRequest->kTexture;
    rTexture.pTexture = arRequest.pTexture;
    rTexture.pSubResourceData = arRequest.pSubResourceData;
    rTexture.pDesc = arRequest.pDesc;
    BSGraphics_gRenderer.IncRef(arRequest.pTexture);
    BSGraphics::Texture* pTexture = arRequest.pTexture;
    const unsigned int uiIndex = static_cast<unsigned int>(_InterlockedIncrement64(&iEventIndex)) & 0xfff;
    void** pEvent = &pCreationEvents[uiIndex];
    ResetEvent(*pEvent);
    pTexture->pCreationEvent = pEvent;
    _InterlockedIncrement(&pTexture->iPendingCount);
    pRequest->pEvent = arRequest.pTexture->pCreationEvent;
    PendingRequests.Add(pRequest);
    SetEvent(hRequestEvent);
}
}   // namespace ns_BSD3DResourceCreator_AddTextureToCreate

// @f4 0x141d495a0
namespace ns_BSD3DResourceCreator_AddDeferredTextureCopy {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t m38100;
    char pad0[0x38100];
    int8_t pad38101[0x101ff];
    char m48300;
    bool pad48301[0x50e17];
    void* m99118;
    uint8_t pad99120[0x8];
    void** m99128;
    uint8_t pad99130[0x18];
    void* m99148;
    void* m99150;
    int64_t m99158;
};

struct Object2
{
    int32_t m0;
    void* __restrict m8;
    uint8_t pad4[0x4];
    void* m18;
    char pad10[0x8];
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    int m20;
};

struct Object4
{
    uint8_t pad0[0x20u];
    void* __restrict m20;
    bool pad28[0x8];
    uint32_t m30;
};

extern uint8_t BSGraphics_gRenderer[];

extern "C" __declspec(dllimport) int32_t __stdcall WaitForSingleObject(void* __restrict handle, uint32_t milliseconds) throw();
extern "C" __declspec(dllimport) uint32_t __stdcall ResetEvent(void* event);
extern "C" __declspec(dllimport) uint8_t __stdcall SetEvent(void* event) throw();
void BSGraphics_Renderer_IncRef_BSGraphics_Texture(void*, void*);
Object3* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_2(void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void*) throw();
void BSD3DResourceCreator_AddDeferredTextureCopy(Object* apArg1, Object4* apArg2, int32_t apArg3, void* apArg4)
{
    Object2* result2;
    auto t2 = apArg1->m99148;
    WaitForSingleObject((((t2))), 0xffffffffu);
    auto t4 = (int8_t*)apArg1;
    result2 = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator((t4) + 0x48300);
    (&result2->m0)[0] = 4;
    auto t1 = apArg1->m99118;
    Object3* __restrict result3 = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_2(((t1)));
    BSGraphics_Renderer_IncRef_BSGraphics_Texture(BSGraphics_gRenderer, apArg2);
    result3->m0 = apArg2;
    result3->m20 = (uint32_t)apArg3;
    (&result3->m18)[0] = apArg4;
    result3->m8 = 0;
    result3->m10 = 0;
    (&result2->m18)[0] = result3;
    int64_t exchangeResult;
    exchangeResult = _InterlockedExchangeAdd64(&apArg1->m99158, (int)1);
    void** eventArray;
    eventArray = apArg1->m99128;
    void** eventSlot = &eventArray[0xfff & (1 + exchangeResult)];
    ResetEvent(*eventSlot);
    (&apArg2->m20)[0] = (void*)eventSlot;
    _InterlockedIncrement((long*)&apArg2->m30);
    (&result2->m8)[0] = apArg2->m20;
    auto t5 = (uint8_t*)apArg1;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request((t5) + 0x38100, result2);
    auto t3 = apArg1->m99150;
    SetEvent((((t3))));
}
}   // namespace ns_BSD3DResourceCreator_AddDeferredTextureCopy

// @f4 0x141d496a0
namespace ns_BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

// What a request is made about.
struct RequestSubject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void** doneEvent;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    volatile long pendingRequests;
};

// One request handed to the worker.
struct Request {
    enum { Kind5 = 5 };

    uint32_t kind;
    uint32_t unk04;
    void** doneEvent;
    uint64_t unk10;
    RequestSubject* subject;
};

// The requests waiting for the worker.  Only its size is known: 0x10200 bytes of storage.
struct RequestQueue {
    void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(Request* request);

    uint64_t storage[0x2040];
};

// The requests that are free to use.  Only its size is known: 0x50E28 bytes of storage.
struct RequestPool {
    Request* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator();

    uint64_t storage[0xA1C5];
};

// The part of the service that comes before the queue; 0x38100 bytes that this function does not touch.
struct ServiceFirstPart {
    uint64_t storage[0x7020];
};

// A service that hands requests to a worker thread.
struct RequestService : ServiceFirstPart {
    enum { DoneEventCount = 0x1000, Forever = 0xFFFFFFFF };

    void BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(RequestSubject* subject);

    RequestQueue queue;
    RequestPool pool;
    void** doneEvents;
    uint64_t unk99130;
    uint64_t unk99138;
    uint64_t unk99140;
    void* freeRequestSignal;
    void* wakeEvent;
    volatile int64_t requestCounter;
};

// Queues a request of kind 5 about the subject: waits for a free request, gives it and the subject the next
// done-event in turn (reset first), counts the request on the subject, queues it and wakes the worker.
void RequestService::BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(RequestSubject* subject)
{
    WaitForSingleObject(freeRequestSignal, Forever);
    Request* request = pool.BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator();
    request->kind = Request::Kind5;
    request->subject = subject;

    void** doneEvent = &doneEvents[_InterlockedIncrement64(&requestCounter) & (DoneEventCount - 1)];
    ResetEvent(*doneEvent);
    subject->doneEvent = doneEvent;
    _InterlockedIncrement(&subject->pendingRequests);
    request->doneEvent = doneEvent;
    queue.BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(request);
    SetEvent(wakeEvent);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer

// @f4 0x141d49760
namespace ns_BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer {
struct Object;
struct Object2;
struct Object3;

extern "C" uint32_t (__stdcall *imp_WaitForSingleObject)(void*, int);
extern "C" int (__stdcall *imp_ResetEvent)(void*);
extern "C" int (__stdcall *imp_SetEvent)(void*);

void* BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void*);

struct Object
{
    uint8_t pad0[0x38100];
    unsigned char m38100;
    uint8_t pad38101[0x101ff];
    unsigned char m48300;
    uint8_t pad48301[0x50e27];
    void* m99128;
    uint8_t pad99130[0x18];
    void* m99148;
    void* m99150;
    volatile __int64 m99158;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x14];
    volatile long m44;
};

void BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer(Object* apArg1, Object3* apArg2)
{
    imp_WaitForSingleObject(apArg1->m99148, -1);
    Object2* result2 = (Object2*)BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(&apArg1->m48300);
    result2->m0 = 6;
    result2->m18 = apArg2;
    uint64_t ticket = (uint64_t)_InterlockedExchangeAdd64(&apArg1->m99158, 1);
    uint64_t nextIndex = ticket + 1;
    nextIndex &= 0xfff;
    void** eventSlot = (void**)apArg1->m99128 + nextIndex;
    imp_ResetEvent(*eventSlot);
    apArg2->m28 = eventSlot;
    _InterlockedIncrement(&apArg2->m44);
    result2->m8 = eventSlot;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&apArg1->m38100, result2);
    imp_SetEvent(apArg1->m99150);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer

// @f4 0x141d49820
namespace ns_BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Texture {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;                  // 0x00
        void* pTexture2D;               // 0x08
        void* pUAView;                  // 0x10
        void* pStreamData;              // 0x18
        void* pRequestEventToWait;      // 0x20
        char Header[8];                 // 0x28
        volatile long PendingRequests;  // 0x30
        char rest[0x40 - 0x34];
    };

    class Renderer
    {
    public:
        void IncRef(Texture* apTexture);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int B>
    class PtrMultiProdCons
    {
    public:
        void Add(T* item);
        T* Next();
        char data[0x100];
    };
}

class BSSemaphore
{
public:
    void* hSemaphore;
};

class BSEventFlag
{
public:
    void* hEvent;
};

class BSD3DResourceCreator
{
public:
    struct Request
    {
        uint32_t uiType;                // 0x00
        uint32_t pad04;
        BSEventFlag* pEventFlag;        // 0x08
        char pad10[8];
        BSGraphics::Texture* pTexture;  // 0x18
        char pad20[0x38 - 0x20];
    };

    void AddSRVToCreate(BSGraphics::Texture* apTexture);

    char pad000[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> RequestsToProcess;     // 0x38100
    char pad38200[0x48300 - 0x38200];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> FreeRequests;          // 0x48300
    char pad48400[0x99128 - 0x48400];
    BSEventFlag* pEventFlagsA;          // 0x99128
    char pad99130[0x99148 - 0x99130];
    BSSemaphore RequestAvailable;       // 0x99148
    BSEventFlag RequestAdded;           // 0x99150
    volatile int64_t CurrentEventFlagIndex;     // 0x99158
};

// src: PC_PDB_2019 0x141d49820
void BSD3DResourceCreator::AddSRVToCreate(BSGraphics::Texture* apTexture)
{
    BSGraphics_gRenderer.IncRef(apTexture);
    WaitForSingleObject(RequestAvailable.hSemaphore, 0xFFFFFFFF);
    Request* request = FreeRequests.Next();
    request->uiType = 7;
    request->pTexture = apTexture;
    uint64_t index = (uint64_t)(_InterlockedExchangeAdd64(&CurrentEventFlagIndex, 1) + 1) & 0xFFF;
    BSEventFlag* flag = &pEventFlagsA[index];
    ResetEvent(flag->hEvent);
    apTexture->pRequestEventToWait = flag;
    _InterlockedIncrement(&apTexture->PendingRequests);
    request->pEventFlag = flag;
    RequestsToProcess.Add(request);
    SetEvent(RequestAdded.hEvent);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Texture

// @f4 0x141d498e0
namespace ns_BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Texture {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38100];
    unsigned char m38100;
    uint8_t pad38101[0x101ff];
    unsigned char m48300;
    uint8_t pad48301[0x50e27];
    void* m99128;
    uint8_t pad99130[0x18];
    void* m99148;
    void* m99150;
    uint64_t m99158;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x8];
    int m30;
};

extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_IncRef_BSGraphics_Texture(void*, void*);
void* BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void*);
extern "C" __declspec(dllimport) void* __stdcall WaitForSingleObject(void*, int);
extern "C" __declspec(dllimport) void* __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) void __stdcall SetEvent(void*);

void BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Texture(Object* apArg1, Object3* apArg2)
{
    BSGraphics_Renderer_IncRef_BSGraphics_Texture(BSGraphics_gRenderer, apArg2);
    WaitForSingleObject(apArg1->m99148, -1);
    Object2* request = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(&apArg1->m48300);
    request->m0 = 8;
    request->m18 = apArg2;
    uint64_t index = _InterlockedExchangeAdd64((__int64*)&apArg1->m99158, 1);
    uint64_t slotIndex = (index + 1) & 0xfff;
    void** slots = (void**)apArg1->m99128;
    void* event = slots[slotIndex];
    ResetEvent(event);
    apArg2->m20 = &slots[slotIndex];
    _InterlockedIncrement((long*)&apArg2->m30);
    request->m8 = &slots[slotIndex];
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&apArg1->m38100, request);
    SetEvent(apArg1->m99150);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Texture

// @f4 0x141d499a0
namespace ns_BSD3DResourceCreator_AddBufferToRelease {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void* self, void* event);
extern "C" void BSD3DResourceCreator_ReleaseBufferRequested(void* self, void* param);

extern "C" void BSD3DResourceCreator_AddBufferToRelease(void* self, void* param)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (GetCurrentThreadId() != *reinterpret_cast<uint32_t*>(base + 0x40)) {
        WaitForSingleObject(*reinterpret_cast<void**>(base + 0x99148), 0xFFFFFFFF);
        void* event = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(base + 0x48300);
        *reinterpret_cast<uint32_t*>(event) = 9;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(event) + 8) = 0;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(event) + 0x18) = param;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(base + 0x38100, event);
        SetEvent(*reinterpret_cast<void**>(base + 0x99150));
        return;
    }
    BSD3DResourceCreator_ReleaseBufferRequested(self, param);
}
}   // namespace ns_BSD3DResourceCreator_AddBufferToRelease

// @f4 0x141d49a30
namespace ns_BSD3DResourceCreator_AddImmutableConstantBufferToRelease {
struct ImmutableConstantBufferVtbl
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct ImmutableConstantBuffer
{
    ImmutableConstantBufferVtbl* vtbl;
};

struct ResourceRequest
{
    int32_t type;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x8];
    ImmutableConstantBuffer* pBuffer;
};

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, int32_t milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
extern "C" __declspec(dllimport) uint32_t __stdcall SetEvent(void* handle);

extern "C" volatile int32_t BSGraphics_PresentBarrier;

extern "C" ResourceRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void* queue, ResourceRequest* request);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(void* allocator, void* memory);

class BSD3DResourceCreator
{
public:
    void AddImmutableConstantBufferToRelease(ImmutableConstantBuffer* apBuffer);

private:
    uint8_t pad0[0x40];
    uint32_t m_uiThreadId;
    uint8_t pad44[0x380bc];
    uint8_t RequestQueue;
    uint8_t pad38101[0x101ff];
    uint8_t RequestFreeList;
    uint8_t pad48301[0x50d87];
    void* ImmutableConstantBufferCacheAllocator;
    uint8_t pad99090[0xb8];
    void* RequestAvailable;
    void* RequestAdded;
};

void BSD3DResourceCreator::AddImmutableConstantBufferToRelease(ImmutableConstantBuffer* apBuffer)
{
    uint32_t threadId = GetCurrentThreadId();

    if (threadId != m_uiThreadId)
    {
        WaitForSingleObject(RequestAvailable, -1);
        ResourceRequest* pRequest = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(&RequestFreeList);
        pRequest->type = 0xa;
        pRequest->data = 0;
        pRequest->pBuffer = apBuffer;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&RequestQueue, pRequest);
        SetEvent(RequestAdded);
        return;
    }

    if (apBuffer->vtbl != 0)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->vtbl->vf2();
        apBuffer->vtbl = 0;
    }

    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(ImmutableConstantBufferCacheAllocator, apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_AddImmutableConstantBufferToRelease

// @f4 0x141d49b00
namespace ns_BSD3DResourceCreator_AddStructuredBufferToRelease {
extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId(void);
extern "C" __declspec(dllimport) uint32_t WaitForSingleObject(void* hHandle, uint32_t dwMilliseconds);
extern "C" __declspec(dllimport) int SetEvent(void* hEvent);

int BSD3DResourceCreator_ReleaseStructuredBufferRequested(char* self, void* arg);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(char* queue, void* message);
void* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(char* pool);

// Runs the request directly on the owning thread; any other thread queues a
// message for it and signals the event.
int BSD3DResourceCreator_AddStructuredBufferToRelease(char* self, void* arg)
{
    if (GetCurrentThreadId() != *(uint32_t*)(self + 0x40)) {
        WaitForSingleObject(*(void**)(self + 0x99148), 0xffffffff);

        uint32_t* message = (uint32_t*)BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(self + 0x48300);
        message[0] = 0xb;
        *(void**)(message + 2) = nullptr;
        *(void**)(message + 6) = arg;

        BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(self + 0x38100, message);

        return SetEvent(*(void**)(self + 0x99150));
    }

    return BSD3DResourceCreator_ReleaseStructuredBufferRequested(self, arg);
}
}   // namespace ns_BSD3DResourceCreator_AddStructuredBufferToRelease

// @f4 0x141d49b90
namespace ns_BSD3DResourceCreator_AddTextureToRelease {
struct QueueEntry
{
    uint32_t type;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

struct Queue
{
    uint8_t unk000[0x40];
    uint32_t ownerThreadId;
    uint8_t unk044[0x380bc];
    uint8_t queue38100[0x10200];
    uint8_t unk48300[0x50e48];
    HANDLE waitHandle;
    HANDLE signalEvent;
};


QueueEntry* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void* queue, QueueEntry* entry);
void BSD3DResourceCreator_ReleaseTextureRequested(Queue* queue, void* payload);

void BSD3DResourceCreator_AddTextureToRelease(Queue* queue, void* payload)
{
    if (GetCurrentThreadId() != queue->ownerThreadId)
    {
        WaitForSingleObject(queue->waitHandle, 0xFFFFFFFF);
        QueueEntry* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(queue->unk48300);
        entry->type = 0xc;
        entry->unk08 = 0;
        entry->payload = payload;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(queue->queue38100, entry);
        SetEvent(queue->signalEvent);
        return;
    }

    BSD3DResourceCreator_ReleaseTextureRequested(queue, payload);
}
}   // namespace ns_BSD3DResourceCreator_AddTextureToRelease

// @f4 0x141d49c20
namespace ns_BSD3DResourceCreator_AddDeferredTextureCopyToRelease {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void* self, void* item);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Event {
    uint32_t type;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void BSD3DResourceCreator_AddDeferredTextureCopyToRelease(uint8_t* self, uint64_t param)
{
    void* waitHandle = *reinterpret_cast<void**>(self + 0x99148);
    WaitForSingleObject(waitHandle, 0xFFFFFFFF);
    Event* evt = static_cast<Event*>(BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(self + 0x48300));
    evt->type = 0xD;
    evt->unk08 = 0;
    evt->unk18 = param;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(self + 0x38100, evt);
    void* setHandle = *reinterpret_cast<void**>(self + 0x99150);
    SetEvent(setHandle);
}
}   // namespace ns_BSD3DResourceCreator_AddDeferredTextureCopyToRelease

// @f4 0x141d49c90
namespace ns_BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer {
struct Object;
struct Result1;

struct Member38100_Object
{
	char data[0x10200];
};

struct Member48300_Object
{
	char data[0x50e48];
};

struct Object
{
	char pad00[0x38100];
	Member38100_Object k38100;
	Member48300_Object k48300;
	unsigned __int64 u99148;
	unsigned __int64 u99150;
};

struct Result1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
Result1* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void*, Result1*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(Object* apThis, unsigned __int64 auiArg1)
{
	WaitForSingleObject((void*)apThis->u99148, (unsigned int)auiArg1 | 0xffffffff);
	Result1* r1 = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(&apThis->k48300);
	r1->u0 = 0xe;
	r1->u8 = 0;
	r1->u18 = auiArg1;
	BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&apThis->k38100, r1);
	SetEvent((void*)apThis->u99150);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer

// @f4 0x141d49d00
namespace ns_BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct JobTarget;

struct GeometryJob
{
    uint32_t operation;
    void* completion;
    void* context;
    JobTarget* target;
};

struct __declspec(align(128)) QueueCursor
{
    uint32_t position;
};

struct GeometryJobQueue
{
    GeometryJob* slots[8192];
    QueueCursor read;
    QueueCursor released;
    QueueCursor committed;
    QueueCursor write;
};

struct GeometryWorker
{
    uint8_t jobPool[0x38100];
    GeometryJobQueue pendingJobs;
    GeometryJobQueue freeJobs;
    uint8_t workerState[0x40c48];
    void* availableJobs;
    void* readyEvent;

    int BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(JobTarget* target);
};

GeometryJob* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(GeometryJobQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(GeometryJobQueue* queue, GeometryJob* job);

int GeometryWorker::BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(JobTarget* target)
{
    WaitForSingleObject(availableJobs, 0xffffffffUL);
    GeometryJob* job = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(&freeJobs);
    job->operation = 15;
    job->completion = 0;
    job->target = target;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&pendingJobs, job);
    return SetEvent(readyEvent);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer

// @f4 0x141d49d70
namespace ns_BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Texture {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void* self);
extern "C" void BSGraphics_Renderer_IncRef_BSGraphics_Texture(void* self, void* param);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void* self, void* param);
extern "C" void* BSGraphics_gRenderer;

struct BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Texture_Struct {
    uint8_t unk00000[0x38100];
    uint8_t unk38100[0x10200];
    uint8_t unk48300[0x50E48];
    void* unk99148;
    void* unk99150;
};

extern "C" void BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Texture(BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Texture_Struct* self, void* param)
{
    WaitForSingleObject(self->unk99148, 0xFFFFFFFF);
    uint8_t* p = reinterpret_cast<uint8_t*>(BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(reinterpret_cast<uint8_t*>(self) + 0x48300));
    *reinterpret_cast<uint32_t*>(p) = 0x10;
    *reinterpret_cast<uint64_t*>(p + 8) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x18) = reinterpret_cast<uint64_t>(param);
    BSGraphics_Renderer_IncRef_BSGraphics_Texture(&BSGraphics_gRenderer, param);
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(reinterpret_cast<uint8_t*>(self) + 0x38100, p);
    SetEvent(self->unk99150);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Texture

// @f4 0x141d49e00
namespace ns_BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Texture {
struct Object;
struct Result1;

struct Member38100_Object
{
	char data[0x10200];
};

struct Member48300_Object
{
	char data[0x50e48];
};

struct Object
{
	char pad00[0x38100];
	Member38100_Object k38100;
	Member48300_Object k48300;
	unsigned __int64 u99148;
	unsigned __int64 u99150;
};

struct Result1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern char BSGraphics_gRenderer[];
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
Result1* BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(void*);
void BSGraphics_Renderer_IncRef_BSGraphics_Texture(void*, unsigned __int64);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void*, Result1*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Texture(Object* apThis, unsigned __int64 auiArg1)
{
	WaitForSingleObject((void*)apThis->u99148, (unsigned int)auiArg1 | 0xffffffff);
	Result1* r1 = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(&apThis->k48300);
	r1->u0 = 0x11;
	r1->u8 = 0;
	r1->u18 = auiArg1;
	BSGraphics_Renderer_IncRef_BSGraphics_Texture(BSGraphics_gRenderer, auiArg1);
	BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(&apThis->k38100, r1);
	SetEvent((void*)apThis->u99150);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Texture

// @f4 0x141d49e90
namespace ns_BSD3DResourceCreator_FrameUpdate {
extern void* imp_Sleep;

struct ID3D11DeviceContext;

namespace BSGraphics
{
    class Buffer;
}

struct SpinLockField
{
    volatile long value;
};

class BSD3DResourceCreator
{
public:
    uint8_t pad00[0x99130];
    BSGraphics::Buffer* pIssueCopyHead;
    BSGraphics::Buffer** ppIssueCopyTail;
    uint8_t pad99140[0x20];
    SpinLockField IssueCopyLock;

    void FrameUpdate(ID3D11DeviceContext* apContext);

private:
    void FlushCommands(BSGraphics::Buffer* head, ID3D11DeviceContext* context);
    void ProcessDeferredTextureCopies(ID3D11DeviceContext* context);
};

// src: PC_PDB_2019 0x141d49e90
void BSD3DResourceCreator::FrameUpdate(ID3D11DeviceContext* apContext)
{
    SpinLockField* lock = &IssueCopyLock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock->value, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            ((void (__stdcall *)(uint32_t))imp_Sleep)(0);
        }
        else
        {
            ((void (__stdcall *)(uint32_t))imp_Sleep)(1);
        }
    }
    _mm_mfence();

    BSGraphics::Buffer** tail = &pIssueCopyHead;
    ppIssueCopyTail = tail;
    BSGraphics::Buffer* head = *tail;
    *tail = 0;

    if (lock)
    {
        _mm_mfence();
        _InterlockedExchange(&lock->value, 0);
    }

    FlushCommands(head, apContext);
    ProcessDeferredTextureCopies(apContext);
}
}   // namespace ns_BSD3DResourceCreator_FrameUpdate

// @f4 0x141d49f40
namespace ns_BSD3DResourceCreator_Flush {
struct Queue
{
    uint8_t pad00[0x99130];
    void* head;                 // 0x99130
    void** owner;               // 0x99138
    uint8_t pad99140[0x99160 - 0x99140];
    volatile long lock;         // 0x99160

    void BSD3DResourceCreator_Flush(void* arg);
};

void BSD3DResourceCreator_FlushCommands(Queue* queue, void* item, void* arg);

void Queue::BSD3DResourceCreator_Flush(void* arg)
{
    void** slot = &head;
    if (*slot)
    {
        bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
        if (locked)
        {
            _mm_mfence();
            void* item = *slot;
            owner = slot;
            *slot = 0;
            _mm_mfence();
            _InterlockedExchange(&lock, 0);
            BSD3DResourceCreator_FlushCommands(this, item, arg);
        }
    }
}
}   // namespace ns_BSD3DResourceCreator_Flush

// @f4 0x141d49fa0
namespace ns_BSD3DResourceCreator_ThreadProc {
typedef void *HANDLE;
struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct D3D11_SUBRESOURCE_DATA;
struct D3D11_TEXTURE2D_DESC;
struct ID3D11Device {
  struct Methods {
    void *unknown[5];
    long (*CreateTexture2D)(ID3D11Device *, D3D11_TEXTURE2D_DESC *,
                            D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    void *otherCreate[2];
    long (*CreateShaderResourceView)(ID3D11Device *, ID3D11Texture2D *,
                                     const void *, ID3D11ShaderResourceView **);
  } *methods;
};
extern "C" {
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(HANDLE, unsigned long, int);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) int __stdcall SetEvent(HANDLE);
__declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE, long, long *);
}
extern ID3D11Device *BSGraphics_pDevice, *pDeviceProxy_2;
extern volatile int BSGraphics_PresentBarrier;
namespace BSGraphics {
class Buffer;
class Texture {
public:
  void *pData;
  ID3D11Texture2D *pTexture;
  ID3D11ShaderResourceView *pSRView;
  char headerState[24];
  long uiPendingRequests;
  unsigned uiRefCount;
};
struct DeferredTextureCopyInfo;
class Renderer {
public:
  void DecRef(Texture *);
};
void RegisterD3DTexture(ID3D11Texture2D *);
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
struct BSEventFlag {
  HANDLE event;
};
class BSD3DResourceCreator;
struct DeferredRequestQueue;
class BSD3DResourceCreator {
public:
  struct BufferCreationRequest;
  struct StructuredBufferCreationRequest;
  struct TextureCreationRequest {
    BSGraphics::Texture *pTexture;
    D3D11_SUBRESOURCE_DATA *pInitialData;
    D3D11_TEXTURE2D_DESC *pDesc;
  };
  struct Request {
    enum Type : unsigned {
      CreateBuffer,
      Unused,
      CreateStructuredBuffer,
      CreateTexture,
      DeferredCopy,
      BufferSRV,
      BufferUAV,
      TextureSRV,
      TextureView
    } type;
    BSEventFlag *pEvent;
    Request *pNext;
    union {
      TextureCreationRequest texture;
      BSGraphics::Buffer *pBuffer;
      BSGraphics::DeferredTextureCopyInfo *pCopy;
    } data;
  };
  char threadAndCache[0x100 - sizeof(void *)];
  struct {
    char active[0x48200];
    char recycled[0x10400];
  } ResourceRequestQueue;
  struct {
    char active[0x400];
    char recycled[0x600];
  } EscalatedResourceQueue;
  char caches[0x99148 - 0x59100];
  HANDLE RequestAvailable;
  BSEventFlag RequestAdded;
  unsigned __int64 CurrentEventFlagIndex;
  unsigned IssueCopyLock, CopyBufferPos;
  volatile bool bRunThread, bActive;
  virtual unsigned ThreadProc();

private:
  void ConsumeRequestQueue(DeferredRequestQueue &);
  void CreateBufferRequested(BufferCreationRequest &);
  void CreateStructuredBufferRequested(StructuredBufferCreationRequest &);
  void CreateDeferredTextureCopyRequested(
      BSGraphics::DeferredTextureCopyInfo *__restrict);
  void CreateSRVRequested(BSGraphics::Buffer *__restrict);
  void CreateUAVRequested(BSGraphics::Buffer *__restrict);
  void CreateSRVRequested(BSGraphics::Texture *__restrict);
};
struct DeferredRequestQueue {
  BSD3DResourceCreator::Request *pHead;
  BSD3DResourceCreator::Request **ppTail;
  DeferredRequestQueue() : pHead(0), ppTail(&pHead) {}
};
extern void *BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator_2(void *);
extern void EscalateRequest_BSD3DResourceCreator(void *, DeferredRequestQueue &);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_ResourceToEscalatePriority(void *, void *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(void *, void *);
// src: PC_PDB_2019 0x141d49fa0
unsigned BSD3DResourceCreator::ThreadProc() {
  while (bRunThread) {
    WaitForSingleObjectEx(RequestAdded.event, ~0ul, false);
    pDeviceProxy_2 = BSGraphics_pDevice;
    DeferredRequestQueue pdeferredRequestQueue;
    ConsumeRequestQueue(pdeferredRequestQueue);
    while (pdeferredRequestQueue.pHead) {
      void *escalation = BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator_2(EscalatedResourceQueue.active);
      if (escalation) {
        ConsumeRequestQueue(pdeferredRequestQueue);
        EscalateRequest_BSD3DResourceCreator(escalation, pdeferredRequestQueue);
        BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_ResourceToEscalatePriority(EscalatedResourceQueue.recycled, escalation);
      }
      Request *request = pdeferredRequestQueue.pHead;
      pdeferredRequestQueue.pHead = request->pNext;
      switch (request->type) {
      case Request::CreateBuffer:
        CreateBufferRequested(
            reinterpret_cast<BufferCreationRequest &>(request->data));
        break;
      case Request::CreateTexture: {
        BSGraphics::Texture *texture = request->data.texture.pTexture;
        if (texture->uiRefCount > 1) {
          while (BSGraphics_PresentBarrier)
            Sleep(1);
          pDeviceProxy_2->methods->CreateTexture2D(
              pDeviceProxy_2, request->data.texture.pDesc,
              request->data.texture.pInitialData, &texture->pTexture);
          BSGraphics::RegisterD3DTexture(texture->pTexture);
        }
        _InterlockedDecrement(&texture->uiPendingRequests);
        BSGraphics_gRenderer.DecRef(texture);
        break;
      }
      case Request::CreateStructuredBuffer:
        CreateStructuredBufferRequested(
            reinterpret_cast<StructuredBufferCreationRequest &>(request->data));
        break;
      case Request::DeferredCopy:
        CreateDeferredTextureCopyRequested(request->data.pCopy);
        break;
      case Request::BufferSRV:
        CreateSRVRequested(request->data.pBuffer);
        break;
      case Request::BufferUAV:
        CreateUAVRequested(request->data.pBuffer);
        break;
      case Request::TextureSRV:
        CreateSRVRequested(request->data.texture.pTexture);
        break;
      case Request::TextureView: {
        BSGraphics::Texture *texture = request->data.texture.pTexture;
        if (!texture->pSRView && texture->uiRefCount > 1) {
          while (BSGraphics_PresentBarrier)
            Sleep(1);
          pDeviceProxy_2->methods->CreateShaderResourceView(
              pDeviceProxy_2, texture->pTexture, 0, &texture->pSRView);
        }
        _InterlockedDecrement(&texture->uiPendingRequests);
        BSGraphics_gRenderer.DecRef(texture);
        break;
      }
      }
      if (request->pEvent)
        SetEvent(request->pEvent->event);
      BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(ResourceRequestQueue.recycled, request);
      ReleaseSemaphore(RequestAvailable, 1, 0);
    }
  }
  bActive = false;
  return 0;
}
}   // namespace ns_BSD3DResourceCreator_ThreadProc
