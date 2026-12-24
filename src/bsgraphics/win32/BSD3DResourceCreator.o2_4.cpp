// Functions of bsgraphics/win32/BSD3DResourceCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141d4b010
namespace ns_BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t BSGraphics_PresentBarrier; // non-zero while the resource is busy

struct Resource
{
    virtual void unk00();
    virtual void unk01();
    virtual void Release(); // slot 2
};

struct Queue;

void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(Queue* queue, Resource** resource); // queues the slot

struct Owner
{
    void BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested(Resource** resource);

    uint8_t          unk00000[0x99088];
    Queue* queue; // 0x99088
};

// Releases the resource once it is no longer busy, then hands the empty slot to the queue.
void Owner::BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested(Resource** resource)
{
    if (*resource)
    {
        while (BSGraphics_PresentBarrier)
        {
            Sleep(1);
        }
        (*resource)->Release();
        *resource = NULL;
    }
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(queue, resource);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested

// @f4 0x141d4b080
namespace ns_BSD3DResourceCreator_ReleaseStructuredBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t BSGraphics_PresentBarrier;

struct IUnknown
{
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
struct ID3D11UnorderedAccessView : IUnknown {};
struct ID3D11Query : IUnknown {};
struct BSEventFlag;

class BSNonReentrantSpinLock
{
    volatile uint32_t lock;
};

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int BlockSize, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void Deallocate(void* ptr);
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;

    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;                       // 0x00
        ID3D11ShaderResourceView* pShaderResource;   // 0x08
        ID3D11UnorderedAccessView* pUnorderedAccess; // 0x10
        ID3D11Buffer* pReadBackBuffer;               // 0x18
        ID3D11Query* pQuery;                         // 0x20
        BSEventFlag* pRequestEventToWait;            // 0x28
        uint32_t PendingRequests;                    // 0x30
        uint32_t uiElements;                         // 0x34
        uint32_t uiRefCount;                         // 0x38
    };

    template <class T>
    struct ResourceCache
    {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
        uint64_t field28;
        uint64_t field30;
        uint64_t field38;
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool; // 0x40
    };

    struct TextureCacheStorage
    {
        uint64_t slots[22];
    };
}

struct BSThreadBase
{
    uint64_t fields[10];
};

struct ResourceRequestItem
{
    uint64_t words[11];
};

struct ResourceRequestQueueStorage
{
    ResourceRequestItem items[4096];
    uint64_t metadata[128];
};

struct EscalatedResourceItem
{
    uint64_t words[10];
};

struct EscalatedResourceQueueStorage
{
    EscalatedResourceItem items[32];
};

struct DeferredTextureCopyQueueStorage
{
    void* items[32768];
    uint64_t metadata[32];
};

class BSD3DResourceCreator : public BSThreadBase
{
    BSGraphics::TextureCacheStorage TextureCache;                       // 0x00050
    ResourceRequestQueueStorage ResourceRequestQueue;                   // 0x00100
    EscalatedResourceQueueStorage EscalatedResourceQueue;               // 0x58500
    DeferredTextureCopyQueueStorage DeferredTextureCopyQueue;           // 0x58f00
    BSGraphics::ResourceCache<void> BufferCache;                        // 0x99000
    BSGraphics::ResourceCache<void> ImmutableConstantBufferCache;       // 0x99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache; // 0x99090

    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer);
};

