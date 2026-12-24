// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <dxgiformat.h>

// @f4 0x141d097b0
namespace ns_BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_bool {
extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern "C" unsigned __int64 BSGraphics_pData;

void BSD3DResourceCreator_EscalatePriorityForResource(void* creator, void* buffer, int priority);

struct RequestEvent
{
    void* hEvent;
};

struct GraphicsBuffer
{
    char pad0[0x28];
    RequestEvent* pRequestEventToWait;
    char pad30[0x14];
    unsigned int PendingRequests;
};

struct RendererData
{
    char pad0[8];
    void* D3DResourceCreator;
};

// BSGraphics::WaitBufferUntilReady  // src: PDB 1.10.155
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_bool(GraphicsBuffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->PendingRequests > 0)
        BSD3DResourceCreator_EscalatePriorityForResource(((RendererData*)BSGraphics_pData)->D3DResourceCreator, apBuffer, 0);

    if (apBuffer != nullptr && apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, 0xFFFFFFFF, 0);
}
}   // namespace ns_BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_bool

// @f4 0x141d09810
namespace ns_BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext {
struct ID3D11DeviceContext;

struct BSEventFlag
{
    HANDLE handle;
};

namespace BSGraphics
{
struct Buffer
{
    void* pBuffer;
    void* pData;
    Buffer* pNext;
    void* pShaderResource;
    void* pUnorderedAccess;
    BSEventFlag* pRequestEventToWait;
    uint32_t uiMaxDataSize;
    uint32_t uiDataSize;
    uint32_t uiRefCount;
    uint32_t SRAcquire;
    uint32_t UAVAcquire;
    uint32_t PendingRequests;
    uint32_t DataOffset;
    bool InvalidCpuData;
    bool HeapAllocated;
    volatile bool PendingCopy;
};
}

struct BSD3DResourceCreator
{
    uint8_t unk00[8];
};

struct GlobalService
{
    void* unk00;
    BSD3DResourceCreator* creator;
};

extern GlobalService* BSGraphics_pData;

void BSD3DResourceCreator_EscalatePriorityForResource(BSD3DResourceCreator* creator, const BSGraphics::Buffer* buffer, uint32_t id);
void BSD3DResourceCreator_Flush(BSD3DResourceCreator* creator, ID3D11DeviceContext* context);

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d09810
void WaitBufferUntilReady(Buffer const* apBuffer, ID3D11DeviceContext* apContext)
{
    if (!apBuffer)
        return;

    if (apBuffer->PendingRequests > 0)
        BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->creator, apBuffer, 0);

    while (apBuffer->PendingCopy)
        BSD3DResourceCreator_Flush(BSGraphics_pData->creator, apContext);

    if (apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->handle, 0xFFFFFFFF, FALSE);
}
}
}   // namespace ns_BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext

// @f4 0x141d098d0
namespace ns_BSGraphics_WaitStructuredBufferUntilReady {
// The manager pointer and its per-object list operation.  src: reasoned name
extern "C" uint8_t* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_EscalatePriorityForResource(void* pManager, void* pObject, uint32_t uiKind);

extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* hHandle, uint32_t uiMilliseconds, int bAlertable);

// A waitable handle holder.  src: reasoned name
struct WaitTarget
{
    void* m_hHandle;  // 0x00
};

// The object tracked by the manager.  src: reasoned name
struct TrackedObject
{
    uint8_t m_auUnk000[0x28];
    WaitTarget* m_pWaitTarget;  // 0x28
    uint32_t m_uiCount;         // 0x30
};

// Registers the object and waits for its handle.  src: reasoned name
void BSGraphics_WaitStructuredBufferUntilReady(TrackedObject* pObject, bool bRegister)
{
    if (bRegister && pObject->m_uiCount > 0)
        BSD3DResourceCreator_EscalatePriorityForResource(*(void**)(BSGraphics_pData + 8), pObject, 1);
    if (pObject != NULL && pObject->m_uiCount > 0)
        WaitForSingleObjectEx(pObject->m_pWaitTarget->m_hHandle, 0xFFFFFFFF, 0);
}
}   // namespace ns_BSGraphics_WaitStructuredBufferUntilReady

