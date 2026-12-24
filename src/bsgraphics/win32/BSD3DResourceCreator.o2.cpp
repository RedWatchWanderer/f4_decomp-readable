// Functions of bsgraphics/win32/BSD3DResourceCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <d3d11.h>
#include "MemoryManager.h"
#include <string.h>
#include <emmintrin.h>

// @f4 0x141d4a270
namespace ns_BSD3DResourceCreator_GetRequest {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(uint64_t);

uint64_t BSD3DResourceCreator_GetRequest(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x99148);
    static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<void*>(value1), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu))));
    return BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(arg1 + 0x48300);
}
}   // namespace ns_BSD3DResourceCreator_GetRequest

// @f4 0x141d4a2a0
namespace ns_BSD3DResourceCreator_ConsumeRequestQueue {
// src: PC_PDB_2019 0x141d4a2a0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall SetEvent(void* handle);

extern "C" volatile int BSGraphics_PresentBarrier;

namespace BSGraphics
{
    class Buffer;
    class Texture;
    struct ImmutableConstantBuffer;
    class StructuredBuffer;
    struct DeferredTextureCopyInfo;
}

namespace BSTLocklessQueue
{
    template <class T, unsigned N, unsigned M>
    struct PtrMultiProdCons
    {
        T* Next();
        void Add(T* item);
    };
}

struct DeferredRequestQueue;

struct BSD3DResourceCreator
{
    struct RefCounted
    {
        virtual void first() = 0;
        virtual void second() = 0;
        virtual void Release() = 0;
    };

    struct ViewPair
    {
        RefCounted* srv;
        unsigned char reserved0[8];
        RefCounted* uav;
    };

    struct EventFlag
    {
        void* handle;
    };

    struct BufferCreationRequest
    {
        unsigned char reserved[0x18];
    };

    struct Request
    {
        unsigned int type;
        unsigned char reserved0[4];
        EventFlag* eventFlag;
        Request* next;
        union
        {
            void* resource;
            ViewPair* views;
            BufferCreationRequest creation;
        } data;
    };

private:
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& request);
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer* __restrict pBuffer);
    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict pBuffer);
    void ReleaseTextureRequested(BSGraphics::Texture* __restrict pTexture);
    void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* __restrict pCopy);
    static void ReleaseSRVRequested(BSGraphics::Buffer* __restrict pBuffer);
    static void ReleaseUAVRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue);

public:
    char reserved0[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestQueue;
    char reserved1[0x48300 - 0x38100 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestPool;
    char reserved2[0x99148 - 0x48300 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    void* requestAvailable;
    char reserved3[0x400];
};

struct DeferredRequestQueue
{
    BSD3DResourceCreator::Request* pdeferredRequestHead;
    BSD3DResourceCreator::Request** ppdeferredRequestTail;
};

static_assert(offsetof(BSD3DResourceCreator, requestQueue) == 0x38100, "request queue offset");
static_assert(offsetof(BSD3DResourceCreator, requestPool) == 0x48300, "request pool offset");
static_assert(offsetof(BSD3DResourceCreator, requestAvailable) == 0x99148, "semaphore offset");
static_assert(offsetof(BSD3DResourceCreator::Request, eventFlag) == 8, "event flag offset");
static_assert(offsetof(BSD3DResourceCreator::Request, next) == 0x10, "next offset");
static_assert(offsetof(BSD3DResourceCreator::Request, data) == 0x18, "data offset");

void BSD3DResourceCreator::ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue)
{
    while (Request* request = requestQueue.Next())
    {
        switch (request->type)
        {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            *apDeferredRequestQueue.ppdeferredRequestTail = request;
            apDeferredRequestQueue.ppdeferredRequestTail = &request->next;
            request->next = 0;
            continue;
        case 1:
            CreateImmutableConstantBufferRequested(request->data.creation);
            break;
        case 9:
            ReleaseBufferRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 10:
            ReleaseImmutableConstantBufferRequested(static_cast<BSGraphics::ImmutableConstantBuffer*>(request->data.resource));
            break;
        case 11:
            ReleaseStructuredBufferRequested(static_cast<BSGraphics::StructuredBuffer*>(request->data.resource));
            break;
        case 12:
            ReleaseTextureRequested(static_cast<BSGraphics::Texture*>(request->data.resource));
            break;
        case 13:
            ReleaseDeferredTextureCopy(static_cast<BSGraphics::DeferredTextureCopyInfo*>(request->data.resource));
            break;
        case 14:
            ReleaseSRVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 15:
            ReleaseUAVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 16:
        {
            ViewPair* views = request->data.views;
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            views->srv->Release();
            views->srv = 0;
            break;
        }
        case 17:
        {
            ViewPair* views = request->data.views;
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            views->uav->Release();
            views->uav = 0;
            break;
        }
        default:
            break;
        }

        if (request->eventFlag)
            SetEvent(request->eventFlag->handle);
        requestPool.Add(request);
        ReleaseSemaphore(requestAvailable, 1, 0);
    }
}
}   // namespace ns_BSD3DResourceCreator_ConsumeRequestQueue

// @f4 0x141d4a4c0
namespace ns_BSD3DResourceCreator_AddRequestToQueue {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(uint64_t);

uint32_t BSD3DResourceCreator_AddRequestToQueue(uint64_t arg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request((arg1 + 0x38100));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x99150);
    return static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value2)));
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToQueue

// @f4 0x141d4a4f0
namespace ns_BSD3DResourceCreator_CreateBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141d4a4f0 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

struct _GUID;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

// src: PDB 1.10.155 (enumeration D3D11_USAGE)
enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

// src: PDB 1.10.155 (enumeration D3D11_BIND_FLAG: the enumerators the code passes)
enum D3D11_BIND_FLAG
{
    D3D11_BIND_VERTEX_BUFFER = 1,
    D3D11_BIND_INDEX_BUFFER = 2,
    D3D11_BIND_SHADER_RESOURCE = 8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

// src: PDB 1.10.155 (enumerations D3D11_CPU_ACCESS_FLAG and D3D11_RESOURCE_MISC_FLAG: the enumerators the
// code passes)
enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000
};
enum D3D11_RESOURCE_MISC_FLAG
{
    D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS = 0x20
};

// src: PDB 1.10.155 (struct D3D11_SUBRESOURCE_DATA, the size, 0x10)
struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;
    unsigned int SysMemPitch;
    unsigned int SysMemSlicePitch;
};

// src: PDB 1.10.155 (struct D3D11_BUFFER_DESC, the size, 0x18)
struct D3D11_BUFFER_DESC
{
    unsigned int ByteWidth;
    D3D11_USAGE Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
    unsigned int StructureByteStride;
};