// src: PC_PDB_2019 0x141d4b080
void BSD3DResourceCreator::ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer)
{
    if (apBuffer->pShaderResource)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
    if (apBuffer->pUnorderedAccess)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = 0;
    }
    if (apBuffer->pReadBackBuffer)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pReadBackBuffer->Release();
        apBuffer->pReadBackBuffer = 0;
    }
    if (apBuffer->pBuffer)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = 0;
    }
    StructuredBufferCache.pPool->Deallocate(apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseStructuredBufferRequested

// @f4 0x141d4b1a0
namespace ns_BSD3DResourceCreator_ReleaseTextureRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int BSGraphics_PresentBarrier;
extern char BSGraphics_gRenderer[];

class BSNonReentrantSpinLock;

// Minimal stand-in for the D3D11 device-child vtable: Release is the third entry.
struct D3D11DeviceChild {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct ID3D11Texture2D : D3D11DeviceChild {};

namespace BSGraphics {

struct TextureStreamData;
struct ResourceCacheAllocator;

// Minimal stand-in for the texture header; only the leading field is used here.
struct TextureHeader {
    uint16_t usFormat;
};

class Texture {
public:
    D3D11DeviceChild* pSRView;       // +0x00
    ID3D11Texture2D* pTexture2D;     // +0x08
    D3D11DeviceChild* pUAView;       // +0x10
    TextureStreamData* pStreamData;  // +0x18
    uint8_t _pad0[0x08];             // +0x20
    TextureHeader Header;            // +0x28
};

void UnregisterD3DTexture(ID3D11Texture2D* pTexture);

class Renderer {
public:
    void DecRef(TextureStreamData* pStreamData);
};

} // namespace BSGraphics

namespace BSSmallBlockAllocatorUtil {

template <size_t Capacity, class Allocator, class Lock>
struct TLockingUserPool {
    void Deallocate(void* p);
};

} // namespace BSSmallBlockAllocatorUtil

class BSD3DResourceCreator {
    uint8_t _pad0[0x50];
    struct ResourceCacheTexture {
        uint8_t _pad1[0x40];
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool;
    } TextureCache;

    void ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture);
};

// src: PC_PDB_2019 0x141d4b1a0
void BSD3DResourceCreator::ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture)
{
    if (apTexture->Header.usFormat != 0 && apTexture->pTexture2D != nullptr)
        BSGraphics::UnregisterD3DTexture(apTexture->pTexture2D);

    if (apTexture->pSRView != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pSRView->Release();
        apTexture->pSRView = nullptr;
    }

    if (apTexture->pUAView != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pUAView->Release();
        apTexture->pUAView = nullptr;
    }

    if (apTexture->pTexture2D != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pTexture2D->Release();
        apTexture->pTexture2D = nullptr;
    }

    if (apTexture->pStreamData != nullptr)
        reinterpret_cast<BSGraphics::Renderer*>(&BSGraphics_gRenderer)->DecRef(apTexture->pStreamData);

    TextureCache.pPool->Deallocate(apTexture);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseTextureRequested

// @f4 0x141d4b2b0
namespace ns_BSD3DResourceCreator_ReleaseDeferredTextureCopy {
extern "C" void BSGraphics_UnregisterD3DTexture(void* self);
extern "C" void BSGraphics_Renderer_DecRef_BSGraphics_Texture(void* self, void* arg);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_2(void* self, void* arg);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" uint8_t BSGraphics_gRenderer;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Cls_owner {
    uint8_t unk00[0x99118];
    void* unk_99118;
};

extern "C" void BSD3DResourceCreator_ReleaseDeferredTextureCopy(Cls_owner* self, Cls* obj)
{
    if (obj->unk10 != nullptr) {
        while (BSGraphics_PresentBarrier != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(obj->unk10);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(obj->unk10);
        obj->unk10 = nullptr;
    }
    if (obj->unk08 != nullptr) {
        BSGraphics_UnregisterD3DTexture(obj->unk08);
        while (BSGraphics_PresentBarrier != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(obj->unk08);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(obj->unk08);
        obj->unk08 = nullptr;
    }
    BSGraphics_Renderer_DecRef_BSGraphics_Texture(&BSGraphics_gRenderer, obj->unk00);
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_2(self->unk_99118, obj);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseDeferredTextureCopy

// @f4 0x141d4b370
namespace ns_BSD3DResourceCreator_FlushCommands {

class BSEventFlag;
template<class T> struct BSTAtomicValue { volatile T value; };

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire, UAVAcquire, PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

namespace BSTLocklessQueue
{
    template<class T, int Capacity, int Flags> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
        unsigned char queueStorage[0x10200];
    };
}

class BSD3DResourceCreator
{
    struct Request
    {
        unsigned int type;
        BSEventFlag* event;
        void* auxiliary;
        BSGraphics::Buffer* buffer;
    };
    unsigned char threadState[0x40];
    DWORD threadId;
    unsigned char resources[0x38100 - 0x44];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> queuedRequests, freeRequests;
    unsigned char caches[0x99140 - 0x58500];
    ID3D11Buffer* pCopyBuffer;
    HANDLE RequestAvailable, RequestAdded;
    unsigned __int64 CurrentEventFlagIndex;
    LONG IssueCopyLock;
    unsigned int CopyBufferPos;

    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict);
    void FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext);
};

// src: PC_PDB_2019 0x141d4b370
void BSD3DResourceCreator::FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext)
{
    if (!apHead)
        return;

    BSGraphics::Buffer* __restrict copy = apHead;
    D3D11_BOX box;
    box.top = 0;
    box.front = 0;
    box.bottom = 1;
    box.back = 1;

    while (copy) {
        unsigned int end = CopyBufferPos + apHead->uiDataSize;
        if (end >= 0x400000) {
            end = apHead->uiDataSize;
            CopyBufferPos = 0;
        }
        unsigned int start = CopyBufferPos;
        D3D11_MAPPED_SUBRESOURCE mappedData;
        apContext->Map(pCopyBuffer, 0, start ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        do {
            memcpy_s(static_cast<char*>(mappedData.pData) + CopyBufferPos, apHead->uiDataSize, apHead->pData, apHead->uiDataSize);
            CopyBufferPos = end;
            apHead = apHead->pNext;
        } while (apHead && (end += apHead->uiDataSize) < 0x400000);
        apContext->Unmap(pCopyBuffer, 0);
        while (copy != apHead) {
            BSGraphics::Buffer* next = copy->pNext;

            box.left = start;
            start += copy->uiDataSize;
            copy->pNext = 0;
            box.right = start;
            apContext->CopySubresourceRegion(copy->pBuffer, 0, copy->DataOffset, 0, 0, pCopyBuffer, 0, &box);
            copy->PendingCopy = false;
            if (InterlockedDecrement(reinterpret_cast<LONG*>(&copy->uiRefCount)) == 0) {
                if (GetCurrentThreadId() != threadId) {
                    WaitForSingleObject(RequestAvailable, INFINITE);
                    Request* request = freeRequests.Next();
                    request->type = 9;
                    request->event = 0;
                    request->buffer = copy;
                    queuedRequests.Add(request);
                    SetEvent(RequestAdded);
                } else {
                    ReleaseBufferRequested(copy);
                }
            }
            copy = next;
        }
    }
}

}   // namespace ns_BSD3DResourceCreator_FlushCommands

// @f4 0x141d4b580
namespace ns_BSD3DResourceCreator_ProcessDeferredTextureCopies {
struct D3DResource;
struct Context;
struct ContextMethods {
  void *beforeCopy[46];
  void (*copySubresourceRegion)(Context *, D3DResource *, unsigned, unsigned,
                                unsigned, unsigned, D3DResource *, unsigned,
                                const void *);
};
struct Context {
  ContextMethods *methods;
};
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tileMode;
};
struct Texture {
  void *view;
  D3DResource *resource;
  void *state[3];
  TextureHeader header;
  unsigned streamingState, references;
  unsigned char unknown[4], currentMipLevel, targetMipLevel, status, flags;
};
struct CopyJob {
  Texture *texture;
  D3DResource *resource;
  void *view;
  void *context;
  unsigned firstMip;
};
struct Request {
  unsigned kind, flags;
  void *owner, *state;
  CopyJob *job;
};
struct JobQueue;
struct Pool;
Request *BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(Pool *);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(JobQueue *, Request *);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern unsigned iMaxNumberOfCopiesPerFrame_uValue_str;
struct Creator {
  char initialization[0x38100];
  char queue[0x10200];
  char requestPool[0x10c00];
  struct Ring {
    CopyJob *copies[32768];
    volatile unsigned readIndex;
    char readerState[124];
    volatile unsigned writeIndex;
    CopyJob *pop() {
      if (readIndex == writeIndex)
        return 0;
      CopyJob *job = copies[readIndex];
      readIndex = (readIndex + 1) & 32767;
      _mm_mfence();
      return job;
    }
  } copyQueue;
  char producerState[0x1c0];
  void *available, *signal;
};
// src: REASONED, copy queued mip ranges before replacing a streamed texture.
void BSD3DResourceCreator_ProcessDeferredTextureCopies(Creator *creator, Context *context) {
  CopyJob *job = creator->copyQueue.pop();
  if (!job)
    return;
  unsigned done = 0;
  do {
    Texture *texture = job->texture;
    if (texture->references > 1) {
      unsigned first = texture->targetMipLevel;
      unsigned count = texture->header.mipCount - first;
      unsigned requested = job->firstMip;
      if (first > requested) {
        first -= requested;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            context->methods->copySubresourceRegion(
                context, job->resource, i + first, 0, 0, 0, source, i, 0);
          } while (++i < count);
        }
      } else {
        unsigned offset = requested - first;
        count -= offset;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            context->methods->copySubresourceRegion(
                context, job->resource, i, 0, 0, 0, source, i + offset, 0);
          } while (++i < count);
        }
      }

      D3DResource *previous = texture->resource;
      D3DResource *incoming = job->resource;
      texture->flags |= 0xfd;
      texture->resource = incoming;
      job->resource = previous;
      void *view = texture->view;
      texture->view = job->view;
      texture->targetMipLevel = static_cast<unsigned char>(job->firstMip);
      job->view = view;
    }
    WaitForSingleObject(creator->available, ~0ul);
    Request *request =
        BSTLocklessQueue_PtrMultiProdCons_Next_BSD3DResourceCreator(reinterpret_cast<Pool *>(creator->requestPool));
    request->kind = 13;
    request->owner = 0;
    request->job = job;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSD3DResourceCreator_Request(reinterpret_cast<JobQueue *>(creator->queue), request);
    SetEvent(creator->signal);
  } while (++done < iMaxNumberOfCopiesPerFrame_uValue_str && (job = creator->copyQueue.pop()) != 0);
}
}   // namespace ns_BSD3DResourceCreator_ProcessDeferredTextureCopies