// @f4 0x141d09930
namespace ns_BSGraphics_WaitTextureUntilReady {
void BSGraphics_WaitTextureUntilReady(uint64_t arg1, uint64_t arg2)
{
    if (arg1 == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    return;
}
}   // namespace ns_BSGraphics_WaitTextureUntilReady

// @f4 0x141d099e0
namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel {
// Thread-local vertex-shader constant data block at .tls + 0xB30.
extern __declspec(thread) float fscratchS_BSGraphicsRenderer;

struct ID3D11Buffer;

namespace BSGraphics
{
    enum ConstantGroupLevel : int
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3,
    };  // src: PDB 1.10.155

    struct __declspec(align(8)) ConstantGroup  // src: PDB 1.10.155
    {
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct VertexShader  // src: PDB 1.10.155
    {
        unsigned int uiID;
        void* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
    };

    struct __declspec(align(16)) Context  // src: PDB 1.10.155
    {
        void* pDeferredContext;
        ID3D11Buffer* ShaderConstantBuffer[541];
        ID3D11Buffer* VertexShaderConstantBufferTechnique[20];
        ID3D11Buffer* VertexShaderConstantBufferMaterial[10];
        ID3D11Buffer* VertexShaderConstantBufferGeometry[28];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];
        ID3D11Buffer* PixelShaderConstantBufferTechnique[36];
        ID3D11Buffer* PixelShaderConstantBufferMaterial[20];
        ID3D11Buffer* PixelShaderConstantBufferGeometry[40];
        ID3D11Buffer* ComputeShaderConstantBufferTechnique[20];
        ID3D11Buffer* ComputeShaderConstantBufferMaterial[20];
        ID3D11Buffer* ComputeShaderConstantBufferGeometry[34];
        ID3D11Buffer* AlphaTestConstantBuffer;
        ID3D11Buffer* PerFrameConstantBuffer;
        ID3D11Buffer* ComputeConstantBuffer;
        ID3D11Buffer* InstanceTransformConstantBuffer;
        ConstantGroup MiscConstantGroup;
        unsigned char pad_1b68[0x2e48 - 0x1b68];
        ConstantGroup VertexConstantBuffersA[3];
    };
}

// BSGraphics::Context::GetConstantBuffer  // src: PDB 1.10.155
BSGraphics::ConstantGroup* BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(BSGraphics::Context* apContext,
    BSGraphics::VertexShader* apShader, BSGraphics::ConstantGroupLevel aeLevel)
{
    float* pScratchData = &fscratchS_BSGraphicsRenderer;
    BSGraphics::ConstantGroup* pGroup = &apContext->VertexConstantBuffersA[aeLevel];
    unsigned int uiBuffer = (unsigned int)(uintptr_t)apShader->ConstantBuffers[aeLevel].pBuffer;

    if (uiBuffer != 0)
    {
        switch (aeLevel)
        {
        case BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferTechnique[uiBuffer];
            break;
        case BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferMaterial[uiBuffer];
            break;
        case BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferGeometry[uiBuffer];
            break;
        default:
            break;
        }
    }
    else
    {
        pGroup->pBuffer = nullptr;
        pGroup->pData = pScratchData;
    }

    return pGroup;
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel

// @f4 0x141d09a70
namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel {
struct ThreadScratch
{
    unsigned char state;
};

struct BufferSlot
{
    void* buffer;
    ThreadScratch* scratch;
    uint32_t bufferIndex;
    uint32_t flags;
};

extern __declspec(thread) ThreadScratch fscratchS_BSGraphicsRenderer_2;

BufferSlot* BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(unsigned char* cache, const BufferSlot* requests, int32_t bank)
{
    const size_t firstBankOffset = 0x15e0;
    const size_t secondBankOffset = 0x1700;
    const size_t thirdBankOffset = 0x17a0;
    const size_t resultsOffset = 0x2e90;

    ThreadScratch* scratch = &fscratchS_BSGraphicsRenderer_2;
    BufferSlot* result = reinterpret_cast<BufferSlot*>(cache + resultsOffset) + bank;
    const uint32_t index = requests[bank].bufferIndex;
    if (index != 0)
    {
        switch (bank)
        {
        case 0:
            result->buffer = reinterpret_cast<void**>(cache + firstBankOffset)[index];
            break;
        case 1:
            result->buffer = reinterpret_cast<void**>(cache + secondBankOffset)[index];
            break;
        case 2:
            result->buffer = reinterpret_cast<void**>(cache + thirdBankOffset)[index];
            break;
        }
    }
    else
    {
        result->buffer = 0;
        result->scratch = scratch;
    }
    return result;
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel

// @f4 0x141d09b00
namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel {
// src: PC_PDB_2019 0x141d09b00
// BSGraphics::ConstantGroup& BSGraphics::Context::GetConstantBuffer(BSGraphics::DomainShader*, BSGraphics::ConstantGroupLevel)
// (BSGraphics/Win32/BSGraphicsRenderer.cpp)

struct ID3D11Buffer;
struct ID3D11DomainShader;

// The thread's CPU-side work buffer for constants that have no D3D buffer of their own.
extern __declspec(thread) float fscratchS_BSGraphicsRenderer_3[];

namespace BSGraphics
{
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3
    };

    // src: PC_PDB_2019
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;              // 00
        float* pData;                       // 08
        bool DataIsCpuWorkBuffer;           // 10
    };

    // src: PC_PDB_2019 (reduced)
    class DomainShader
    {
    public:
        unsigned int uiID;                  // 00
        ID3D11DomainShader* pShader;        // 08
        unsigned int uiByteCodeSize;        // 10
        ConstantGroup ConstantBuffers[CONSTANT_GROUP_LEVEL_COUNT];  // 18: pBuffer holds the buffer size index on load
    };

    // src: PC_PDB_2019 (reduced: only the fields this function reads)
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(DomainShader* apShader, ConstantGroupLevel aeLevel);

        char pad0000[0x1450];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];    // 1450
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];     // 14f0
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];     // 1540
        char pad15e0[0x2ed8 - 0x15e0];
        ConstantGroup DomainConstantBuffersA[CONSTANT_GROUP_LEVEL_COUNT];   // 2ed8
    };

    ConstantGroup& Context::GetConstantBuffer(DomainShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* pWorkBuffer = fscratchS_BSGraphicsRenderer_3;
        ConstantGroup& group = DomainConstantBuffersA[aeLevel];
        unsigned int uiSize = (unsigned int)(uintptr_t)apShader->ConstantBuffers[aeLevel].pBuffer;
        if (uiSize) {
            switch (aeLevel) {
            case CONSTANT_GROUP_LEVEL_TECHNIQUE:
                group.pBuffer = DomainShaderConstantBufferTechnique[uiSize];
                break;
            case CONSTANT_GROUP_LEVEL_MATERIAL:
                group.pBuffer = DomainShaderConstantBufferMaterial[uiSize];
                break;
            case CONSTANT_GROUP_LEVEL_GEOMETRY:
                group.pBuffer = DomainShaderConstantBufferGeometry[uiSize];
                break;
            }
        } else {
            group.pBuffer = 0;
            group.pData = pWorkBuffer;
        }
        return group;
    }
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel

// @f4 0x141d09b90
namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel {
struct ID3D11Buffer;

// Per-thread CPU work buffer the constant groups point at when no GPU buffer is used.
extern __declspec(thread) float fscratchS_BSGraphicsRenderer_4[];

namespace BSGraphics
{
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;          // 0x00
        float* pData;                   // 0x08
        bool DataIsCpuWorkBuffer;       // 0x10
    };

    class HullShader
    {
    public:
        unsigned int uiID;              // 0x00
        void* pShader;                  // 0x08 ID3D11HullShader*
        unsigned int uiByteCodeSize;    // 0x10
        ConstantGroup ConstantBuffers[3];   // 0x18
        unsigned __int64 uiShaderDesc;  // 0x60
        unsigned char ConstantTable[32];    // 0x68
    };

    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(HullShader* apShader, ConstantGroupLevel aeLevel);

        char pad0000[4800];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];   // 4800
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];    // 4960
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];    // 5040
        char pad1450[12064 - 5200];
        ConstantGroup HullConstantBuffersA[3];                 // 12064
    };

    // src: PC_PDB_2019 0x141d09b90
    ConstantGroup& Context::GetConstantBuffer(HullShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* pWorkBuffer = fscratchS_BSGraphicsRenderer_4;
        ConstantGroup& group = HullConstantBuffersA[aeLevel];
        unsigned int uiIndex = (unsigned int)(unsigned __int64)apShader->ConstantBuffers[aeLevel].pBuffer;
        if (uiIndex != 0)
        {
            switch (aeLevel)
            {
            case CONSTANT_GROUP_LEVEL_TECHNIQUE:
                group.pBuffer = HullShaderConstantBufferTechnique[uiIndex];
                break;
            case CONSTANT_GROUP_LEVEL_MATERIAL:
                group.pBuffer = HullShaderConstantBufferMaterial[uiIndex];
                break;
            case CONSTANT_GROUP_LEVEL_GEOMETRY:
                group.pBuffer = HullShaderConstantBufferGeometry[uiIndex];
                break;
            }
        }
        else
        {
            group.pBuffer = 0;
            group.pData = pWorkBuffer;
        }
        return group;
    }
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel

// @f4 0x141d09c20
namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel {
extern __declspec(thread) float fscratchS_BSGraphicsRenderer_5;

namespace BSGraphics
{
    enum ConstantGroupLevel { Technique, Material, Geometry };
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
    class ComputeShader
    {
    public:
        unsigned int uiID;
        void* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
    };
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(ComputeShader* apShader, ConstantGroupLevel aeLevel);
    };

    // src: PC_PDB_2019 0x141d09c20
    ConstantGroup& Context::GetConstantBuffer(ComputeShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* workBuffer = &fscratchS_BSGraphicsRenderer_5;
        unsigned char* data = reinterpret_cast<unsigned char*>(this);
        ConstantGroup& group = reinterpret_cast<ConstantGroup*>(data + 0x2f68)[aeLevel];
        const unsigned int bufferIndex = *reinterpret_cast<const unsigned int*>(
            &apShader->ConstantBuffers[aeLevel].pBuffer);
        if (bufferIndex)
        {
            switch (aeLevel)
            {
            case Technique:
                group.pBuffer = reinterpret_cast<void**>(data + 0x18e0)[bufferIndex];
                break;
            case Material:
                group.pBuffer = reinterpret_cast<void**>(data + 0x1980)[bufferIndex];
                break;
            case Geometry:
                group.pBuffer = reinterpret_cast<void**>(data + 0x1a20)[bufferIndex];
                break;
            }
        }
        else
        {
            group.pBuffer = 0;
            group.pData = workBuffer;
        }
        return group;
    }
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel

// @f4 0x141d09cb0
namespace ns_BSGraphics_Renderer_ctor {
uint64_t BSGraphics_RendererData_ctor(uint64_t);

extern uint64_t BSGraphics_pData;
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_Renderer_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1) = 0;
    BSGraphics_RendererData_ctor(arg1 + 0x10);
    BSGraphics_pData = arg1 + 0x10;
    const uint64_t value591 = BSGraphics_pCurContext;
    if (value591 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (value591 + 0x1b70);
    } else {
        const uint64_t value681 = BSGraphics_pDefaultContext;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (value681 + 0x1b70);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1da0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dc0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d68) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1da8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dc8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d70) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d90) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1db0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dd0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1db8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dd8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1de0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1de8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d58) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace ns_BSGraphics_Renderer_ctor