// src: PDB 1.10.155 (struct ID3D11Device: virtual slots 0 to 3, the size, 0x8)
struct ID3D11Device
{
    virtual long QueryInterface(const _GUID& arGuid, void** apObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* apDesc, const D3D11_SUBRESOURCE_DATA* apInitialData,
                              ID3D11Buffer** appBufferCreated);
};

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// Decrement and its parameter names; the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    unsigned int Decrement();

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, Sleep and its member at its offset, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word (flag-only header)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (base, the size, 0x50; virtual slots 0 and 1)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};

namespace BSGraphics
{
    struct ImmutableConstantBuffer;

    // src: PDB 1.10.155 (members, the size, 0x50)
    class Buffer
    {
    public:
        Buffer();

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
        unsigned char unknown04f;
    };

    // src: PDB 1.10.155 (base class BSGraphics::Buffer; the copies are for DecRef's call site)
    class VertexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class IndexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class ByteBuffer : public Buffer
    {
    };

    // src: PDB 1.10.155 (members used, DecRef with its parameters, the size, 0x25d0)
    class Renderer
    {
    public:
        void DecRef(VertexBuffer* apVB);
        void DecRef(IndexBuffer* apIB);
        void DecRef(ByteBuffer* apBuffer);

        unsigned char unknown000[0x25d0];
    };
}

extern volatile unsigned int BSGraphics_PresentBarrier;  // BSGraphics::PresentBarrier (src: PDB 1.10.155)

// src: PDB 1.10.155 (the anonymous-namespace class DeviceProxy, operator-> and member pDevice, size 0x8; the
// global is read through its placeholder because the shared map does not name it)
namespace
{
    // src: PDB 1.10.155 (class DeviceProxy)
    class DeviceProxy
    {
    public:
        ID3D11Device* operator->() const
        {
            while (BSGraphics_PresentBarrier != 0)
            {
                Sleep(1);
            }
            return pDevice;
        }

        ID3D11Device* pDevice;
    };
}
extern DeviceProxy pDeviceProxy_2;  // pDeviceProxy (src: PDB 1.10.155)
extern BSGraphics::Renderer BSGraphics_gRenderer;    // BSGraphics::gRenderer (src: PDB 1.10.155)

// src: PDB 1.10.155 (base, the nested BufferAllocator with AllocateFor and its parameter, the nested
// BufferCreationRequest and the enumeration ResourceType, virtual slots 0 and 1, the members used at
// their offsets, the size, 0x99180; untouched ranges are gaps named by their offset)
class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
        VertexBuffer = 0,
        IndexBuffer = 1,
        ByteBuffer = 2,
        ImmutableConstantBuffer = 3,
        DynamicVertexBuffer = 4
    };

    struct BufferCreationRequest
    {
        // src: PDB 1.10.155 (the overlay of pBufferToProcess and pImmutableConstantBufferToProcess, size 8: the member this function uses and a gap at the overlay's size)
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            unsigned char unknown000[0x8];
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
        unsigned char unknown011[0x7];
    };

    class BufferAllocator
    {
    public:
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);

        unsigned char unknown000[0x9c8];
    };

    BSD3DResourceCreator();

    virtual ~BSD3DResourceCreator();

    void CreateBufferRequested(BufferCreationRequest& arRequestData);

    unsigned char unknown050[0x990d0];
    BufferAllocator* pBufferAllocator;     // 99120
    BSEventFlag* pEventFlagsA;             // 99128
    BSGraphics::Buffer* pIssueCopyHead;    // 99130
    BSGraphics::Buffer** ppIssueCopyTail;  // 99138
    unsigned char unknown99140[0x20];
    BSNonReentrantSpinLock IssueCopyLock;  // 99160
    unsigned char unknown99164[0x1c];
};

// src: PC_PDB_2019 0x141d4a4f0
void BSD3DResourceCreator::CreateBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::Buffer* pBuffer = arRequestData.pBufferToProcess;  // Q14: the buffer pointer, kept for the bytes (the PDB lists no such local; reading the member at each use the target DIFFERS, 475 B against 479)

    if (pBuffer->uiRefCount > 1)
    {
        if (arRequestData.TypeToCreate == DynamicVertexBuffer || arRequestData.bBypassHeap ||
            !pBufferAllocator->AllocateFor(pBuffer))
        {
            D3D11_BUFFER_DESC bufferdesc = {};
            bufferdesc.ByteWidth = pBuffer->uiMaxDataSize;
            switch (arRequestData.TypeToCreate)
            {
            case VertexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case IndexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case ByteBuffer:
                bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case DynamicVertexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DYNAMIC;
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
                bufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
                break;
            }

            pDeviceProxy_2->CreateBuffer(&bufferdesc, 0, &pBuffer->pBuffer);
        }

        if (pBuffer->pData)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&pBuffer->uiRefCount));
            {
                BSAutoLock<BSNonReentrantSpinLock> autoLock(IssueCopyLock);
                *ppIssueCopyTail = pBuffer;
                ppIssueCopyTail = &pBuffer->pNext;
                pBuffer->pNext = 0;
            }
        }
    }

    pBuffer->PendingRequests.Decrement();
    switch (arRequestData.TypeToCreate)
    {
    case VertexBuffer:
    case DynamicVertexBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::VertexBuffer*>(pBuffer));
    case IndexBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::IndexBuffer*>(pBuffer));
    case ByteBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::ByteBuffer*>(pBuffer));
    }
}
}   // namespace ns_BSD3DResourceCreator_CreateBufferRequested

// @f4 0x141d4a6e0
namespace ns_BSD3DResourceCreator_CreateImmutableConstantBufferRequested {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence
extern ID3D11Device* pDeviceProxy_2;   // pDeviceProxy (anonymous namespace)
extern volatile int BSGraphics_PresentBarrier;             // meaning unknown: device calls wait while it is set


class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSThread
{
public:
    virtual ~BSThread();

protected:
    virtual unsigned int ThreadProc() = 0;

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};

class BSSemaphore
{
public:
    HANDLE hSemaphore;   // name is a guess
};

class BSEventFlag
{
public:
    HANDLE hEvent;
};

template <class T> struct BSTAtomicValue;

template <> struct BSTAtomicValue<unsigned int>
{
    BSTAtomicValue() : value(0) {}

    unsigned int value;   // name is a guess
};

template <> struct BSTAtomicValue<unsigned __int64>
{
    BSTAtomicValue() : value(0) {}

    unsigned __int64 value;   // name is a guess
};

class BSNonReentrantSpinLock
{
public:
    unsigned int uiLockCount;   // name is a guess
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    struct DeferredTextureCopyInfo;
    struct ResourceCacheAllocator;

    class StructuredBuffer;