// @f4 0x141d4b7e0
namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_BSGraphics_Buffer {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);

struct StandInSRV { virtual void V0(); virtual void V1(); virtual uint32_t Release(); };   // vtable +0x10
struct StandInBuffer {
    char pad[0x18];
    StandInSRV* pShaderResource;
    char pad2[0x3c - 0x20];
    volatile long SRAcquire;
};

extern volatile int32_t BSGraphics_PresentBarrier;

// src: PC_PDB_2019 0x141d4b7e0
void BSD3DResourceCreator_ReleaseSRVRequested_BSGraphics_Buffer(StandInBuffer* apBuffer) {
    if (_InterlockedDecrement(&apBuffer->SRAcquire) == 0) {
        while (BSGraphics_PresentBarrier) {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
}
}   // namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_BSGraphics_Buffer

// @f4 0x141d4b840
namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Buffer {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern volatile int BSGraphics_PresentBarrier;   // set while another thread is still using the object

class Object
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Release();
};

struct Holder
{
    char pad00[0x20];
    Object* object;   // 0x20
    char pad28[0x18];
    long refCount;              // 0x40

    void BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Buffer();
};

void Holder::BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Buffer()
{
    if (_InterlockedDecrement(&refCount) == 0)
    {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        object->Release();
        object = 0;
    }
}
}   // namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Buffer