// @f4 0x141d1a050
namespace ns_BSGraphics_CreateHullShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.hsc" and "Data/Shaders/%s": loads a compiled hull shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};
MemoryManager* MemoryManager_Instance();

struct RenderDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual long CreateHullShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* BSGraphics_pDevice;

struct HullShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
HullShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char string_1962[];
extern "C" const char string_1961[];

HullShader* BSGraphics_CreateHullShaderFromCache(const char* name, const char* prefix, uint32_t id)
{
    HullShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, string_1962, prefix, id);
        FormatTextBuffer(sourcePath, 0x104, string_1961, name);
        void* file = CreateFileA(cachePath, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(sourcePath, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t size = 0;
                uint32_t read;
                if (ReadFile(file, &size, 4, &read, 0) && read == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(size);
                    if (ReadFile(file, result, size, &read, 0) && read == size) {
                        BSGraphics_pDevice->CreateHullShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateHullShaderFromCache

// @f4 0x141d1a280
namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_3 {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer_3
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer_3
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer_3 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_BSGraphicsRenderer_3(Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer_3* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* buffers[3];
	buffers[0] = 0;
	buffers[1] = 0;
	buffers[2] = 0;
	for (uint32_t i = 0; i < desc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC bufferDesc;
		buffer->GetDesc(&bufferDesc);
		if (!strncmp("PerTechnique", bufferDesc.Name, 10))
			buffers[0] = buffer;
		if (!strncmp("PerMaterial", bufferDesc.Name, 10))
			buffers[1] = buffer;
		if (!strncmp("PerGeometry", bufferDesc.Name, 10))
			buffers[2] = buffer;
	}

	memset(shader->constantOffsets, 0xFF, sizeof(shader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = buffers[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC bufferDesc;
			buffer->GetDesc(&bufferDesc);
			for (uint32_t v = 0; v < bufferDesc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC variableDesc;
				variable->GetDesc(&variableDesc);
				uint32_t k;
				for (k = 0; k < constantCount; ++k)
				{
					const char* variableName = variableDesc.Name;
					const char* constantName = GetConstantName(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < constantCount && (variableDesc.uFlags & 2))
					shader->constantOffsets[k] = (uint8_t)(variableDesc.StartOffset >> 2);
			}
			shader->buffers[b].registerCount = (bufferDesc.Size + 15) >> 4;
		}
		else
			shader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_3

// @f4 0x141d1a4c0
namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_DomainShader {
// src: PC_PDB_2019 0x141d1a4c0

extern bool BSGraphics_bShaderCache_uValue_str;

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace BSGraphics
{
    struct ConstantGroup
    {
        char pad[0x48];
    };

    class DomainShader
    {
    public:
        unsigned int uiID;                  // +0x00
        void* pShader;                      // +0x08
        unsigned int uiByteCodeSize;        // +0x10
        ConstantGroup ConstantBuffers;      // +0x18
        unsigned __int64 uiShaderDesc;      // +0x60
        unsigned char ConstantTable[32];    // +0x68
    };

    void CreateShaderCache(const char* apFilename, unsigned int auiID, DomainShader* apShader);
}

void BSGraphics::CreateShaderCache(const char* apFilename, unsigned int auiID, DomainShader* apShader)
{
    if (BSGraphics_bShaderCache_uValue_str)
    {
        char pcachefilename[MAX_PATH];
        FormatTextBuffer(pcachefilename, MAX_PATH, "Data/ShaderCache/%s%X.dsc", apFilename, auiID);
        HANDLE hFile = CreateFileA(pcachefilename, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            DWORD uibytesWritten;
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(DomainShader);
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, 0);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, 0);
            CloseHandle(hFile);
        }
    }
}
}   // namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_DomainShader

// @f4 0x141d1a5b0
namespace ns_BSGraphics_CreateDomainShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.dsc" and "Data/Shaders/%s": loads a compiled domain shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};
MemoryManager* MemoryManager_Instance();

struct RenderDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual long CreateDomainShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* BSGraphics_pDevice;

struct DomainShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
DomainShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char string_1963[];
extern "C" const char string_1961[];

DomainShader* BSGraphics_CreateDomainShaderFromCache(const char* name, const char* prefix, uint32_t id)
{
    DomainShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, string_1963, prefix, id);
        FormatTextBuffer(sourcePath, 0x104, string_1961, name);
        void* file = CreateFileA(cachePath, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(sourcePath, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t size = 0;
                uint32_t read;
                if (ReadFile(file, &size, 4, &read, 0) && read == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(size);
                    if (ReadFile(file, result, size, &read, 0) && read == size) {
                        BSGraphics_pDevice->CreateDomainShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateDomainShaderFromCache

// @f4 0x141d1a7d0
namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_4 {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer_4
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer_4
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer_4 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_BSGraphicsRenderer_4(Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer_4* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* buffers[3];
	buffers[0] = 0;
	buffers[1] = 0;
	buffers[2] = 0;
	for (uint32_t i = 0; i < desc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC bufferDesc;
		buffer->GetDesc(&bufferDesc);
		if (!strncmp("PerTechnique", bufferDesc.Name, 10))
			buffers[0] = buffer;
		if (!strncmp("PerMaterial", bufferDesc.Name, 10))
			buffers[1] = buffer;
		if (!strncmp("PerGeometry", bufferDesc.Name, 10))
			buffers[2] = buffer;
	}

	memset(shader->constantOffsets, 0xFF, sizeof(shader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = buffers[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC bufferDesc;
			buffer->GetDesc(&bufferDesc);
			for (uint32_t v = 0; v < bufferDesc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC variableDesc;
				variable->GetDesc(&variableDesc);
				uint32_t k;
				for (k = 0; k < constantCount; ++k)
				{
					const char* variableName = variableDesc.Name;
					const char* constantName = GetConstantName(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < constantCount && (variableDesc.uFlags & 2))
					shader->constantOffsets[k] = (uint8_t)(variableDesc.StartOffset >> 2);
			}
			shader->buffers[b].registerCount = (bufferDesc.Size + 15) >> 4;
		}
		else
			shader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_4

// @f4 0x141d1aa10
namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_ComputeShader {
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share, void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t size, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern char BSGraphics_bShaderCache_uValue_str;

struct ShaderData
{
    char pad00[0x10];
    uint32_t size;      // 0x10
};

void BSGraphics_CreateShaderCache_char_u_int_BSGraphics_ComputeShader(const char* name, uint32_t id, ShaderData* data)
{
    if (BSGraphics_bShaderCache_uValue_str)
    {
        char path[0x104];
        uint32_t written;
        FormatTextBuffer(path, 0x104, "Data/ShaderCache/%s%X.csc", name, id);
        void* file = CreateFileA(path, 0x40000000, 0, 0, 2, 0x80, 0);
        if (file != (void*)-1)
        {
            uint32_t total = data->size + 0x88;
            WriteFile(file, &total, 4, &written, 0);
            WriteFile(file, data, total, &written, 0);
            CloseHandle(file);
        }
    }
}
}   // namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_ComputeShader

// @f4 0x141d1ab10
namespace ns_BSGraphics_CreateComputeShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.csc" and "Data/Shaders/%s": loads a compiled compute shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};
MemoryManager* MemoryManager_Instance();

struct RenderDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual long CreateComputeShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* BSGraphics_pDevice;

struct ComputeShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
ComputeShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char string_1964[];
extern "C" const char string_1961[];

ComputeShader* BSGraphics_CreateComputeShaderFromCache(const char* name, const char* prefix, uint32_t id)
{
    ComputeShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, string_1964, prefix, id);
        FormatTextBuffer(sourcePath, 0x104, string_1961, name);
        void* file = CreateFileA(cachePath, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(sourcePath, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t size = 0;
                uint32_t read;
                if (ReadFile(file, &size, 4, &read, 0) && read == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(size);
                    if (ReadFile(file, result, size, &read, 0) && read == size) {
                        BSGraphics_pDevice->CreateComputeShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateComputeShaderFromCache

// @f4 0x141d1ad40
namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_5 {
struct D3D11_SHADER_DESC {
    unsigned Version;
    const char* Creator;
    unsigned Flags, ConstantBuffers;
};
struct D3D11_SHADER_BUFFER_DESC {
    const char* Name;
    unsigned Type, Variables, Size, uFlags;
};
struct D3D11_SHADER_VARIABLE_DESC {
    const char* Name;
    unsigned StartOffset, Size, uFlags;
    void* DefaultValue;
    unsigned StartTexture, TextureSize, StartSampler, SamplerSize;
};
enum { D3D_SVF_USED = 2 };
struct ID3D11ShaderReflectionVariable {
    virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC*) = 0;
};
struct ID3D11ShaderReflectionConstantBuffer {
    virtual long GetDesc(D3D11_SHADER_BUFFER_DESC*) = 0;
    virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(unsigned) = 0;
};
struct ID3D11ShaderReflection {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(D3D11_SHADER_DESC*) = 0;
    virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(unsigned) = 0;
};

struct ShaderConstantGroup {
    size_t registerCount;
    void* buffer;
    void* data;
};

struct ShaderProgram {
    void* shader;
    void* bytecode;
    ShaderConstantGroup groups[3];
    unsigned char offsets[32];
};

typedef const char* (*ConstantName)(unsigned);

void BSGraphics_CreateConstantTable_BSGraphicsRenderer_5(ShaderProgram* shader, ID3D11ShaderReflection* reflection,
                   const D3D11_SHADER_DESC& description, unsigned names, ConstantName nameAt)
{
    ID3D11ShaderReflectionConstantBuffer* buffers[3] = {0, 0, 0};
    for (unsigned i = 0; i < description.ConstantBuffers; ++i) {
        ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        buffer->GetDesc(&desc);
        if (strncmp("PerTechnique", desc.Name, 10) == 0) buffers[0] = buffer;
        if (strncmp("PerMaterial", desc.Name, 10) == 0) buffers[1] = buffer;
        if (strncmp("PerGeometry", desc.Name, 10) == 0) buffers[2] = buffer;
    }
    memset(shader->offsets, 0xff, sizeof(shader->offsets));
    for (unsigned group = 0; group < 3; ++group) {
        ID3D11ShaderReflectionConstantBuffer* buffer = buffers[group];
        if (buffer) {
            D3D11_SHADER_BUFFER_DESC desc;
            buffer->GetDesc(&desc);
            for (unsigned j = 0; j < desc.Variables; ++j) {
                D3D11_SHADER_VARIABLE_DESC variable;
                buffer->GetVariableByIndex(j)->GetDesc(&variable);
                unsigned matches = 0;
                for (unsigned k = 0; k < names; ++k) {
                    const char* variableName = variable.Name;
                    const size_t length = strlen(variableName);
                    const char* name = nameAt(k);
                    if (strncmp(name, variableName, length) == 0 &&
                        (variable.uFlags & D3D_SVF_USED)) {
                        shader->offsets[k] = static_cast<unsigned char>((variable.StartOffset / 4) + 4 * matches);
                        ++matches;
                    }
                }
            }
            shader->groups[group].registerCount = (desc.Size + 15) / 16;
        } else {
            shader->groups[group].registerCount = 0;
        }
    }
}
}   // namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_5

// @f4 0x141d1afc0
namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_PixelShader_ID3D10Blob {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3();
    virtual int vf4();
};

extern unsigned char BSGraphics_bShaderCache_uValue_str;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(void*, int, int, int, int, int, __int64);
void* BSsprintf_char_u_int64_char(void*, int, const char*, void*, int);
extern "C" __declspec(dllimport) void* __stdcall WriteFile(void*, void*, int, void*, __int64);

void BSGraphics_CreateShaderCache_char_u_int_BSGraphics_PixelShader_ID3D10Blob(void* apArg1, int apArg2, void* apArg3, Object* apArg4)
{
    unsigned char tmp[272];
    unsigned char tmp2[6];
    int tmp3;
    if (BSGraphics_bShaderCache_uValue_str != 0)
    {
        BSsprintf_char_u_int64_char(tmp, 0x104, "Data/ShaderCache/%s%X.psc", apArg1, apArg2);
        void* result2 = CreateFileA(tmp, 0x40000000, 0, 0, 2, 0x80, 0);
        if ((unsigned __int64)result2 != -1)
        {
            WriteFile(result2, apArg3, 0 + 0x78, tmp2, 0);
            int result4 = apArg4->vf4();
            tmp3 = result4;
            WriteFile(result2, &tmp3, 0 + 4, tmp2, 0);
            void* result6 = apArg4->vf3();
            WriteFile(result2, result6, tmp3, tmp2, 0);
            CloseHandle(result2);
        }
    }
}
}   // namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_PixelShader_ID3D10Blob

// @f4 0x141d200f0
namespace ns_BSGraphics_RendererShadowState_IsDirty {
uint32_t BSGraphics_RendererShadowState_IsDirty(uint32_t* object, uint32_t count)
{
    uint32_t mask = 1u << count;
    return mask & *object;
}
}   // namespace ns_BSGraphics_RendererShadowState_IsDirty

// @f4 0x141d201b0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next

// @f4 0x141d20260
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next {
// Lock-free ring of 32 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[32];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x1f];
    ring->slots[reserved & 0x1f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x1f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next

// @f4 0x141d20310
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next

// @f4 0x141d203c0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Next {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[512];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1ff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1ff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Next

// @f4 0x141d20480
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_ID3D11InputLayout {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_ID3D11InputLayout()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_ID3D11InputLayout

// @f4 0x141d20490
namespace ns_BSTObjectArena_PageEnd_BSGraphicsRenderer {
void* BSTObjectArena_PageEnd_BSGraphicsRenderer(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSGraphicsRenderer

// @f4 0x141d204a0
namespace ns_BSTObjectArena_PageEndT_BSGraphicsRenderer {
void* BSTObjectArena_PageEndT_BSGraphicsRenderer(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSGraphicsRenderer

// @f4 0x141d204b0
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(&apArg1->m80);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer

// @f4 0x141d204c0
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer_2(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(&apArg1->m200);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer_2

// @f4 0x141d204d0
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer_3(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(&apArg1->m80);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSGraphicsRenderer_3

// @f4 0x141d204e0
namespace ns_BSGraphics_TextureStreamData_QChunkA {
struct C {
    long long unk00;
    char unk08;
};

void* BSGraphics_TextureStreamData_QChunkA(C* self)
{
    return &self->unk08;
}
}   // namespace ns_BSGraphics_TextureStreamData_QChunkA

// @f4 0x141d204f0
namespace ns_BSDynamicTriShape_QDynamicData {
struct Obj { char m_pad[1]; };
Obj* BSDynamicTriShape_QDynamicData(Obj* self) { return (Obj*)((char*)self + 0x190); }
}   // namespace ns_BSDynamicTriShape_QDynamicData

// @f4 0x141d20500
namespace ns_BSDynamicTriShape_QDynamicDataSize {
struct Obj {
    char m_pad[0x170];
    int m_value;
};

int BSDynamicTriShape_QDynamicDataSize(Obj* self) { return self->m_value; }
}   // namespace ns_BSDynamicTriShape_QDynamicDataSize

// @f4 0x141d20510
namespace ns_BSDynamicTriShape_QDynamicDrawData {
struct Obj { char m_pad[1]; };
Obj* BSDynamicTriShape_QDynamicDrawData(Obj* self) { return (Obj*)((char*)self + 0x1a0); }
}   // namespace ns_BSDynamicTriShape_QDynamicDrawData

// @f4 0x141d20520
namespace ns_BSTObjectArena_QEmpty_BSGraphicsRenderer {
// BSTObjectArena_QEmpty_BSGraphicsRenderer: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BSTObjectArena_QEmpty_BSGraphicsRenderer();
};

bool Object::BSTObjectArena_QEmpty_BSGraphicsRenderer()
{
    return value == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSGraphicsRenderer

// @f4 0x141d20530
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_ID3D11InputLayout_QKey {
void* BSTScatterTableDefaultKVStorage_unsigned_int64_ID3D11InputLayout_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_ID3D11InputLayout_QKey

// @f4 0x141d20540
namespace ns_BSTScatterTableEntry_QKey_BSGraphicsRenderer {
void* BSTScatterTableEntry_QKey_BSGraphicsRenderer(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSGraphicsRenderer

// @f4 0x141d20550
namespace ns_BSMergeInstancedTriShape_QLookupTableBuffer {
struct Obj {
    char m_pad_0x0[0x178];
    void* m_value;
};

void* BSMergeInstancedTriShape_QLookupTableBuffer(Obj* self) { return self->m_value; }
}   // namespace ns_BSMergeInstancedTriShape_QLookupTableBuffer

// @f4 0x141d20560
namespace ns_BSGraphics_Renderer_QPreviousPosAdjust {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_Renderer_QPreviousPosAdjust()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (value241 != 0) {
        return (value241 + 0x2230);
    } else {
        const uint64_t value331 = BSGraphics_pDefaultContext;
        return (value331 + 0x2230);
    }
}
}   // namespace ns_BSGraphics_Renderer_QPreviousPosAdjust

// @f4 0x141d20810
namespace ns_BSGraphics_Renderer_RasterStateSetCullMode {
// The raster-state block sits 0x1b70 bytes past the renderer's current-state
// base.  A per-thread base is used when present, otherwise the module-wide one.
// src: PC_PDB_2019 0x141d20810
namespace BSGraphics {

enum class RasterStateCullMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xb8];   // +0x04
    uint32_t cullMode;    // +0xbc
};

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

class Renderer {
public:
    void RasterStateSetCullMode(RasterStateCullMode mode);
};

void Renderer::RasterStateSetCullMode(RasterStateCullMode mode)
{
    RasterStateBlock* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->cullMode != value) {
        state->flags |= 8u;
        state->cullMode = value;
    }
}

} // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_RasterStateSetCullMode

// @f4 0x141d20860
namespace ns_BSGraphics_Renderer_RasterStateSetFillMode {
namespace BSGraphics {

enum class RasterStateFillMode : uint32_t {
    kSolid = 0,
    kWireframe = 1,
    kPoint = 2
};

struct Renderer {
    struct State {
        uint32_t flags;
        uint8_t gap[0xb4];
        RasterStateFillMode fillMode;
    };

    void RasterStateSetFillMode(RasterStateFillMode mode);
};

} // namespace BSGraphics

extern __declspec(thread) void* BSGraphics_pCurContext;
extern void* BSGraphics_pDefaultContext;

// src: shared symbol map (PDB)
void BSGraphics::Renderer::RasterStateSetFillMode(RasterStateFillMode mode)
{
    void* state;
    if (BSGraphics_pCurContext) {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(BSGraphics_pCurContext) + 0x1b70);
    } else {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(BSGraphics_pDefaultContext) + 0x1b70);
    }

    BSGraphics::Renderer::State* data = reinterpret_cast<BSGraphics::Renderer::State*>(state);
    if (data->fillMode != mode) {
        data->flags |= 8;
        data->fillMode = mode;
    }
}
}   // namespace ns_BSGraphics_Renderer_RasterStateSetFillMode

// @f4 0x141d208b0
namespace ns_BSGraphics_Renderer_RasterStateSetScissorMode {
namespace BSGraphics {

enum class RasterStateScissorMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xc0];   // +0x04
    uint32_t scissorMode; // +0xc4
};

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void RasterStateSetScissorMode(RasterStateScissorMode mode);
};

void Renderer::RasterStateSetScissorMode(RasterStateScissorMode mode)
{
    RasterStateBlock* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->scissorMode != value) {
        state->flags |= 8u;
        state->scissorMode = value;
    }
}

} // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_RasterStateSetScissorMode

// @f4 0x141d20900
namespace ns_BSGraphics_RenderTargetManager_RecreateRenderTargets {
typedef void (*BSGraphics_RenderTargetManager_RecreateRenderTargets_Callback)();

struct BSGraphics_RenderTargetManager_RecreateRenderTargets_Owner
{
    void BSGraphics_RenderTargetManager_DestroyRenderTargets();
    void BSGraphics_RenderTargetManager_RecreateRenderTargets();

    uint8_t                unk000[0xfb8];
    BSGraphics_RenderTargetManager_RecreateRenderTargets_Callback callback; // 0xfb8
};

// Reasoned: does the base update, then runs the optional callback.
void BSGraphics_RenderTargetManager_RecreateRenderTargets_Owner::BSGraphics_RenderTargetManager_RecreateRenderTargets()
{
    BSGraphics_RenderTargetManager_DestroyRenderTargets();
    if (callback)
        callback();
}
}   // namespace ns_BSGraphics_RenderTargetManager_RecreateRenderTargets

// @f4 0x141d20930
namespace ns_BSTScatterTableBase_Rehash_BSGraphicsRenderer {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSGraphicsRenderer_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSGraphicsRenderer(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSGraphicsRenderer_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSGraphicsRenderer

// @f4 0x141d20a40
namespace ns_BSTObjectArena_RemoveHeadPage_BSGraphicsRenderer {
uint64_t BSTObjectArenaHeapAlloc_Deallocate(uint64_t, uint64_t);

uint64_t BSTObjectArena_RemoveHeadPage_BSGraphicsRenderer(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x400);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t callResult631 = BSTObjectArenaHeapAlloc_Deallocate(arg1, value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult631;
    } else {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x400) = value821;
        const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value931;
        result = value931;
    }
    return result;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSGraphicsRenderer

// @f4 0x141d20ac0
namespace ns_BSTObjectArena_Reserve_BSGraphicsRenderer {
struct Pool;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x400];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x8];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x400)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x408);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSGraphicsRenderer

// @f4 0x141d20b50
namespace ns_DirectX_SaveToDDSFile_DirectX_Image_u_long_wchar_t {
namespace DirectX {
enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};
struct Image {
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};
HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, LPCWSTR szFile);
// src: PC_PDB_2019 0x141d20b50
HRESULT SaveToDDSFile(const Image& image, DWORD flags, LPCWSTR szFile)
{
    TexMetadata mdata;
    memset( &mdata, 0, sizeof(mdata) );
    mdata.width = image.width;
    mdata.height = image.height;
    mdata.depth = 1;
    mdata.arraySize = 1;
    mdata.mipLevels = 1;
    mdata.format = image.format;
    mdata.dimension = TEX_DIMENSION_TEXTURE2D;

    return SaveToDDSFile( &image, 1, mdata, flags, szFile );
}
}
}   // namespace ns_DirectX_SaveToDDSFile_DirectX_Image_u_long_wchar_t

// @f4 0x141d20c10
namespace ns_BSTScatterTableKernel_SetAt_BSGraphicsRenderer_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSGraphicsRenderer_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGraphicsRenderer_2

// @f4 0x141d20d60
namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_ID3D11InputLayout {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSGraphicsRenderer(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSGraphicsRenderer(HashMap* map);

void BSTScatterTableBase_SetAtImpl_u_int64_ID3D11InputLayout(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSGraphicsRenderer(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSGraphicsRenderer(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int64_ID3D11InputLayout

// @f4 0x141d20e30
namespace ns_BSGraphics_Renderer_SetTextureMode {
struct StateBlock {
    char pad0[0x18];
    uint32_t dirtyMask;
    char pad1[0x360 - 0x1c];
    uint32_t valueA[16];
    uint32_t valueB[16];
};

struct RenderGlobals {
    char pad[0x1b70];
    StateBlock state;
};

extern __declspec(thread) RenderGlobals* BSGraphics_pCurContext;
extern RenderGlobals* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetTextureMode(int, uint32_t slot, uint32_t a, uint32_t b)
{
    RenderGlobals* g = BSGraphics_pCurContext;
    StateBlock* s;
    if (g)
        s = &g->state;
    else
        s = &BSGraphics_pDefaultContext->state;
    if (s->valueA[slot] != a) {
        s->valueA[slot] = a;
        s->dirtyMask |= 1u << slot;
    }
    if (s->valueB[slot] != b) {
        s->valueB[slot] = b;
        s->dirtyMask |= 1u << slot;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTextureMode

// @f4 0x141d20f30
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Shutdown

// @f4 0x141d20f60
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Shutdown

// @f4 0x141d20f90
namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_LineShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Shutdown

// @f4 0x141d20fc0
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_TriShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Shutdown

// @f4 0x141d20ff0
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Shutdown