    struct ImmutableConstantBuffer
    {
        ID3D11Buffer* pBuffer;
        void* pSrcData;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int RefCount;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int SIZE, class Allocator, class Lock> class TLockingUserPool
    {
    public:
        void Deallocate(void* pMemory);
    };
}

namespace BSGraphics
{
    template <class T> class ResourceCache
    {
    public:
        // Storage for the pool object that Init builds in place.
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        void* pPool;            // name is a guess: the pool built in the storage above
    };
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUnknownA;   // meaning unknown: queue of filled entries
        Ptr kUnknownB;   // meaning unknown: queue of free entries
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };

    template <class T, unsigned int N> class PtrSingleProdCons
    {
    public:
        T* apTable[N];
        __declspec(align(128)) volatile unsigned int uiHead;   // name is a guess
        __declspec(align(128)) volatile unsigned int uiTail;   // name is a guess
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
    };

    struct BufferCreationRequest
    {
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            BSGraphics::ImmutableConstantBuffer* pImmutableConstantBufferToProcess;
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
    };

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
        unsigned int uiRequestKind;             // name is a guess: 1 constant buffer, 2 structured buffer
        BSEventFlag* pEventToSignal;            // name is a guess
        uint64_t uiUnknown10;                   // meaning unknown
        union
        {
            BufferCreationRequest kBufferRequest;                       // name is a guess
            StructuredBufferCreationRequest kStructuredBufferRequest;   // name is a guess
        };
    };

    struct ResourceToEscalatePriority
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    class BufferAllocator;


private:
    virtual unsigned int ThreadProc();
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData);

public:
    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;
    BSTLocklessQueue::ObjMultiProdCons<Request, 4096, 1> ResourceRequestQueue;
    BSTLocklessQueue::ObjMultiProdCons<ResourceToEscalatePriority, 32, 1> EscalatedResourceQueue;
    BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768> DeferredTextureCopyQueue;
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;
    BufferAllocator* pBufferAllocator;
    BSEventFlag* pEventFlagsA;
    BSGraphics::Buffer* pIssueCopyHead;
    BSGraphics::Buffer** ppIssueCopyTail;
    ID3D11Buffer* pCopyBuffer;
    BSSemaphore RequestAvailable;
    BSEventFlag RequestAdded;
    BSTAtomicValue<unsigned __int64> CurrentEventFlagIndex;
    BSNonReentrantSpinLock IssueCopyLock;
    unsigned int CopyBufferPos;
    volatile bool bRunThread;
    volatile bool bActive;
};

// src: PC_PDB_2019 0x141d4a6e0
void BSD3DResourceCreator::CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::ImmutableConstantBuffer* pBuffer = arRequestData.pImmutableConstantBufferToProcess;
    if (pBuffer->RefCount > 1)
    {
        D3D11_BUFFER_DESC desc;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        desc.ByteWidth = arRequestData.DataSize;

        D3D11_SUBRESOURCE_DATA srd;
        srd.pSysMem = pBuffer->pSrcData;
        srd.SysMemPitch = arRequestData.DataSize;

        while (BSGraphics_PresentBarrier)
            Sleep(1);
        pDeviceProxy_2->CreateBuffer(&desc, &srd, &pBuffer->pBuffer);
    }

    MemoryManager::GetSingleton().Deallocate(pBuffer->pSrcData, false);
    _InterlockedDecrement(reinterpret_cast<long*>(&pBuffer->PendingRequests.value));
    if (_InterlockedDecrement(reinterpret_cast<long*>(&pBuffer->RefCount)) == 0)
    {
        pBuffer->pSrcData = NULL;
        ID3D11Buffer* pD3DBuffer = pBuffer->pBuffer;
        if (pD3DBuffer)
        {
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            pD3DBuffer->Release();
            pBuffer->pBuffer = NULL;
        }
        typedef BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(BSGraphics::ImmutableConstantBuffer), BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
        static_cast<Pool*>(ImmutableConstantBufferCache.pPool)->Deallocate(pBuffer);
    }
    else
    {
        pBuffer->pSrcData = NULL;
    }
}

static_assert(offsetof(BSD3DResourceCreator, ImmutableConstantBufferCache) == 626760, "ImmutableConstantBufferCache offset");
static_assert(sizeof(BSGraphics::ImmutableConstantBuffer) == 32, "ImmutableConstantBuffer size");
}   // namespace ns_BSD3DResourceCreator_CreateImmutableConstantBufferRequested

// @f4 0x141d4a800
namespace ns_BSD3DResourceCreator_CreateStructuredBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