// @f4 0x141d4b8a0
namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_BSGraphics_Texture {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
extern "C" volatile int BSGraphics_PresentBarrier;

struct Cls {
    void* ptr;
};

extern "C" void BSD3DResourceCreator_ReleaseSRVRequested_BSGraphics_Texture(Cls* self)
{
    int val = BSGraphics_PresentBarrier;
    if (val != 0) {
        do {
            Sleep(1);
            val = BSGraphics_PresentBarrier;
        } while (val != 0);
    }
    void* p = self->ptr;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    self->ptr = nullptr;
}
}   // namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_BSGraphics_Texture

// @f4 0x141d4b8f0
namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Texture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int32_t BSGraphics_PresentBarrier; // busy flag

struct Job
{
    virtual void unk00();
    virtual void unk01();
    virtual void Release(); // slot 2
};

struct Object
{
    void BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Texture();

    uint8_t        unk00[0x10];
    Job* job; // 0x10
};

// Waits until the system is idle, then releases the job.
void Object::BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Texture()
{
    while (BSGraphics_PresentBarrier)
    {
        Sleep(1);
    }
    job->Release();
    job = NULL;
}
}   // namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_BSGraphics_Texture

// @f4 0x141d4b940
namespace ns_WaitPresentBarrier {
extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

// src: reasoned name — waits for the global flag to clear.
void WaitPresentBarrier()
{
    while (BSGraphics_PresentBarrier)
        Sleep(1);
}
}   // namespace ns_WaitPresentBarrier

// @f4 0x141d4b970
namespace ns_EscalateRequest {
// src: PC_PDB_2019 0x141d4b970

struct ReqDesc {
    int32_t type;
    uint32_t unk04;
    uint64_t key;
};

struct ReqNode {
    int32_t type;
    uint32_t unk04;
    uint64_t unk08;
    ReqNode* next;
    uint64_t key;
};

struct ReqQueue {
    ReqNode* head;
    ReqNode** tailNext;
};

void target(const ReqDesc* desc, ReqQueue* queue) {
    ReqNode* cur = queue->head;
    ReqNode* head = cur;
    ReqNode* prev = nullptr;
    ReqNode* escHead = nullptr;
    ReqNode* escTail = nullptr;
    while (cur) {
        switch (desc->type) {
        case 0:
            if (cur->type != 0 && cur->type != 5 && cur->type != 6) {
                goto next_node;
            }
            break;
        case 1:
            if (cur->type != 2) {
                goto next_node;
            }
            break;
        default:
            goto next_node;
        }
        if (cur->key == desc->key) {
            if (cur == head) {
                head = cur->next;
            }
            if (prev) {
                prev->next = cur->next;
            }
            if (escTail) {
                escTail->next = cur;
            } else {
                escHead = cur;
            }
            escTail = cur;
            cur = cur->next;
            continue;
        }
    next_node:
        prev = cur;
        cur = cur->next;
    }
    if (escHead) {
        escTail->next = head;
        queue->head = escHead;
        if (prev) {
            while (prev->next) {
                prev = prev->next;
            }
            queue->tailNext = &prev->next;
        } else {
            while (escTail->next) {
                escTail = escTail->next;
            }
            queue->tailNext = &escTail->next;
        }
    }
}
}   // namespace ns_EscalateRequest