enum D3D11_USAGE {
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

enum D3D11_BIND_FLAG {
    D3D11_BIND_SHADER_RESOURCE = 0x8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

enum D3D11_CPU_ACCESS_FLAG {
    D3D11_CPU_ACCESS_WRITE = 0x10000,
    D3D11_CPU_ACCESS_READ = 0x20000
};

enum D3D11_RESOURCE_MISC_FLAG {
    D3D11_RESOURCE_MISC_BUFFER_STRUCTURED = 0x40
};

struct D3D11_BUFFER_DESC {
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct D3D11_SUBRESOURCE_DATA {
    const void* pSysMem;
    uint32_t SysMemPitch;
    uint32_t SysMemSlicePitch;
};

struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct D3D11_UNORDERED_ACCESS_VIEW_DESC;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

struct ID3D11Device {
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Buffer** ppBuffer) = 0;
    virtual void CreateTexture1D() = 0;
    virtual void CreateTexture2D() = 0;
    virtual void CreateTexture3D() = 0;
    virtual long CreateShaderResourceView(ID3D11Buffer* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppSRView) = 0;
    virtual long CreateUnorderedAccessView(ID3D11Buffer* pResource, const D3D11_UNORDERED_ACCESS_VIEW_DESC* pDesc, ID3D11UnorderedAccessView** ppUAView) = 0;
};

struct ComputeBuffer {
    ID3D11Buffer* d3dBuffer;
    ID3D11ShaderResourceView* srv;
    ID3D11UnorderedAccessView* uav;
    ID3D11Buffer* stagingBuffer;
    uint8_t pad20[0x10];
    long pendingCount;
    uint32_t pad34;
    uint32_t refCount;
};

struct CreateComputeBufferData {
    ComputeBuffer* buffer;
    void* initialData;
    uint32_t elementSize;
    uint32_t elementCount;
    bool createUAV;
    bool createStaging;
    bool isDynamic;
};

extern volatile uint32_t BSGraphics_PresentBarrier;
extern ID3D11Device* pDeviceProxy_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSGraphics_gRenderer;

extern void MemoryManager_UpdateInitState(MemoryManager* mgr, uint32_t* state);
extern void BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(void* mgr, ComputeBuffer* buffer);

static ID3D11Device* GetD3DDevice() {
    while (BSGraphics_PresentBarrier != 0) {
        Sleep(1);
    }
    return pDeviceProxy_2;
}

static MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

namespace BSGraphics {

// Creates a D3D11 structured buffer, optional UAV, SRV, and optional staging buffer, then frees initial data and
// releases the creation reference.  // src: reasoned name
void CreateStructuredBuffer(void*, CreateComputeBufferData* request) {
    ComputeBuffer* buffer = request->buffer;
    if (buffer->refCount > 1) {
        D3D11_BUFFER_DESC desc;
        desc.ByteWidth = request->elementCount * request->elementSize;
        desc.Usage = request->isDynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
        desc.BindFlags = (request->createUAV ? D3D11_BIND_UNORDERED_ACCESS : 0u) | D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = request->isDynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
        desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        desc.StructureByteStride = request->elementSize;

        D3D11_SUBRESOURCE_DATA initData;
        initData.pSysMem = request->initialData;

        GetD3DDevice()->CreateBuffer(&desc, request->initialData ? &initData : 0, &buffer->d3dBuffer);

        if (request->createUAV) {
            GetD3DDevice()->CreateUnorderedAccessView(buffer->d3dBuffer, 0, &buffer->uav);
        }

        GetD3DDevice()->CreateShaderResourceView(buffer->d3dBuffer, 0, &buffer->srv);

        if (request->createStaging) {
            D3D11_BUFFER_DESC stagingDesc;
            stagingDesc.ByteWidth = request->elementCount * request->elementSize;
            stagingDesc.Usage = D3D11_USAGE_STAGING;
            stagingDesc.BindFlags = 0u;
            stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
            stagingDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
            stagingDesc.StructureByteStride = request->elementSize;
            GetD3DDevice()->CreateBuffer(&stagingDesc, 0, &buffer->stagingBuffer);
        }
    }

    void* initialData = request->initialData;
    GetMemoryManager()->Deallocate(initialData, false);
    _InterlockedDecrement(&buffer->pendingCount);
    BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(&BSGraphics_gRenderer, buffer);
}

}
}   // namespace ns_BSD3DResourceCreator_CreateStructuredBufferRequested

// @f4 0x141d4aa10
namespace ns_BSD3DResourceCreator_CreateTextureRequested {
extern "C" void* imp_Sleep;
extern "C" volatile int BSGraphics_PresentBarrier;
extern "C" void* pDeviceProxy_2;
extern "C" char BSGraphics_gRenderer;
extern "C" void BSGraphics_RegisterD3DTexture(void* ptr);
extern "C" void BSGraphics_Renderer_DecRef_BSGraphics_Texture(void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    volatile long refCount30;
    uint32_t unk34;
};

struct Cls_b {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSD3DResourceCreator_CreateTextureRequested(Cls_b* self, Cls_b* arg)
{
    Cls* rdi = static_cast<Cls*>(arg->unk00);
    if (rdi->unk34 > 1) {
        int eax = BSGraphics_PresentBarrier;
        if (eax != 0) {
            do {
                reinterpret_cast<void(__stdcall*)(unsigned long)>(imp_Sleep)(1);
                eax = BSGraphics_PresentBarrier;
            } while (eax != 0);
        }
        void** vtbl = *reinterpret_cast<void***>(pDeviceProxy_2);
        reinterpret_cast<void(*)(void*, void*, void*, void*)>(vtbl[5])(pDeviceProxy_2, arg->unk10, arg->unk08, &rdi->unk08);
        BSGraphics_RegisterD3DTexture(rdi->unk08);
    }
    _InterlockedDecrement(&rdi->refCount30);
    BSGraphics_Renderer_DecRef_BSGraphics_Texture(&BSGraphics_gRenderer, rdi);
}
}   // namespace ns_BSD3DResourceCreator_CreateTextureRequested

// @f4 0x141d4aaa0
namespace ns_BSD3DResourceCreator_CreateDeferredTextureCopyRequested {
// src: PC_PDB_2019 0x141d4aaa0 BSD3DResourceCreator::CreateDeferredTextureCopyRequested
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
struct DXGI_SAMPLE_DESC { unsigned int Count; unsigned int Quality; };
struct D3D11_TEXTURE2D_DESC {
  unsigned int Width, Height, MipLevels, ArraySize, Format;
  DXGI_SAMPLE_DESC SampleDesc;
  unsigned int Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV { unsigned int MostDetailedMip; unsigned int MipLevels; };
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  unsigned int Format;
  unsigned int ViewDimension;
  union { D3D11_TEX2D_SRV Texture2D; unsigned int pad[4]; };
};
struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Texture2D;
struct ID3D11ShaderResourceView;
struct ID3D11Device {
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3(); virtual void VSlot4();
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pData, ID3D11Texture2D** ppTex);
  virtual void VSlot6();
  virtual long CreateShaderResourceView(ID3D11Texture2D* pRes, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppView);
};
extern ID3D11Device* pDeviceProxy_2;  // src: reasoned (D3D device)
extern volatile int BSGraphics_PresentBarrier;   // src: reasoned (device lock flag)
namespace BSGraphics {
struct Texture {
  char pad0[0x28];
  unsigned short uiHeight;
  unsigned short uiWidth;
  unsigned char ucMipCount;
  unsigned char ucFormat;
  char pad2e[2];
  volatile long iRefCount;
  unsigned int uiState;
};
struct DeferredTextureCopyInfo {
  Texture* pOriginalTexture;
  ID3D11Texture2D* pNewTexture2D;
  ID3D11ShaderResourceView* pNewSRView;
  D3D11_SUBRESOURCE_DATA* pSubResourceData;
  unsigned int DegradeLevel;
};
}
void BSGraphics_RegisterD3DTexture(ID3D11Texture2D* t);
void BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics_DeferredTextureCopyInfo(void* queue, BSGraphics::DeferredTextureCopyInfo* p);
class BSD3DResourceCreator {
public:
  void CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo);
  void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* p);
  char pad0[0x58f00];
  char DeferredTextureCopyQueue[0x100];
};
void BSD3DResourceCreator_ReleaseDeferredTextureCopy(BSD3DResourceCreator* self, BSGraphics::DeferredTextureCopyInfo* p);

static inline void WaitForDevice() { while (BSGraphics_PresentBarrier) Sleep(1); }

void BSD3DResourceCreator::CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo)
{
  if (apDeferredTextureCopyInfo->pOriginalTexture->uiState > 1) {
    BSGraphics::Texture* pTex = apDeferredTextureCopyInfo->pOriginalTexture;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = pTex->uiWidth >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.Height = pTex->uiHeight >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.MipLevels = pTex->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    desc.ArraySize = 1;
    desc.Format = pTex->ucFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 8;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    WaitForDevice();
    pDeviceProxy_2->CreateTexture2D(&desc, apDeferredTextureCopyInfo->pSubResourceData, &apDeferredTextureCopyInfo->pNewTexture2D);
    apDeferredTextureCopyInfo->pSubResourceData = 0;
    BSGraphics_RegisterD3DTexture(apDeferredTextureCopyInfo->pNewTexture2D);
    D3D11_SHADER_RESOURCE_VIEW_DESC srv;
    memset(&srv, 0, sizeof(srv));
    srv.Format = apDeferredTextureCopyInfo->pOriginalTexture->ucFormat;
    srv.ViewDimension = 4;
    srv.Texture2D.MipLevels = apDeferredTextureCopyInfo->pOriginalTexture->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    WaitForDevice();
    pDeviceProxy_2->CreateShaderResourceView(apDeferredTextureCopyInfo->pNewTexture2D, &srv, &apDeferredTextureCopyInfo->pNewSRView);
    BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics_DeferredTextureCopyInfo(DeferredTextureCopyQueue, apDeferredTextureCopyInfo);
    _InterlockedDecrement(&apDeferredTextureCopyInfo->pOriginalTexture->iRefCount);
  } else {
    BSD3DResourceCreator_ReleaseDeferredTextureCopy(this, apDeferredTextureCopyInfo);
  }
}
}   // namespace ns_BSD3DResourceCreator_CreateDeferredTextureCopyRequested

// @f4 0x141d4ac20
namespace ns_BSD3DResourceCreator_CreateSRVRequested_BSGraphics_Buffer {
// The argument object is a reference-counted task descriptor.
struct ArgDesc {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    void* completion;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count30;
    uint32_t unk34;
    uint32_t unk38;
    volatile long refs3c;
    uint32_t unk40;
    volatile long refs44;
    uint32_t count48;
};

// The 24-byte submission record handed to the sink.
struct SubmitRecord {
    uint32_t type;
    uint32_t subType;
    uint32_t countA;
    uint32_t countB;
    uint32_t flags;
    uint32_t reserved;
};

// A sink with a virtual submission entry point at vtable slot 7.  src: RTTI
struct TaskSink {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void submit(void* source, SubmitRecord* record, void* completion) = 0;
};

extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" TaskSink* pDeviceProxy_2;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

void BSD3DResourceCreator_CreateSRVRequested(void* unused, ArgDesc* arg)
{
    (void)unused;
    _InterlockedIncrement(&arg->refs3c);
    if (!arg->completion) {
        SubmitRecord record = {};
        record.subType = 0xb;
        record.type = 0x27;
        record.countA = arg->count48 >> 2;
        record.countB = arg->count30 >> 2;
        record.flags = 1;

        while (BSGraphics_PresentBarrier)
            Sleep(1);

        pDeviceProxy_2->submit(arg->ptr00, &record, &arg->completion);
    }
    _InterlockedDecrement(&arg->refs44);
}
}   // namespace ns_BSD3DResourceCreator_CreateSRVRequested_BSGraphics_Buffer

// @f4 0x141d4ace0
namespace ns_BSD3DResourceCreator_CreateUAVRequested_BSGraphics_Buffer {
// src: PC_PDB_2019 0x141d4ace0

// Cross-thread spin flag (reloaded each iteration).
extern volatile int BSGraphics_PresentBarrier;
extern void** pDeviceProxy_2;

namespace BSGraphics {

class Buffer {
public:
    void* pBuffer;             // +0x00  ID3D11Buffer*
    void* pData;               // +0x08
    void* pNext;               // +0x10
    void* pShaderResource;     // +0x18
    void* pUnorderedAccess;    // +0x20
    void* pRequestEventToWait; // +0x28
    unsigned int uiMaxDataSize;    // +0x30
    unsigned int uiDataSize;       // +0x34
    unsigned int uiRefCount;       // +0x38
    volatile long SRAcquire;       // +0x3c
    volatile long UAVAcquire;      // +0x40
    volatile long PendingRequests; // +0x44
    unsigned int DataOffset;       // +0x48
};

}

struct D3D11_BUFFER_UAV_DESC_LOCAL {
    unsigned int FirstElement;
    unsigned int NumElements;
    unsigned int Flags;
};

struct D3D11_UAV_DESC_LOCAL {
    unsigned int Format;
    unsigned int ViewDimension;
    D3D11_BUFFER_UAV_DESC_LOCAL Buffer;
};

class BSD3DResourceCreator {
private:
    void CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer);
};

void BSD3DResourceCreator::CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer) {
    InterlockedIncrement(&apBuffer->UAVAcquire);
    if (!apBuffer->pUnorderedAccess) {
        D3D11_UAV_DESC_LOCAL desc = {};
        desc.ViewDimension = 1;
        desc.Format = 0x27;
        desc.Buffer.Flags = 1;
        desc.Buffer.FirstElement = apBuffer->DataOffset >> 2;
        desc.Buffer.NumElements = apBuffer->uiMaxDataSize >> 2;

        int flag = BSGraphics_PresentBarrier;
        while (flag) {
            Sleep(1);
            flag = BSGraphics_PresentBarrier;
        }

        void** proxy = pDeviceProxy_2;
        void** vtbl = (void**)proxy[0];
        ((void (*)(void*, void*, void*, void*))vtbl[8])(
            proxy, apBuffer->pBuffer, &desc, &apBuffer->pUnorderedAccess);
    }
    InterlockedDecrement(&apBuffer->PendingRequests);
}
}   // namespace ns_BSD3DResourceCreator_CreateUAVRequested_BSGraphics_Buffer

// @f4 0x141d4ada0
namespace ns_BSD3DResourceCreator_CreateSRVRequested_BSGraphics_Texture {
namespace BSGraphics
{
class Texture;
class Renderer
{
public:
    void DecRef(Texture* texture);
};
}

struct Request
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    long refCount;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
};

struct SRVDesc_141d4ada0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Dispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void process(void* arg, SRVDesc_141d4ada0* desc, Request* request);
};

extern volatile int BSGraphics_PresentBarrier;
extern Dispatcher* pDeviceProxy_2;
extern uint8_t BSGraphics_gRenderer;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

void BSGraphics_Renderer_DecRef_BSGraphics_Texture(void* context, BSGraphics::Texture* texture);

class BSD3DResourceCreator
{
public:
    // src: PC_PDB_2019 0x141d4ada0
    void CreateSRVRequested(BSGraphics::Texture* apTexture);
};