// @f4 0x141d4ba90
namespace ns_BSD3DResourceCreator_AddRequestToObject {
typedef void* EventHandle;
extern "C" __declspec(dllimport) int __stdcall ResetEvent(EventHandle event);

struct EventPool
{
    unsigned char poolStorage[0x99128];
    EventHandle* events;
    uintptr_t queueState[5];
    __int64 reservation;
};

struct EventRequest
{
    void* requestOwner;
    void* completionContext;
    EventHandle* event;
    long pendingCount;
};

void BSD3DResourceCreator_AddRequestToObject(EventPool* pool, EventRequest* request)
{
    const __int64 reservation = _InterlockedIncrement64(&pool->reservation);
    EventHandle* event = pool->events + (static_cast<uint32_t>(reservation) & 0xfff);
    ResetEvent(*event);
    request->event = event;
    _InterlockedIncrement(&request->pendingCount);
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToObject

// @f4 0x141d4bae0
namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_Buffer {
struct EventSource
{
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t ticket;
};

struct EventSlot
{
    uint8_t unknown000[0x28];
    HANDLE* eventSlot;
    uint8_t unknown030[0x14];
    long count;
};

void BSD3DResourceCreator_AddRequestToObject_BSGraphics_Buffer(EventSource* object, EventSlot* output)
{
    uint64_t index = _InterlockedIncrement64(&object->ticket);
    index &= 0xfff;
    HANDLE* slot = &object->events[index];
    ResetEvent(*slot);
    output->eventSlot = slot;
    _InterlockedIncrement(&output->count);
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_Buffer

// @f4 0x141d4bb30
namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_StructuredBuffer {
extern "C" void* imp_ResetEvent;

struct Cls {
    uint8_t unk00[0x99128];
    void** array99128;
    uint8_t unk99130[0x28];
    volatile long long counter99158;
};

struct Obj {
    uint8_t unk00[0x28];
    void** ptr28;
    volatile long refCount30;
};

extern "C" void BSD3DResourceCreator_AddRequestToObject_BSGraphics_StructuredBuffer(Cls* self, Obj* obj)
{
    uint64_t idx = _InterlockedExchangeAdd64(&self->counter99158, 1);
    void** array = self->array99128;
    idx = (idx + 1) & 0xFFF;
    void** slot = array + idx;
    void* handle = *slot;
    reinterpret_cast<int(__stdcall*)(void*)>(imp_ResetEvent)(handle);
    obj->ptr28 = slot;
    _InterlockedIncrement(&obj->refCount30);
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_StructuredBuffer

// @f4 0x141d4bb80
namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_Texture {
struct Engine {
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t counter;
};

struct Result {
    uint8_t unknown000[0x20];
    HANDLE* slot;
    uint8_t unknown028[0x8];
    long count;
};

void BSD3DResourceCreator_AddRequestToObject_BSGraphics_Texture(Engine* engine, Result* result)
{
    int64_t index = InterlockedIncrement64(&engine->counter);
    HANDLE* slot = &engine->events[index & 0xfff];
    ResetEvent(*slot);
    result->slot = slot;
    InterlockedIncrement(&result->count);
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_Texture

// @f4 0x141d4bc90
namespace ns_BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[5]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[4]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[4]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[4] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator

// @f4 0x141d4bd00
namespace ns_BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindPreviousTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[0]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[1]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[1]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[1] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSD3DResourceCreator_2

// @f4 0x141d4bd70
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSD3DResourceCreator_3(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& root, TaggedRBNode*& x, TaggedRBNode*& xParent) {
    TaggedRBNode* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSD3DResourceCreator_3(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator

// @f4 0x141d4bf20
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_2 {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSD3DResourceCreator_4(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSD3DResourceCreator_2(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& root, TaggedRBNode*& x, TaggedRBNode*& xParent) {
    TaggedRBNode* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSD3DResourceCreator_4(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSD3DResourceCreator_2(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSD3DResourceCreator_2