void BSD3DResourceCreator::CreateSRVRequested(BSGraphics::Texture* apTexture)
{
    Request* request = (Request*)apTexture;
    if (request->unk00 == 0 && request->unk34 > 1)
    {
        SRVDesc_141d4ada0 SRVDesc = {};
        SRVDesc.unk00 = request->unk2d;
        SRVDesc.unk04 = (request->unk2e & 1) ? 9 : 4;
        SRVDesc.unk0c = (uint32_t)((int)request->unk2c - (int)request->unk3d);

        int spin = BSGraphics_PresentBarrier;
        while (spin != 0)
        {
            Sleep(1);
            spin = BSGraphics_PresentBarrier;
        }

        pDeviceProxy_2->process(request->unk08, &SRVDesc, request);
    }
    _InterlockedDecrement(&request->refCount);
    BSGraphics_Renderer_DecRef_BSGraphics_Texture(&BSGraphics_gRenderer, apTexture);
}
}   // namespace ns_BSD3DResourceCreator_CreateSRVRequested_BSGraphics_Texture

// @f4 0x141d4ae50
namespace ns_BSD3DResourceCreator_CreateUAVRequested_BSGraphics_Texture {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
    uint8_t pad18[0x18];
    int m30;
    uint32_t m34;
};

struct Object2
{
    virtual void vf2();
    virtual void vf0();
    virtual void vf3();
    virtual void vf1();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, unsigned int, void*);
};

extern Object2* pDeviceProxy_2;
extern volatile int BSGraphics_PresentBarrier;
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef_BSGraphics_Texture(void*, Object*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void BSD3DResourceCreator_CreateUAVRequested(void* apArg1, Object* apArg2)
{
    if (apArg2->m10 == 0 && apArg2->m34 > 1)
    {
        int spin = BSGraphics_PresentBarrier;
        while (spin != 0)
        {
            Sleep(1);
            spin = BSGraphics_PresentBarrier;
        }
        pDeviceProxy_2->vf8(apArg2->m8, 0, &apArg2->m10);
    }
    _InterlockedDecrement((long*)&apArg2->m30);
    BSGraphics_Renderer_DecRef_BSGraphics_Texture(BSGraphics_gRenderer, apArg2);
}
}   // namespace ns_BSD3DResourceCreator_CreateUAVRequested_BSGraphics_Texture

// @f4 0x141d4aed0
namespace ns_BSD3DResourceCreator_ReleaseBufferRequested {
extern volatile int BSGraphics_PresentBarrier;   // nonzero while D3D objects must not be released

// Waits until releasing D3D objects is allowed, then releases and clears the pointer.
template <class T>
inline void SafeRelease(T*& object)
{
    if (object) {
        while (BSGraphics_PresentBarrier) {
            Sleep(1);
        }
        object->Release();
        object = nullptr;
    }
}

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

    void Deallocate(void* memory, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

class BSEventFlag;

namespace BSGraphics {
    // src: PC_PDB_2019
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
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
        void Deallocate(void* block);
    };
}

// src: PC_PDB_2019 (field offsets of the members used here)
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        void DeallocateFor(BSGraphics::Buffer* __restrict buffer);
    };

private:
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer);

    uint8_t unk00000[0x99040];
    // BufferCache (+0x99000) block pool
    BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pBufferPool;
    uint8_t unk99048[0x99120 - 0x99048];
    BufferAllocator* pBufferAllocator;
};

// src: PC_PDB_2019 0x141d4aed0
void BSD3DResourceCreator::ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer)
{
    SafeRelease(apBuffer->pShaderResource);
    SafeRelease(apBuffer->pUnorderedAccess);
    if (void* data = apBuffer->pData) {
        MemoryManager::GetSingleton().Deallocate(data, false);
        apBuffer->pData = nullptr;
    }
    if (apBuffer->HeapAllocated) {
        pBufferAllocator->DeallocateFor(apBuffer);
    } else {
        SafeRelease(apBuffer->pBuffer);
    }
    pBufferPool->Deallocate(apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseBufferRequested

// @f4 0x141d4d150
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_ctor {
namespace BSD3DResourceCreator {
namespace BufferAllocator {

class D3DBufferHeap {
public:
    void* pSmallBlockA[16];
    unsigned __int64 SmallBlockFreeeCountA[8];
    unsigned int SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    void* pFreeList;
    void* pActiveList;
    void* pLastBlock;
    void* pBuffer;
    unsigned __int64 TotalFree;

    D3DBufferHeap();
};

// src: PC_PDB_2019 0x141d4d150
D3DBufferHeap::D3DBufferHeap()
{
    pStoreBlockAllocator = 0;
    pFreeList = 0;
    pActiveList = 0;
    pLastBlock = 0;
    pBuffer = 0;
    TotalFree = 0x8000000;
    memset(pSmallBlockA, 0, 0x80);
    memset(SmallBlockFreeeCountA, 0, 0x40);
    for (unsigned int i = 0; i < 16; ++i)
        SmallBlockMaxFreeCountA[i] = 0x2000 / ((i + 1) * 0x100);
}

}}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_ctor

// @f4 0x141d4d240
namespace ns_StoreBlockAlloc_ctor {
extern const unsigned char BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_8[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned __int64 cbuffer_1072;
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void* self, void* allocator, unsigned int blockSize, unsigned int totalBlocks); // BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase // src: PDB 1.10.155

struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

struct BSSmallBlockAllocatorUtil_Pool {
    void* pPageList;
    void* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};

struct BSSmallBlockAllocatorUtil_UserPoolBase {
    const void* __vftable;
    BSSmallBlockAllocatorUtil_Pool MyPool;
    void* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

struct StoreBlockAlloc {
    BSSmallBlockAllocatorUtil_UserPoolBase UserPool;
    BSNonReentrantSpinLock MyLock;
};

// `anonymous namespace'::StoreBlockAlloc::StoreBlockAlloc // src: PDB 1.10.155
StoreBlockAlloc* StoreBlockAlloc_ctor(StoreBlockAlloc* aAlloc)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(aAlloc, (void*)cbuffer_1072, 0x58, 0x5d);
    aAlloc->UserPool.__vftable = BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_8;
    unsigned int* pLock = &aAlloc->MyLock.uiLock;
    *pLock = 0;
    return aAlloc;
}
}   // namespace ns_StoreBlockAlloc_ctor

// @f4 0x141d4d300
namespace ns_BSD3DResourceCreator_BufferAllocator_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase
{
public:
    virtual ~UserPoolBase(void);
};

}

namespace BSD3DResourceCreator {

class BufferAllocator
{
public:
    class D3DBufferHeap
    {
    public:
        ~D3DBufferHeap(void);
        uint8_t unknown000[0x130];
    };

    D3DBufferHeap heaps[8];
    BSSmallBlockAllocatorUtil::UserPoolBase pool;
};

}

void BSD3DResourceCreator_BufferAllocator_dtor(BSD3DResourceCreator::BufferAllocator* object)
{
    object->~BufferAllocator();
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_dtor

// @f4 0x141d4d360
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_dtor {
struct TreeNode {
    TreeNode* left;
    TreeNode* right;
    uint64_t unk10;
    uint64_t parent;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    TreeNode* root;
    uint64_t unk120;
};

void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(Container*, TreeNode*);
void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(TreeNode*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(uint64_t, TreeNode*);

void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_dtor(Container* self)
{
    TreeNode* node = self->root;
    if (node != nullptr)
    {
        do
        {
            TreeNode* next = nullptr;
            TreeNode* cur = node;
            if (cur != nullptr)
            {
                TreeNode* left = cur->left;
                if (left != nullptr)
                {
                    next = left;
                    TreeNode* r = left->right;
                    while (r != nullptr)
                    {
                        next = r;
                        r = r->right;
                    }
                }
                else
                {
                    uint64_t p = cur->parent & ~(uint64_t)1;
                    while (p != 0 && next == nullptr)
                    {
                        if (*(TreeNode**)(p + 8) == cur)
                        {
                            next = (TreeNode*)p;
                        }
                        else
                        {
                            cur = (TreeNode*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
            }

            if ((*(uint32_t*)((uint8_t*)node + 0x54) & 0x80000000) == 0)
                BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(self, node);

            if (node == self->root)
            {
                TreeNode* replacement = nullptr;
                TreeNode* cur2 = node;
                TreeNode* left = cur2->left;
                if (left != nullptr)
                {
                    replacement = left;
                    TreeNode* r = left->right;
                    while (r != nullptr)
                    {
                        replacement = r;
                        r = r->right;
                    }
                }
                else
                {
                    uint64_t p = cur2->parent & ~(uint64_t)1;
                    while (p != 0 && replacement == nullptr)
                    {
                        if (*(TreeNode**)(p + 8) == cur2)
                        {
                            replacement = (TreeNode*)p;
                        }
                        else
                        {
                            cur2 = (TreeNode*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
                self->root = replacement;
            }

            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(node);
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(self->unk100, node);

            node = next;
        } while (node != nullptr);
    }

    if (self->unk120 != 0)
    {
        void** vtbl = *(void***)self->unk120;
        ((void(*)(void*))vtbl[2])((void*)self->unk120);
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_dtor

// @f4 0x141d4d4c0
namespace ns_StoreBlockAlloc_dtor {
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor();

void StoreBlockAlloc_dtor(void)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor();
    return;
}
}   // namespace ns_StoreBlockAlloc_dtor

// @f4 0x141d4d4d0
namespace ns_DeviceProxy_operator_arrow {
extern volatile unsigned BSGraphics_PresentBarrier;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
struct ID3D11Device;

// `anonymous namespace'::DeviceProxy::operator->  // src: PDB 1.10.155
ID3D11Device* DeviceProxy_operator_arrow(void** thisPtr)
{
    if (BSGraphics_PresentBarrier != 0) {
        do {
            Sleep(1u);
        } while (BSGraphics_PresentBarrier != 0);
    }
    return (ID3D11Device*)*thisPtr;
}
}   // namespace ns_DeviceProxy_operator_arrow

// @f4 0x141d4d510
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator

// @f4 0x141d4d570
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator_2(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator_2

// @f4 0x141d4d5d0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator_3(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSD3DResourceCreator_3

// @f4 0x141d4d630
namespace ns_BSD3DResourceCreator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSD3DResourceCreator_dtor(void*, int);

void* BSD3DResourceCreator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSD3DResourceCreator_dtor(apArg1, apArg2);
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
}   // namespace ns_BSD3DResourceCreator_scalar_deleting_dtor

// @f4 0x141d4d690
namespace ns_BSEventFlag_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* handle;
};

extern "C" Cls* BSEventFlag_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    CloseHandle(self->handle);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSEventFlag_scalar_deleting_dtor

// @f4 0x141d4d6f0
namespace ns_BSD3DResourceCreator_BufferAllocator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141d4d6f0
// BSD3DResourceCreator::BufferAllocator::`scalar deleting destructor'(unsigned int)
//
// Runs the allocator's destructor (its small-block pool first, then the eight buffer heaps) and, when the
// low bit of the flags asks for it, hands the object's memory back to the memory manager.

// The engine's allocator front end. It sits in the executable's data (the memory manager's own block) and
// keeps the fence word that says whether the heap state is initialised.
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned);

    // Gives memory back: the heap state is brought up to date first when that has not happened yet.
    static void Free(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }

protected:
    static void UpdateInitState(char* block, unsigned int* fence);
};

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();

        char m_poolData[0x38];
    };
}

class BSD3DResourceCreator
{
public:
    class BufferAllocator
    {
    public:
        // One heap of D3D buffers.
        class D3DBufferHeap
        {
        public:
            ~D3DBufferHeap();

            char m_heapData[0x130];
        };

        D3DBufferHeap HeapA[8];                                        // +0x000
        BSSmallBlockAllocatorUtil::UserPoolBase StoreBlockAllocator;   // +0x980 (a StoreBlockAlloc)
        unsigned int CurrAllocHeap;                                    // +0x9C0
        unsigned int HeapsInUse;                                       // +0x9C4
    };
};

void* BSD3DResourceCreator_BufferAllocator_scalar_deleting_dtor(BSD3DResourceCreator::BufferAllocator* self, unsigned int flags)
{
    self->~BufferAllocator();
    if (flags & 1)
        MemoryManager::Free(self);
    return self;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_scalar_deleting_dtor

// @f4 0x141d4d780
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;
    _mm_mfence();   // publish the element before advancing the end cursor

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request

// @f4 0x141d4d850
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_ResourceToEscalatePriority {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 64 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[64];
    char pad200[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x3f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x3f] = item;
    _mm_mfence();
    long published = ring->publishIndex;
    while (ring->slots[published & 0x3f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_ResourceToEscalatePriority

// @f4 0x141d4d910
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics_DeferredTextureCopyInfo {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Ring
{
    void* items[0x8000];            // 0x00000
    volatile uint32_t readIndex;    // 0x40000
    char pad40004[0x7c];
    volatile uint32_t writeIndex;   // 0x40080

    uint32_t Count() const { return ((writeIndex + 1) & 0x7fff) - (readIndex & 0x7fff); }

    void BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics_DeferredTextureCopyInfo(void* item);
};

void Ring::BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics_DeferredTextureCopyInfo(void* item)
{
    uint32_t tries = 0;
    while (((writeIndex + 1) & 0x7fff) == (readIndex & 0x7fff))
    {
        if (tries < 10000)
        {
            ++tries;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    items[writeIndex] = item;
    _mm_mfence();
    writeIndex = (writeIndex + 1) & 0x7fff;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics_DeferredTextureCopyInfo

// @f4 0x141d4d9d0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4d9d0
template <>
void* TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator

// @f4 0x141d4da80
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4da80
template <>
void* TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2

// @f4 0x141d4db40
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock {
struct StoreBlock;
// src: PC_PDB_2019 RBTNode, Mathisto layout drop edec9b8
struct RBTNode
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppRoot;
    unsigned __int64 uiParentAndBlack;
};
// src: PC_PDB_2019 StoreBlock, Mathisto layout drop edec9b8
struct StoreBlock
{
    RBTNode Addr, Free;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    unsigned int Address, Size;
    unsigned int size() const { return Size & 0x1fffffffu; }
    unsigned int kind() const { return Size & 0x20000000u; }
};
namespace BSD3DResourceCreator { namespace BufferAllocator { class D3DBufferHeap; } }
extern StoreBlock* BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_FindBestBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int, unsigned int);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern StoreBlock* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2(void*);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(StoreBlock**, StoreBlock*, StoreBlock**);
namespace BSD3DResourceCreator { namespace BufferAllocator {
class D3DBufferHeap
{
    StoreBlock* pSmallBlockA[16];
    unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    StoreBlock* pFreeList;
    StoreBlock* pActiveList;
    StoreBlock* pLastBlock;
    void* pBuffer;
    unsigned int TotalFree, TotalAllocated;
    StoreBlock* AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
};
// src: PC_PDB_2019 0x141d4db40
StoreBlock* D3DBufferHeap::AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment)
{
    const unsigned int alignment = (aAlignment + 255) & ~255u;
    const unsigned int size = (static_cast<unsigned int>(aSize) + 255) & ~255u;
    const unsigned int mask = 0u - alignment;
    const unsigned int extra = alignment - 1;
    StoreBlock* block = BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_FindBestBlock(this, mask, extra, size);
    if (block)
    {
        const unsigned int offset = (block->Address + extra) & mask;
        const unsigned int kind = block->kind();
        unsigned int remaining = block->size();
        const unsigned int leading = offset - block->Address;
        BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, block);
        StoreBlock* hint;
        if (leading)
        {
            StoreBlock* aligned = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2(pStoreBlockAllocator);
            block->Size = leading;
            BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, block);
            remaining -= leading;
            aligned->Address = offset;
            aligned->Size = kind | remaining;
            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(&pActiveList, aligned, &hint);
            if (aligned->Address > pLastBlock->Address) pLastBlock = aligned;
            block = aligned;
        }
        if (remaining > size)
        {
            StoreBlock* tail = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2(pStoreBlockAllocator);
            tail->Address = offset + size;
            remaining -= size;
            tail->Size = kind | remaining;
            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(&pActiveList, tail, &hint);
            if (tail->Address > pLastBlock->Address) pLastBlock = tail;
            BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, tail);
        }
        block->Size = size | 0x80000000u;
        TotalAllocated += size;
        TotalFree -= size;
    }
    return block;
}
} }
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock

// @f4 0x141d4dcc0
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer {
extern void (__stdcall *imp_Sleep)(unsigned long);

struct Desc {
    uint64_t flags;
    uint64_t id;
    uint64_t size;
};

class Factory {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void Create(const Desc* desc, void* a, void* b);
};

extern volatile int BSGraphics_PresentBarrier;
extern Factory* pDeviceProxy_2;

void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer(char* self)
{
    Desc desc;
    desc.flags = 0x8000000;
    desc.id = 0x8b;
    desc.size = 0x20;
    while (BSGraphics_PresentBarrier)
        imp_Sleep(1);
    pDeviceProxy_2->Create(&desc, 0, self + 0x120);
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer

// @f4 0x141d4dd30
namespace ns_BSD3DResourceCreator_BufferAllocator_AllocateFor {
class BSEventFlag;

namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            bool TryAlloc(BSGraphics::Buffer* __restrict apBuffer);
            unsigned char unk000[0x120];
            ID3D11Buffer* backingBuffer;
            unsigned int freeBytes;
        };
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[0x40];
        unsigned int CurrAllocHeap, HeapsInUse;
    };
};

struct BufferBlock {
    unsigned char unk000[0x50];
    unsigned int offset;
    unsigned int size : 29;
    unsigned int flags : 3;
};

extern "C" BufferBlock* BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int);
extern ID3D11Device* pDeviceProxy_2;
extern volatile unsigned int BSGraphics_PresentBarrier;

inline bool BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryAlloc(BSGraphics::Buffer* __restrict apBuffer)
{
    const unsigned int heapSize = 128 * 1024 * 1024;
    bool success = false;
    if (apBuffer->uiMaxDataSize < heapSize && freeBytes >= apBuffer->uiMaxDataSize) {
        if (!backingBuffer) {
            D3D11_BUFFER_DESC desc = {
                heapSize, D3D11_USAGE_DEFAULT,
                D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER |
                D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
                0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0
            };
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            pDeviceProxy_2->CreateBuffer(&desc, 0, &backingBuffer);
        }
        BufferBlock* block = BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(this, apBuffer->uiMaxDataSize, 16);
        if (block) {
            apBuffer->pBuffer = backingBuffer;
            apBuffer->HeapAllocated = true;
            apBuffer->uiMaxDataSize = block->size;
            apBuffer->DataOffset = block->offset;
            success = true;
        }
    }
    return success;
}

// src: PC_PDB_2019 0x141d4dd30
bool BSD3DResourceCreator::BufferAllocator::AllocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int visited = 0;
    bool allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    while (!allocated && ++visited < HeapsInUse) {
        if (++CurrAllocHeap == HeapsInUse)
            CurrAllocHeap = 0;
        D3DBufferHeap& heap = HeapA[CurrAllocHeap];
        allocated = heap.TryAlloc(apBuffer);
    }
    if (!allocated && HeapsInUse < 8) {
        CurrAllocHeap = HeapsInUse++;
        allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    }
    return allocated;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_AllocateFor

// @f4 0x141d4dee0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator();

    uint64_t       table[0x2000];  // 0
    Bucket buckets[4];    // 10000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator

// @f4 0x141d4df20
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator_2 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator_2: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator_2();

    uint64_t       table[0x40];  // 0
    Bucket buckets[4];    // 200
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator_2()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSD3DResourceCreator_2

// @f4 0x141d4df60
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Clear {
// src: REASONED clears the ring storage and resets its indices.
void ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Clear

// @f4 0x141d4dfb0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4dfb0
template <>
void TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator
