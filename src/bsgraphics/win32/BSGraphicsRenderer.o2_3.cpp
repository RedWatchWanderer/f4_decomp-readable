// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <d3d11.h>
#include <intrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x141d13960
namespace ns_BSGraphics_Renderer_GetScaleformTextureType {
class Source {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07(void** result);
};

// src: reasoned; asks the source the argument points to for a value (slot 7) and returns it. Name unknown.
void* BSGraphics_Renderer_GetScaleformTextureType(void* unused, Source* const* source)
{
    void* result;
    (*source)->Slot07(&result);
    return result;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformTextureType

// @f4 0x141d13990
namespace ns_BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget {
struct Entry {
    void* value;     // 00
    void* unk08[5];
};

struct Table {
    char unk000[0xa68];
    Entry entries[1];  // a68
};

// src: reasoned; the first pointer of 48-byte entry i. Name unknown.
void* BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget(const Table* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget

// @f4 0x141d139b0
namespace ns_BSGraphics_Renderer_GetScaleformSurfaceType {
struct Entry {
    void* unk00;     // 00
    void* unk08;     // 08
    void* value;     // 10
    void* unk18[3];
};

struct Table {
    char unk000[0xa68];
    Entry entries[1];  // a68
};

// src: reasoned; the third pointer of 48-byte entry i. Name unknown.
void* BSGraphics_Renderer_GetScaleformSurfaceType(const Table* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformSurfaceType

// @f4 0x141d139d0
namespace ns_BSGraphics_Renderer_GetScaleformDepthSurfaceType {
struct Entry {
    void* value;          // 00
    char unk08[0x90];
};

struct Table {
    char unk0000[0x1d60];
    Entry entries[1];  // 1d60
};

// src: reasoned; the first pointer of 0x98-byte entry i. Name unknown.
void* BSGraphics_Renderer_GetScaleformDepthSurfaceType(const Table* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformDepthSurfaceType

// @f4 0x141d139f0
namespace ns_BSGraphics_Renderer_GetScaleformRendererParameters {
// src: REASONED copies the observed fields in order.
void CopyQword58To0And60To8(const uint64_t* src, uint64_t* dest) {
    dest[0] = src[11];
    dest[1] = src[12];
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformRendererParameters

// @f4 0x141d13a10
namespace ns_BSGraphics_Renderer_ProcessCommandBuffer {
// src: PC_PDB_2019 0x141d13a10

// Private stand-ins until include/ has the renderer types. Member names are descriptive; bytes whose
// meaning is unknown are named by their offset.

// a waitable event: the handle comes first
class BSEventFlag
{
public:
    HANDLE hEvent;
};

class BSD3DResourceCreator
{
public:
    enum EscalationResourceId
    {
        ESCALATE_VERTEX_INDEX = 0,
        ESCALATE_SHADER_RESOURCE = 1
    };

    void EscalatePriorityForResource(const void* apResource, EscalationResourceId aeId);
    void Flush(ID3D11DeviceContext* apContext);
};

class BSDynamicTriShape;

template <class T>
struct BSTAtomicValue
{
    T Value;
};

namespace BSGraphics
{
    void SetDirtyStates(bool abCompute, bool abForce);

    // a vertex, index or raw buffer streamed in by the resource creator
    struct Buffer
    {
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
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;  // declared volatile in the game's PDB
    };

    // a structured buffer streamed in by the resource creator
    struct StructuredBuffer
    {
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

    // a constant buffer that may still be uploading
    struct ConstantBuffer
    {
        ID3D11Buffer* pBuffer;
        uint64_t unk008;
        BSEventFlag* pRequestEvent;
        unsigned int uiPending;
    };

    class DynamicTriShape
    {
    public:
        uint64_t uiVertexDesc;
        Buffer* pVertexBuffer;
    };

    class DynamicTriShapeDrawData
    {
    public:
        ID3D11Buffer* pBuffer;
        unsigned int uiOffset;
    };

    struct Texture
    {
        ID3D11ShaderResourceView* pShaderResourceView;
uint64_t unk008, unk010, unk018, unk020, unk028, unk030;
uint32_t unk038;
        uint8_t ucSamplerIndex;
    };

    struct SamplerSource
    {
uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
uint64_t unk040;
        unsigned int uiConstantCount;
    };

    struct RendererShadowState
    {
        unsigned int uiStateUpdateFlags;
uint32_t unk004;
uint64_t unk008;
uint32_t unk010;
        unsigned int uiVertexShaderState;
        unsigned int uiPixelShaderState;
uint32_t unk01c;
uint64_t unk020;
uint8_t unk028, unk029;
        bool bIndexedDraw;
uint8_t unk02b;
uint32_t unk02c;
uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0;
        int iDepthStencilMode;
        int iDepthStencilState;
        unsigned int unk0b0;
        unsigned int uiStencilRef;
        int iRasterCullMode;
        int iRasterState;
        int iRasterFillMode;
        int iRasterDepthBias;
        unsigned int uiBlendState;
uint32_t unk0cc;
uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148;
uint64_t unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
uint64_t unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
uint64_t unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;
uint64_t unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248;
uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308;
uint64_t unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348;
uint64_t unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388;
uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8;
uint64_t unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408;
uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448;
uint64_t unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488;
uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8;
uint64_t unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;
uint64_t unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588;
uint64_t unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608;
uint64_t unk610, unk618;
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
uint64_t unk650, unk658, unk660, unk668, unk670, unk678;
        uint64_t uiVertexDesc;
        SamplerSource* pSamplerSource;
uint64_t unk690, unk698, unk6a0;
        unsigned int uiTopology;
        unsigned int unk6ac;
    };

    struct Context
    {
        uint64_t unk000;
        ID3D11Buffer* pConstantBufferPool[540];
        ID3D11Buffer* pPixelConstantBuffer;
uint64_t unk10f0, unk10f8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168;
uint64_t unk1170, unk1178, unk1180, unk1188, unk1190, unk1198, unk11a0, unk11a8;
uint64_t unk11b0, unk11b8, unk11c0, unk11c8, unk11d0, unk11d8;
        ID3D11Buffer* pVertexConstantBufferPool[302];
        ID3D11Buffer* pCurrentPixelConstantBuffer;
uint64_t unk1b58, unk1b60, unk1b68;
        RendererShadowState ShadowState;
uint64_t unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298;
uint64_t unk22a0, unk22a8, unk22b0, unk22b8, unk22c0, unk22c8, unk22d0, unk22d8;
uint64_t unk22e0, unk22e8, unk22f0, unk22f8, unk2300, unk2308, unk2310, unk2318;
uint64_t unk2320, unk2328, unk2330, unk2338, unk2340, unk2348, unk2350, unk2358;
uint64_t unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
uint64_t unk23a0, unk23a8, unk23b0, unk23b8, unk23c0, unk23c8, unk23d0, unk23d8;
uint64_t unk23e0, unk23e8, unk23f0, unk23f8, unk2400, unk2408, unk2410, unk2418;
uint64_t unk2420, unk2428, unk2430, unk2438, unk2440, unk2448, unk2450, unk2458;
uint64_t unk2460, unk2468, unk2470, unk2478, unk2480, unk2488, unk2490, unk2498;
uint64_t unk24a0, unk24a8, unk24b0, unk24b8, unk24c0, unk24c8, unk24d0, unk24d8;
uint64_t unk24e0, unk24e8, unk24f0, unk24f8, unk2500, unk2508, unk2510, unk2518;
uint64_t unk2520, unk2528, unk2530, unk2538, unk2540, unk2548, unk2550, unk2558;
uint64_t unk2560, unk2568, unk2570, unk2578, unk2580, unk2588, unk2590, unk2598;
uint64_t unk25a0, unk25a8, unk25b0, unk25b8, unk25c0, unk25c8, unk25d0, unk25d8;
uint64_t unk25e0, unk25e8, unk25f0, unk25f8, unk2600, unk2608, unk2610, unk2618;
uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658;
uint64_t unk2660, unk2668, unk2670, unk2678, unk2680, unk2688, unk2690, unk2698;
uint64_t unk26a0, unk26a8, unk26b0, unk26b8, unk26c0, unk26c8, unk26d0, unk26d8;
uint64_t unk26e0, unk26e8, unk26f0, unk26f8, unk2700, unk2708, unk2710, unk2718;
uint64_t unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798;
uint64_t unk27a0, unk27a8, unk27b0, unk27b8, unk27c0, unk27c8, unk27d0, unk27d8;
uint64_t unk27e0, unk27e8, unk27f0, unk27f8, unk2800, unk2808, unk2810, unk2818;
uint64_t unk2820, unk2828, unk2830, unk2838, unk2840, unk2848, unk2850, unk2858;
uint64_t unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
uint64_t unk28a0, unk28a8, unk28b0, unk28b8, unk28c0, unk28c8, unk28d0, unk28d8;
uint64_t unk28e0, unk28e8, unk28f0, unk28f8, unk2900, unk2908, unk2910, unk2918;
uint64_t unk2920, unk2928, unk2930, unk2938, unk2940, unk2948, unk2950, unk2958;
uint64_t unk2960, unk2968, unk2970, unk2978, unk2980, unk2988, unk2990, unk2998;
uint64_t unk29a0, unk29a8, unk29b0, unk29b8, unk29c0, unk29c8, unk29d0, unk29d8;
uint64_t unk29e0, unk29e8, unk29f0, unk29f8, unk2a00, unk2a08, unk2a10, unk2a18;
uint64_t unk2a20, unk2a28, unk2a30, unk2a38, unk2a40, unk2a48, unk2a50, unk2a58;
uint64_t unk2a60, unk2a68, unk2a70, unk2a78, unk2a80, unk2a88, unk2a90, unk2a98;
uint64_t unk2aa0, unk2aa8, unk2ab0, unk2ab8, unk2ac0, unk2ac8, unk2ad0, unk2ad8;
uint64_t unk2ae0, unk2ae8, unk2af0, unk2af8, unk2b00, unk2b08, unk2b10, unk2b18;
uint64_t unk2b20, unk2b28, unk2b30, unk2b38, unk2b40, unk2b48, unk2b50, unk2b58;
uint64_t unk2b60, unk2b68, unk2b70, unk2b78, unk2b80, unk2b88, unk2b90, unk2b98;
uint64_t unk2ba0, unk2ba8, unk2bb0, unk2bb8, unk2bc0, unk2bc8, unk2bd0, unk2bd8;
uint64_t unk2be0, unk2be8, unk2bf0, unk2bf8, unk2c00, unk2c08, unk2c10, unk2c18;
uint64_t unk2c20, unk2c28, unk2c30, unk2c38, unk2c40, unk2c48, unk2c50, unk2c58;
uint64_t unk2c60, unk2c68, unk2c70, unk2c78, unk2c80, unk2c88, unk2c90, unk2c98;
uint64_t unk2ca0, unk2ca8, unk2cb0, unk2cb8, unk2cc0, unk2cc8, unk2cd0, unk2cd8;
uint64_t unk2ce0, unk2ce8, unk2cf0, unk2cf8, unk2d00, unk2d08, unk2d10, unk2d18;
uint64_t unk2d20, unk2d28, unk2d30, unk2d38, unk2d40, unk2d48, unk2d50, unk2d58;
uint64_t unk2d60, unk2d68, unk2d70, unk2d78, unk2d80, unk2d88, unk2d90, unk2d98;
uint64_t unk2da0, unk2da8, unk2db0, unk2db8, unk2dc0, unk2dc8, unk2dd0, unk2dd8;
uint64_t unk2de0, unk2de8, unk2df0, unk2df8, unk2e00, unk2e08, unk2e10, unk2e18;
uint64_t unk2e20, unk2e28, unk2e30, unk2e38, unk2e40, unk2e48, unk2e50, unk2e58;
uint64_t unk2e60, unk2e68, unk2e70;
        ID3D11Buffer* pCurrentVertexConstantBuffer;
        void* pCurrentVertexConstantData;
    };

    struct RendererData
    {
        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
    };

    class Renderer
    {
    public:
        void ProcessCommandBuffer(char** apBuffer);
        void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apShape, DynamicTriShape* apDynamicTriShape, DynamicTriShapeDrawData& arDrawData, unsigned int auiSize);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)(void);
        RendererData Data;
    };

    extern Renderer gRenderer;

    // one texture slot: the texture and its sampler states
    struct TextureCommand
    {
        unsigned int uiSlot;
        Texture** ppTexture;
        ID3D11SamplerState** ppSamplerStates;
    };

    // one buffer bound as a shader resource
    struct BufferCommand
    {
        union
        {
            StructuredBuffer* pStructuredBuffer;
            Buffer* pBuffer;
        };
        uint8_t ucSlot;
        uint8_t ucStage;
        uint8_t ucView;
    };

    // the state shared by all draws of one command
    struct CommandState
    {
        ID3D11InputLayout* pInputLayout;
        Buffer* pVertexBuffer;
        Buffer* pIndexBuffer;
        ConstantBuffer* pPixelConstants;
        ID3D11BlendState* pBlendState;
        unsigned int uiVertexStride;
    };

    // a command header, followed by constant data, texture commands, buffer commands and the state
    struct Command
    {
        unsigned int uiVertexConstantSize;
        uint8_t ucDrawCount;
        uint8_t ucTextureCount;
        uint8_t ucBufferCount;
        uint8_t ucStencilRef;
        unsigned int uiConstantSize;
        int iRasterState;
        int iDepthStencilState;
        unsigned int uiStartIndex[10];
        unsigned int uiIndexCount[10];
        unsigned int unk064;
        BSDynamicTriShape* pDynamicTriShape;
        Buffer* pIndexBuffer;
        uint64_t unk078;
        uint64_t unk080;
        char Data[1];
    };
}

class BSDynamicTriShape
{
public:
    void UnlockDynamicData();

uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
uint64_t unk140;
    BSGraphics::DynamicTriShape* pDynamicTriShape;
uint64_t unk150, unk158, unk160, unk168;
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
uint64_t unk178, unk180, unk188, unk190, unk198;
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;   // this thread's device context
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // this thread's renderer context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                      // the default renderer context
extern __declspec(thread) uint64_t fscratchS_BSGraphicsRenderer;
extern BSGraphics::RendererData* BSGraphics_pData;                 // the renderer data
extern const float BlendFactor_BSGraphicsRenderer[4];                         // the blend factor
const void* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* apShape);                // locks the dynamic data for reading
extern unsigned int BSGraphics_gState_uiFrameCount;                              // the frame counter
extern ID3D11DepthStencilState* BSGraphics_DepthStencilStateObject[][39];
extern ID3D11RasterizerState* BSGraphics_RasterStateObject[][3][9][2];

namespace BSGraphics
{
    // Q14: stand-in for the inline shadow-state accessor
    inline RendererShadowState* GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? &pcontext->ShadowState : &BSGraphics_pDefaultContext->ShadowState;
    }

    void WaitBufferUntilReady(Buffer* apBuffer, ID3D11DeviceContext* apContext);
    void WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest);
}

// @f4-second-body 0x141d09810
void BSGraphics::WaitBufferUntilReady(Buffer* apBuffer, ID3D11DeviceContext* apContext)
{
    if (apBuffer)
    {
        if (apBuffer->PendingRequests.Value > 0)
            BSGraphics_pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::ESCALATE_VERTEX_INDEX);
        while (apBuffer->PendingCopy)
            BSGraphics_pData->D3DResourceCreator->Flush(apContext);
        if (apBuffer->PendingRequests.Value > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
    }
}

// @f4-second-body 0x141d098d0
void BSGraphics::WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->PendingRequests.Value > 0)
        BSGraphics_pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::ESCALATE_SHADER_RESOURCE);
    if (apBuffer && apBuffer->PendingRequests.Value > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
}

void BSGraphics::Renderer::ProcessCommandBuffer(char** apBuffer)
{
    RendererShadowState* pstate = GetRendererShadowState();
    pstate->uiStateUpdateFlags &= ~0x20u;
    SetDirtyStates(false, false);
    if (pstate->uiTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
    {
        pstate->uiTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        BSGraphics_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }

    ID3D11Buffer* pbconstants = 0;
    Context* pcontext = BSGraphics_pCurContext;
    unsigned int uiConstantCount = pstate->pSamplerSource->uiConstantCount;
    if (uiConstantCount)
    {
        pcontext->pCurrentVertexConstantBuffer = pcontext->pVertexConstantBufferPool[uiConstantCount];
    }
    else
    {
        pcontext->pCurrentVertexConstantBuffer = 0;
        pcontext->pCurrentVertexConstantData = &fscratchS_BSGraphicsRenderer;
    }
    ID3D11Buffer* pvconstants = pcontext->pCurrentVertexConstantBuffer;

    Command* pcommand = (Command*)*apBuffer;
    if (pcommand->uiConstantSize)
    {
        pbconstants = BSGraphics_pCurContext->pPixelConstantBuffer;
        BSGraphics_pContext->VSSetConstantBuffers(10, 1, &pbconstants);
    }
    BSGraphics_pContext->VSSetConstantBuffers(2, 1, &pvconstants);
    pstate->pVertexConstantBuffer[2] = pvconstants;

    D3D11_MAPPED_SUBRESOURCE mappedData;
    ID3D11SamplerState* plastsampler[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    ID3D11InputLayout* plastlayout = 0;
    ID3D11BlendState* plastblend = 0;
    int iDepthStencilState = pstate->iDepthStencilState;
    int iRasterState = pstate->iRasterState;
    unsigned int uiStencilRef = pstate->uiStencilRef;

    do
    {
        ++apBuffer;
        _mm_prefetch(*apBuffer, _MM_HINT_T0);

        int iCommandRasterState = pcommand->iRasterState;
        unsigned int uiDrawCount = pcommand->ucDrawCount;
        unsigned int uiVertexConstantSize = pcommand->uiVertexConstantSize;
        unsigned int uiTextureCount = pcommand->ucTextureCount;
        unsigned int uiBufferCount = pcommand->ucBufferCount;
        unsigned int uiCommandStencilRef = pcommand->ucStencilRef;
        int iCommandDepthStencilState = pcommand->iDepthStencilState;
        BSDynamicTriShape* pdynamic = pcommand->pDynamicTriShape;

        if (uiDrawCount)
        {
            bool bdraw = false;
            for (unsigned int i = 0; i < uiDrawCount && !bdraw; ++i)
            {
                if (pcommand->uiIndexCount[i] > 0)
                    bdraw = true;
            }
            if (bdraw)
        {
            unsigned int uiConstantSize = pcommand->uiConstantSize;
            char* pconstants = pcommand->Data;
            char* pvertexconstants = pconstants + uiConstantSize;
            // The texture commands are only read here; the device calls below never write the command stream.
            TextureCommand* __restrict ptexture = (TextureCommand*)(pvertexconstants + uiVertexConstantSize);
            BufferCommand* pbuffercommand = (BufferCommand*)(ptexture + uiTextureCount);
            CommandState* pcommandstate = (CommandState*)(pbuffercommand + uiBufferCount);

            if (pbconstants)
            {
                {
                    Context* pcurrent = BSGraphics_pCurContext;
                    pcurrent->pCurrentPixelConstantBuffer = pcurrent->pConstantBufferPool[uiConstantSize >> 5];
                    D3D11_MAPPED_SUBRESOURCE mappedPixel;
                    BSGraphics_pContext->Map(pcurrent->pCurrentPixelConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedPixel);
                    memcpy_s(mappedPixel.pData, uiConstantSize >> 1, pconstants + (uiConstantSize >> 1), uiConstantSize >> 1);
                    if (pcurrent->pCurrentPixelConstantBuffer)
                        BSGraphics_pContext->Unmap(pcurrent->pCurrentPixelConstantBuffer, 0);
                    BSGraphics_pContext->VSSetConstantBuffers(9, 1, &pcurrent->pCurrentPixelConstantBuffer);
                }
                BSGraphics_pContext->Map(pbconstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
                memcpy(mappedData.pData, pconstants, uiConstantSize >> 1);
                BSGraphics_pContext->Unmap(pbconstants, 0);
            }

            if (pvconstants)
            {
                BSGraphics_pContext->Map(pvconstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
                memcpy(mappedData.pData, pvertexconstants, uiVertexConstantSize);
                BSGraphics_pContext->Unmap(pvconstants, 0);
            }

            ConstantBuffer* ppixelconstants = pcommandstate->pPixelConstants;
            if (ppixelconstants)
            {
                if (ppixelconstants->uiPending > 0)
                    WaitForSingleObjectEx(ppixelconstants->pRequestEvent->hEvent, INFINITE, FALSE);
                BSGraphics_pContext->PSSetConstantBuffers(2, 1, &ppixelconstants->pBuffer);
            }

            for (; ptexture != (TextureCommand*)pbuffercommand; ++ptexture)
            {
                BSGraphics_pContext->PSSetShaderResources(ptexture->uiSlot, 1, &(*ptexture->ppTexture)->pShaderResourceView);
                ID3D11SamplerState* pss = ptexture->ppSamplerStates[(*ptexture->ppTexture)->ucSamplerIndex];
                if (plastsampler[ptexture->uiSlot] != pss)
                {
                    plastsampler[ptexture->uiSlot] = pss;
                    BSGraphics_pContext->PSSetSamplers(ptexture->uiSlot, 1, &pss);
                }
            }

            for (; pbuffercommand != (BufferCommand*)pcommandstate; ++pbuffercommand)
            {
                ID3D11ShaderResourceView** ppview = 0;
                switch (pbuffercommand->ucView)
                {
                case 0:
                {
                    StructuredBuffer* pbuffer = pbuffercommand->pStructuredBuffer;
                    WaitStructuredBufferUntilReady(pbuffer, true);
                    ppview = &pbuffer->pShaderResource;
                    break;
                }
                case 1:
                {
                    Buffer* pbuffer = pbuffercommand->pBuffer;
                    WaitBufferUntilReady(pbuffercommand->pBuffer, BSGraphics_pContext);
                    ppview = &pbuffer->pShaderResource;
                    break;
                }
                }
                switch (pbuffercommand->ucStage)
                {
                case 0:
                    BSGraphics_pContext->VSSetShaderResources(pbuffercommand->ucSlot, 1, ppview);
                    break;
                case 1:
                    BSGraphics_pContext->PSSetShaderResources(pbuffercommand->ucSlot, 1, ppview);
                    break;
                }
            }

            ID3D11BlendState* pblend = pcommandstate->pBlendState;
            if (pblend != plastblend)
            {
                BSGraphics_pContext->OMSetBlendState(pblend, BlendFactor_BSGraphicsRenderer, 0xFFFFFFFF);
                plastblend = pblend;
            }

            if (iCommandRasterState != iRasterState)
            {
                iRasterState = iCommandRasterState;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[pstate->iRasterCullMode][iCommandRasterState][pstate->iRasterFillMode][pstate->iRasterDepthBias]);
            }

            if (iCommandDepthStencilState != iDepthStencilState || uiCommandStencilRef != uiStencilRef)
            {
                iDepthStencilState = iCommandDepthStencilState;
                uiStencilRef = uiCommandStencilRef;
                BSGraphics_pContext->OMSetDepthStencilState(BSGraphics_DepthStencilStateObject[pstate->iDepthStencilMode][iCommandDepthStencilState], uiCommandStencilRef);
            }

            if (pdynamic)
            {
                pdynamic->uiFrameCount = BSGraphics_gState_uiFrameCount;
                DynamicTriShape* pshape = pdynamic->pDynamicTriShape;
                DynamicTriShapeDrawData& rdrawdata = pdynamic->DynamicDrawData;
                void* pmapped = gRenderer.MapDynamicTriShapeDynamicData(pdynamic, pshape, rdrawdata, 0);
                unsigned int uiSize = pdynamic->uiDynamicDataSize;
                memcpy_s(pmapped, uiSize, BSDynamicTriShape_LockDynamicDataForRead(pdynamic), uiSize);
                pdynamic->UnlockDynamicData();
                ID3D11Buffer* pdynamicbuffer = rdrawdata.pBuffer;
                BSGraphics_pContext->Unmap(pdynamicbuffer, 0);

                unsigned int uioffsetA[2];
                unsigned int uistride[2];
                ID3D11Buffer* pbuffers[2];
                uistride[0] = (unsigned int)(pshape->uiVertexDesc << 2) & 0x3C;
                uistride[1] = (unsigned int)(pshape->uiVertexDesc >> 2) & 0x3C;
                uioffsetA[0] = pshape->pVertexBuffer->DataOffset;
                uioffsetA[1] = rdrawdata.uiOffset;
                WaitBufferUntilReady(pshape->pVertexBuffer, BSGraphics_pContext);
                pbuffers[0] = pshape->pVertexBuffer->pBuffer;
                pbuffers[1] = pdynamicbuffer;
                BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffsetA);
            }
            else if (pstate->bIndexedDraw)
            {
                Buffer* pvertexbuffer = pcommandstate->pVertexBuffer;
                WaitBufferUntilReady(pvertexbuffer, BSGraphics_pContext);
                BSGraphics_pContext->IASetVertexBuffers(0, 1, &pvertexbuffer->pBuffer, &pcommandstate->uiVertexStride, &pvertexbuffer->DataOffset);
            }
            else
            {
                BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
            }

            if (pstate->bIndexedDraw)
            {
                ID3D11InputLayout* playout = pcommandstate->pInputLayout;
                if (playout != plastlayout)
                {
                    plastlayout = playout;
                    BSGraphics_pContext->IASetInputLayout(playout);
                }
                Buffer* pindexbuffer = pcommand->pIndexBuffer;
                if (pindexbuffer)
                {
                    BSGraphics_pContext->IASetIndexBuffer(pindexbuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexbuffer->DataOffset);
                }
                else
                {
                    pindexbuffer = pcommandstate->pIndexBuffer;
                    WaitBufferUntilReady(pindexbuffer, BSGraphics_pContext);
                    BSGraphics_pContext->IASetIndexBuffer(pindexbuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexbuffer->DataOffset);
                }
                for (unsigned int i = 0; i < pcommand->ucDrawCount; ++i)
                {
                    if (pcommand->uiIndexCount[i])
                        BSGraphics_pContext->DrawIndexed(pcommand->uiIndexCount[i], pcommand->uiStartIndex[i], 0);
                }
            }
            else
            {
                plastlayout = 0;
                BSGraphics_pContext->IASetIndexBuffer(0, DXGI_FORMAT_UNKNOWN, 0);
                BSGraphics_pContext->IASetInputLayout(0);
                for (unsigned int i = 0; i < pcommand->ucDrawCount; ++i)
                {
                    if (pcommand->uiIndexCount[i])
                        BSGraphics_pContext->Draw(pcommand->uiIndexCount[i], 0);
                }
            }
        }

        }
        pcommand = (Command*)*apBuffer;
    } while (pcommand);

    pstate->uiVertexShaderState = 0xFFFF;
    pstate->uiPixelShaderState = 0xFFFF;
    pstate->uiVertexDesc = 0xFFFFFFFFFFFFFFFFull;
    pstate->pPixelConstantBuffer[2] = 0;
    pstate->uiStateUpdateFlags |= 0x10;
    pstate->iRasterState = iRasterState;
    pstate->iDepthStencilState = iDepthStencilState;
    pstate->uiBlendState = 0;
    pstate->uiStencilRef = uiStencilRef;
}
}   // namespace ns_BSGraphics_Renderer_ProcessCommandBuffer

// @f4 0x141d14410
namespace ns_BSGraphics_Renderer_BuildTextureCommandBuffer {
namespace BSGraphics
{
enum TextureAddressMode
{
    TAM_CLAMP = 0
};

enum TextureFilterMode
{
    TFM_POINT = 0
};

struct SamplerState
{
    unsigned char data[0x80];
};

class Texture
{
public:
    Texture();

    void* pRendererData;
    void* pTexture;
    __m128i qField10;
    void* pField20;
    void* pField28;
    void* pField30;
    unsigned int uiField38;
    unsigned int uiField3c;
};

struct CommandBufferTexture
{
    unsigned int uiSlot;
    Texture** ppTexture;
    SamplerState* pSampler;
};

class Renderer_d14410
{
public:
    void BuildTextureCommandBuffer(unsigned int auiSlot, Texture** apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apBuffer);
};
}

extern unsigned int S24_BSGraphicsRenderer;
extern unsigned int BSGraphics_gState_uiFrameCount;
extern BSGraphics::Texture Tex_BSGraphicsRenderer;
extern BSGraphics::Texture* pTex_BSGraphicsRenderer;
extern BSGraphics::SamplerState BSGraphics_SamplerStateObject[][5];

// src: PC_PDB_2019 0x141d14410
void BSGraphics::Renderer_d14410::BuildTextureCommandBuffer(unsigned int auiSlot, Texture** apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apBuffer)
{
    unsigned int guard = S24_BSGraphicsRenderer;
    if (!(guard & 1))
    {
        Tex_BSGraphicsRenderer.pTexture = nullptr;
        S24_BSGraphicsRenderer = guard | 1;
        unsigned int value = BSGraphics_gState_uiFrameCount;
        Tex_BSGraphicsRenderer.pField20 = nullptr;
        Tex_BSGraphicsRenderer.qField10 = _mm_setzero_si128();
        Tex_BSGraphicsRenderer.pField28 = nullptr;
        Tex_BSGraphicsRenderer.pField30 = nullptr;
        Tex_BSGraphicsRenderer.uiField3c = 0;
        Tex_BSGraphicsRenderer.uiField38 = value;
    }
    Tex_BSGraphicsRenderer.pRendererData = nullptr;
    apBuffer->uiSlot = auiSlot;
    if (!apTexture || !*apTexture)
        apTexture = &pTex_BSGraphicsRenderer;
    apBuffer->ppTexture = apTexture;
    apBuffer->pSampler = &BSGraphics_SamplerStateObject[aeAddressMode][aeFilterMode];
}
}   // namespace ns_BSGraphics_Renderer_BuildTextureCommandBuffer

// @f4 0x141d144b0
namespace ns_BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer {
struct Result {
    void* value;          // 00
    unsigned char kind;   // 08
    unsigned char flagA;  // 09
    unsigned char flagB;  // 0a
};

// src: reasoned; fills the result with the kind and value, both flags clear. Name unknown.
void BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer(void* unused, unsigned char kind, void* value, Result* result)
{
    result->kind = kind;
    result->flagA = 0;
    result->flagB = 0;
    result->value = value;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer

// @f4 0x141d144d0
namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer {
struct Result {
    void* value;          // 00
    unsigned char kind;   // 08
    unsigned char flagA;  // 09
    unsigned char flagB;  // 0a
};

// src: reasoned; fills the result with the kind and value, the second flag set. Name unknown.
void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer(void* unused, unsigned char kind, void* value, Result* result)
{
    result->kind = kind;
    result->flagA = 0;
    result->flagB = 1;
    result->value = value;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer

// @f4 0x141d144f0
namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_2 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Waitable
{
    char pad00[0x28];
    void** event;               // 0x28
    char pad30[0x44 - 0x30];
    uint32_t pending;           // 0x44
};

struct WaitResult
{
    Waitable* source; // 0x00
    uint8_t mode;               // 0x08
    uint8_t flag9;              // 0x09
    uint8_t ready;              // 0x0A
};

// Waits for the source's event while it has pending work, then fills the result.
void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_2(void* self, uint32_t mode, Waitable* source, WaitResult* result)
{
    if (source && source->pending > 0)
        WaitForSingleObjectEx(*source->event, 0xffffffff, 0);
    result->mode = (uint8_t)mode;
    result->flag9 = 0;
    result->ready = 1;
    result->source = source;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_2

// @f4 0x141d14550
namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3 {
typedef uint32_t (__stdcall *FUN_WaitForSingleObjectEx_t)(void* handle, uint32_t milliseconds, int alertable);
extern "C" FUN_WaitForSingleObjectEx_t imp_WaitForSingleObjectEx;

struct BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3_Handle {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void** unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3_Result {
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3_Handle* handle;
    uint8_t unk08;
    uint8_t unk0a;
    uint8_t unk09;
};

extern "C" void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3(uint32_t flags, uint32_t value, BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3_Handle* obj, BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3_Result* out)
{
    if (obj != nullptr && obj->unk44 > 0) {
        void* h = *obj->unk28;
        imp_WaitForSingleObjectEx(h, 0xFFFFFFFF, 0);
    }
    out->unk08 = (uint8_t)value;
    out->unk09 = 1;
    out->unk0a = 0;
    out->handle = obj;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3

// @f4 0x141d145f0
namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_BSGraphicsRenderer {
struct Thread
{
    uint8_t unknown000[0x28];
    void** handle;
    uint8_t unknown030[0x14];
    uint32_t count;
};

struct Result
{
    void* thread;
    uint8_t flag;
    uint8_t unknown009;
    uint8_t unknown00a;
};

void BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_BSGraphicsRenderer(uint32_t value, uint32_t flag, Thread* thread, Result* result)
{
    if (thread != NULL && thread->count > 0)
    {
        HANDLE handle = *thread->handle;
        WaitForSingleObjectEx(handle, INFINITE, FALSE);
    }
    result->flag = flag;
    result->unknown009 = 1;
    result->unknown00a = 1;
    result->thread = thread;
}
}   // namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_BSGraphicsRenderer

// @f4 0x141d14650
namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_BSGraphicsRenderer_2 {
struct Thread
{
    uint8_t unknown000[0x28];
    void** handle;
    uint8_t unknown030[0x14];
    uint32_t count;
};

struct Result
{
    void* thread;
    uint8_t flag;
    uint8_t unknown009;
    uint8_t unknown00a;
};

void BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_BSGraphicsRenderer_2(uint32_t value, uint32_t flag, Thread* thread, Result* result)
{
    if (thread != NULL && thread->count > 0)
    {
        HANDLE handle = *thread->handle;
        WaitForSingleObjectEx(handle, INFINITE, FALSE);
    }
    result->flag = flag;
    result->unknown009 = 1;
    result->unknown00a = 1;
    result->thread = thread;
}
}   // namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_BSGraphicsRenderer_2

// @f4 0x141d146b0
namespace ns_BSGraphics_Renderer_BuildDrawCommandBuffer {
// src: PC_PDB_2019 0x141d146b0

// Private stand-ins until include/ has the types. Layouts are from the
// 1.10.155 PDB records quoted in the row pack where given; the scatter
// table, context and request layouts below cover only the members this
// function touches and are unproven.

struct ID3D11BlendState;
struct ID3D11InputLayout;

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <typename TScatterKeyType, typename TScatterValueType, typename TScatterStorageType>
struct BSTScatterTableEntry
{
    TScatterKeyType key;
    TScatterValueType value;
    BSTScatterTableEntry* pNext;
};

template <typename TScatterKeyType>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TScatterKeyType& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <typename TScatterEntryType>
struct BSTScatterTableHeapAllocator
{
};

template <typename TScatterKeyType, typename TScatterValueType, typename TScatterStorageType, typename TScatterHashPolicyType, typename TScatterHeapAllocatorType, int TScatterTableParam>
struct BSTScatterTableTraits
{
    typedef TScatterKeyType KeyType;
    typedef TScatterValueType ValueType;
    typedef BSTScatterTableEntry<TScatterKeyType, TScatterValueType, TScatterStorageType> EntryType;
};

template <typename TScatterTraitsType>
class BSTScatterTableBase
{
public:
    typedef typename TScatterTraitsType::EntryType EntryType;
    typedef typename TScatterTraitsType::KeyType KeyType;
    typedef typename TScatterTraitsType::ValueType ValueType;

public:
    void Insert(KeyType aHashKey, const KeyType& aKey, const ValueType& aValue);

private:
    void Rehash();

protected:
    uint32_t unknown000;
    uint32_t uiBucketCount;
    uint32_t unknown008;
    uint32_t unknown00c;
    EntryType* pSentinelEntry;
    uint8_t unknown018[8];
    EntryType* pEntries;
};

template <typename TScatterTraitsType>
class BSTScatterTableKernel : public BSTScatterTableBase<TScatterTraitsType>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    template <typename TScatterFunctorType>
    bool SetAt(EntryType* apEntries, unsigned int aHash, const KeyType& aKey, const ValueType& aValue, TScatterFunctorType& aFunctor);

    bool GetAt(KeyType aKey, ValueType& aValue)
    {
        const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<KeyType>::Hash(aKey);
        EntryType* pEntry = 0;
        if (this->pEntries)
        {
            EntryType* pBucket = &this->pEntries[(this->uiBucketCount - 1) & uiHash];
            if (pBucket && pBucket->pNext)
            {
                do
                {
                    if (pBucket->key == aKey)
                    {
                        pEntry = pBucket;
                        break;
                    }
                    pBucket = pBucket->pNext;
                } while (pBucket && pBucket != this->pSentinelEntry);
            }
        }
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

};

template <typename TScatterTraitsType>
inline void BSTScatterTableBase<TScatterTraitsType>::Insert(KeyType aHashKey, const KeyType& aKey, const ValueType& aValue)
{
    typedef BSTScatterTableKernel<TScatterTraitsType> KernelType;
    KernelType* pKernel = static_cast<KernelType*>(this);
    const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<KeyType>::Hash(aHashKey);
    typename KernelType::NoOpPreviousValueFunctor functor;
    bool bInserted = pKernel->SetAt<typename KernelType::NoOpPreviousValueFunctor>(pEntries, uiHash, aKey, aValue, functor);
    while (!bInserted)
    {
        Rehash();
        bInserted = pKernel->SetAt<typename KernelType::NoOpPreviousValueFunctor>(pEntries, uiHash, aKey, aValue, functor);
    }
}

namespace BSGraphics
{
struct ImmutableConstantBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        uint8_t unknown000[8];
        uint32_t unknown008;
        uint32_t unknown00c;
        uint8_t unknown010[8];
    };

    BSGraphics::ImmutableConstantBuffer* AddImmutableConstantBufferToCreate(const BufferCreationRequest& aRequest, const void* apData);
};

namespace BSGraphics
{
struct ImmutableConstantBuffer;

class VertexBuffer
{
public:
    uint8_t unknown000[0x38];
    long unknown038;
};

class IndexBuffer
{
public:
    uint8_t unknown000[0x38];
    long unknown038;
};

// src: PDB 1.10.155 (member offsets)
class TriShape
{
public:
    unsigned __int64 uiVertexDesc;
    VertexBuffer* pVB;
    IndexBuffer* pIB;
    uint8_t unknown018[8];
};

// src: PDB 1.10.155 (member offset)
class VertexShader
{
public:
    uint8_t unknown000[0x60];
    unsigned __int64 uiShaderDesc;
    uint8_t unknown068[0x20];
};

enum AlphaBlendMode
{
};

enum AlphaBlendWriteMode
{
};

// src: PDB 1.10.155 (member offsets)
struct CommandBufferPlatform
{
    ID3D11InputLayout* pIl;
    VertexBuffer* pVb;
    IndexBuffer* pIb;
    ImmutableConstantBuffer* pPSPerGeometryConstants;
    ID3D11BlendState* pBlend;
    unsigned int uiStride;
    uint32_t unknown02c;
};

struct RendererShadowState
{
    uint8_t unknown000[0x688];
    VertexShader* pVertexShader;
};

typedef BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout*, BSTScatterTableDefaultKVStorage> >, 8> InputLayoutScatterTraits;
typedef BSTScatterTableKernel<InputLayoutScatterTraits> InputLayoutScatterTable;

// src: PDB 1.10.155 (the shadow state member at this offset)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2200[0xDB8];
    InputLayoutScatterTable InputLayoutCache;
};

struct RendererData
{
    uint8_t unknown000[8];
    BSD3DResourceCreator* D3DResourceCreator;
    uint8_t unknown010[0x25b0];
};

// src: PDB 1.10.155 (members and size)
class Renderer
{
public:
    void BuildDrawCommandBuffer(TriShape* apTrishape, CommandBufferPlatform* apBuffer, VertexShader* apVShader, AlphaBlendMode aeAlphaBlendMode, AlphaBlendWriteMode aeWriteMode, const char* apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char* apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize);

    bool bSkipNextPresent;
    uint8_t unknown001[0x7];
    void (*ResetRenderTargets)(void);
    RendererData Data;
};

ID3D11InputLayout* CreateInputLayout(unsigned __int64 aVertexDesc);

}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern CRITICAL_SECTION BSGraphics_InputLayoutLock;
extern ID3D11BlendState* BSGraphics_AlphaBlendStateObject[];

namespace BSGraphics
{

// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}
}

namespace BSGraphics
{

// src: PC_PDB_2019 0x141d146b0
void Renderer::BuildDrawCommandBuffer(TriShape* apTrishape, CommandBufferPlatform* apBuffer, VertexShader* apVShader, AlphaBlendMode aeAlphaBlendMode, AlphaBlendWriteMode aeWriteMode, const char* apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char* apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize)
{
    Context* pContext = BSGraphics_pCurContext;
    ID3D11InputLayout* pinputlayout;
    // Q14: register copy of the masked vertex descriptor used across the lock, while uivertexdesc backs SetAt's const-ref key
    unsigned __int64 uiKey = apTrishape->uiVertexDesc & apVShader->uiShaderDesc;
    unsigned __int64 uivertexdesc = uiKey;
    BSD3DResourceCreator::BufferCreationRequest request;
    ID3D11InputLayout* pLayout;

    EnterCriticalSection(&BSGraphics_InputLayoutLock);

    InputLayoutScatterTable& inputLayoutCache = pContext->InputLayoutCache;

    if (inputLayoutCache.GetAt(uiKey, pinputlayout))
    {
        pLayout = pinputlayout;
    }
    else
    {
        RendererShadowState& shadowState = GetRendererShadowState();
        VertexShader* pPreviousVertexShader = shadowState.pVertexShader; // Q14: the shadow state's previous vertex shader, restored after the insertion (the PDB lists no such local)
        shadowState.pVertexShader = apVShader;
        pLayout = CreateInputLayout(uiKey);
        pinputlayout = pLayout;
        inputLayoutCache.Insert(uiKey, uivertexdesc, pinputlayout);
        shadowState.pVertexShader = pPreviousVertexShader;
    }

    LeaveCriticalSection(&BSGraphics_InputLayoutLock);

    ID3D11BlendState* pBlend = BSGraphics_AlphaBlendStateObject[aeAlphaBlendMode * 26 + aeWriteMode];
    apBuffer->pIl = pLayout;
    apBuffer->pBlend = pBlend;
    apBuffer->pVb = apTrishape->pVB;
    apBuffer->pIb = apTrishape->pIB;
    InterlockedIncrement(&apTrishape->pIB->unknown038);
    InterlockedIncrement(&apTrishape->pVB->unknown038);
    apBuffer->uiStride = (unsigned int)((uivertexdesc << 2) & 0x3Cui64);

    if (apPixelConstantBuffer && aPixelConstantBufferSize)
    {
        request.unknown00c = aPixelConstantBufferSize;
        request.unknown008 = 3;
        apBuffer->pPSPerGeometryConstants = Data.D3DResourceCreator->AddImmutableConstantBufferToCreate(request, apPixelConstantBuffer);
    }
    else
    {
        apBuffer->pPSPerGeometryConstants = 0;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_BuildDrawCommandBuffer

// @f4 0x141d14910
namespace ns_BSGraphics_Renderer_CleanupCommandBuffer {
class BSEventFlag;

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
        unsigned int uiMaxDataSize, uiDataSize;
        LONG uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    struct ImmutableConstantBuffer
    {
        char unk00[0x1c];
        LONG uiRefCount;
    };

    struct CommandBufferPlatform
    {
        void* inputLayout;
        VertexBuffer* vertexBuffer;
        IndexBuffer* indexBuffer;
        ImmutableConstantBuffer* constantBuffer;
    };

    struct CommandHeader
    {
        unsigned int dataSize;
        unsigned char unk04, textureCount, shaderResourceCount, unk07;
        unsigned int dataOffset;
        char unk0C[0x88 - 0xc];
    };

    struct CommandBufferTexture { char data[24]; };
    struct CommandBufferShaderResource { char data[16]; };
}

class BSD3DResourceCreator
{
public:
    void AddBufferToRelease(BSGraphics::Buffer* __restrict);
    void AddImmutableConstantBufferToRelease(BSGraphics::ImmutableConstantBuffer* __restrict);
};

namespace BSGraphics
{
    class Renderer
    {
    public:
        void CleanupCommandBuffer(char* apBuffer);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        struct {
            void* shadowState;
            BSD3DResourceCreator* resourceCreator;
        } Data;
    };
}

// src: PC_PDB_2019 0x141d14910
void BSGraphics::Renderer::CleanupCommandBuffer(char* apBuffer)
{
    CommandHeader* header = reinterpret_cast<CommandHeader*>(apBuffer);
    const size_t resourcesSize = sizeof(CommandBufferTexture) * header->textureCount +
                                 sizeof(CommandBufferShaderResource) * header->shaderResourceCount;
    CommandBufferPlatform* platform = reinterpret_cast<CommandBufferPlatform*>(
        apBuffer + header->dataOffset + resourcesSize + header->dataSize + sizeof(CommandHeader));
    Buffer* vertices = platform->vertexBuffer;
    if (vertices && !InterlockedDecrement(&vertices->uiRefCount))
        Data.resourceCreator->AddBufferToRelease(vertices);
    Buffer* indices = platform->indexBuffer;
    if (indices && !InterlockedDecrement(&indices->uiRefCount))
        Data.resourceCreator->AddBufferToRelease(indices);
    if (platform->constantBuffer && !InterlockedDecrement(&platform->constantBuffer->uiRefCount))
        Data.resourceCreator->AddImmutableConstantBufferToRelease(platform->constantBuffer);
}
}   // namespace ns_BSGraphics_Renderer_CleanupCommandBuffer

// @f4 0x141d149c0
namespace ns_BSGraphics_Renderer_BuildDynamicTriShapeData {
extern __declspec(thread) unsigned int etMemContextS_2;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

// Sets the thread's memory context and puts the old one back.
class MemoryContextScope
{
public:
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

struct BufferCreationRequest
{
    unsigned char pad[8];
    unsigned int field1;
    unsigned int field2;
    unsigned char field3;
};

void* BSD3DResourceCreator_AddBufferToCreate(void* creator, const BufferCreationRequest& request, void* data);

namespace BSGraphics
{
    struct DynamicTriShapeData { void* pVB; unsigned int DataStride; };
    class Renderer {};
}

// src: PC_PDB_2019 0x141d149c0
void BSGraphics_Renderer_BuildDynamicTriShapeData(BSGraphics::Renderer* self, BSGraphics::DynamicTriShapeData& arDynTriShapeData, unsigned int aDynamicDataSize)
{
    MemoryContextScope context(0x28);

    unsigned int stride = (aDynamicDataSize + 15) & ~15u;
    arDynTriShapeData.DataStride = stride;

    unsigned int scaled = stride * 5;
    BufferCreationRequest request;
    request.field1 = 4;
    request.field2 = scaled;
    request.field3 = BSD3DResourceCreator_bCreateBypassHeap;

    arDynTriShapeData.pVB = BSD3DResourceCreator_AddBufferToCreate(*(void**)((char*)self + 0x18), request, nullptr);

}
}   // namespace ns_BSGraphics_Renderer_BuildDynamicTriShapeData

// @f4 0x141d14a60
namespace ns_BSGraphics_Renderer_CleanupDynamicTriShapeData {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSGraphics
{
    class Buffer
    {
    public:
        char unk00[0x38];
        volatile long uiRefCount;  // 38
    };

    struct DynamicTriShapeData
    {
        Buffer* pVertexBuffer;
    };

    class Renderer
    {
    public:
        void CleanupDynamicTriShapeData(DynamicTriShapeData& arDynTriShapeData);
    };
}

class BSD3DResourceCreator
{
public:
    void AddBufferToRelease(BSGraphics::Buffer* __restrict apBuffer);
};

extern BSD3DResourceCreator* BSGraphics_gRenderer_Data_D3DResourceCreator;

// src: function signature from the pack
void BSGraphics::Renderer::CleanupDynamicTriShapeData(DynamicTriShapeData& arDynTriShapeData)
{
    MemoryContextScope context(0x28);
    Buffer* pBuffer = arDynTriShapeData.pVertexBuffer;
    if (pBuffer)
    {
        if (_InterlockedDecrement(&pBuffer->uiRefCount) == 0)
            BSGraphics_gRenderer_Data_D3DResourceCreator->AddBufferToRelease(pBuffer);
        arDynTriShapeData.pVertexBuffer = 0;
    }
}
}   // namespace ns_BSGraphics_Renderer_CleanupDynamicTriShapeData

// @f4 0x141d14ae0
namespace ns_BSGraphics_Renderer_CreateContext {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern char MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
}

struct ID3D11DeviceContext;

struct ID3D11Device {
    virtual void vfn00() = 0;
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual void vfn07() = 0;
    virtual void vfn08() = 0;
    virtual void vfn09() = 0;
    virtual void vfn10() = 0;
    virtual void vfn11() = 0;
    virtual void vfn12() = 0;
    virtual void vfn13() = 0;
    virtual void vfn14() = 0;
    virtual void vfn15() = 0;
    virtual void vfn16() = 0;
    virtual void vfn17() = 0;
    virtual void vfn18() = 0;
    virtual void vfn19() = 0;
    virtual void vfn20() = 0;
    virtual void vfn21() = 0;
    virtual void vfn22() = 0;
    virtual void vfn23() = 0;
    virtual void vfn24() = 0;
    virtual void vfn25() = 0;
    virtual void vfn26() = 0;
    virtual int32_t CreateDeferredContext(uint32_t aContextFlags, ID3D11DeviceContext** ppDeferredContext) = 0;
};

extern ID3D11Device* BSGraphics_pDevice;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, uint32_t aAlignment, bool aAligned);
};

struct ScopedContextGuard {
    uint32_t uiPrevContext;

    ScopedContextGuard(uint32_t aNewContext) {
        uiPrevContext = etMemContextS_2;
        etMemContextS_2 = aNewContext;
    }

    ~ScopedContextGuard() {
        etMemContextS_2 = uiPrevContext;
    }
};

namespace BSGraphics {
    class Context {
    public:
        Context() throw();

        static void* operator new(size_t aSize) {
            return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
        }

        ID3D11DeviceContext* pDeferredContext;
        uint8_t pad08[12272 - 8];
    };

    void CreateDynamicGeometryBuffer(Context* apContext);
    void CreateConstantBuffers(Context* apContext);

    class Renderer {
    public:
        Context* CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics);
    };
}

// src: PC_PDB_2019 0x141d14ae0
BSGraphics::Context* BSGraphics::Renderer::CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics) {
    (void)aCreateComputeContext;
    (void)aCreateAsyncComputeDeviceContext;
    (void)aDynamicBufferHeapSize;
    (void)aUseFastSemantics;

    ScopedContextGuard tempMemContext26(0x18);

    BSGraphics::Context* pContext = new BSGraphics::Context();

    if (aCreateDeferredContext) {
        BSGraphics_pDevice->CreateDeferredContext(0, &pContext->pDeferredContext);
    }

    BSGraphics::CreateDynamicGeometryBuffer(pContext);
    BSGraphics::CreateConstantBuffers(pContext);
    return pContext;
}
}   // namespace ns_BSGraphics_Renderer_CreateContext

// @f4 0x141d14bc0
namespace ns_BSGraphics_Renderer_DestroyContext {
// src: PC_PDB_2019 0x141d14bc0
namespace BSGraphics
{
    // Reference-counted device object: the interface method at vtable slot 2 drops one reference.
    struct IRefCounted
    {
        virtual void QueryInterface() = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
    };

    struct ID3D11DeviceContext : IRefCounted
    {
    };

    struct ID3D11Buffer : IRefCounted
    {
    };

    struct ID3D11Query : IRefCounted
    {
    };

    struct ConstantGroup
    {
        ID3D11Buffer* pBuffers[4];
    };

    struct RendererShadowState
    {
        ID3D11Buffer* pUnk00[290];
    };

    // One bucket of the input-layout scatter table.
    struct InputLayoutEntry
    {
        unsigned int uiCRC;
        unsigned int uiUnk04;
        IRefCounted* pLayout;
        void* pInUse;
    };

    struct InputLayoutMap
    {
        unsigned int uiUnk00;
        unsigned int uiUnk04;
        unsigned int uiUnk08;
        unsigned int uiSize;
        unsigned int uiUnk10;
        unsigned int uiUnk14;
        unsigned int uiUnk18;
        unsigned int uiUnk1C;
        unsigned int uiUnk20;
        unsigned int uiUnk24;
        InputLayoutEntry* pEntries;
    };

    class Context
    {
    public:
        ID3D11DeviceContext* pDeferredContext;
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
        RendererShadowState ShadowState;
        RendererShadowState LastDrawCallShadowState;
        ID3D11Buffer* pDynamicVertexBuffer[8];
        ID3D11Query* pDynamicVertexBufferAvailQuery[8];
        int bDynamicVertexBufferAvail[8];
        unsigned int uiCurrentDynamicVertexBuffer;
        unsigned int uiCurrentDynamicVertexBufferOffset;
        ID3D11Buffer* pSharedParticleIndexBuffer;
        ID3D11Buffer* pSharedParticleStaticBuffer;
        ID3D11Buffer* VertexConstantBuffersA[9];
        ID3D11Buffer* PixelConstantBuffersA[9];
        ID3D11Buffer* DomainConstantBuffersA[9];
        ID3D11Buffer* HullConstantBuffersA[9];
        ID3D11Buffer* ComputeConstantBuffersA[9];
        InputLayoutMap InputLayoutMap;
        ID3D11Buffer* pParticleShaderInputLayout;
    };

    extern "C" void BSGraphics_DestroyConstantBuffers(Context* apContext);

    class Renderer
    {
    public:
        void DestroyContext(Context* apContext);
    };
}

void BSGraphics::Renderer::DestroyContext(BSGraphics::Context* apContext)
{
    if (apContext->pDeferredContext)
    {
        apContext->pDeferredContext->Release();
        apContext->pDeferredContext = 0;
    }

    BSGraphics_DestroyConstantBuffers(apContext);

    for (unsigned int i = 0; i < 8; i++)
        apContext->pDynamicVertexBuffer[i]->Release();

    apContext->pSharedParticleIndexBuffer->Release();
    apContext->pSharedParticleStaticBuffer->Release();

    BSGraphics::InputLayoutMap* pMap = &apContext->InputLayoutMap;
    BSGraphics::InputLayoutEntry* pEntries = pMap->pEntries;

    if (pEntries)
    {
        unsigned int uiCount = pMap->uiSize;

        while (uiCount--)
        {
            if (pEntries->pInUse)
            {
                pEntries->pLayout->Release();
                pEntries->pInUse = 0;
            }

            pEntries++;
        }
    }
    else
    {
        pMap->uiSize = 0;
    }

    pMap->uiUnk10 = pMap->uiSize;
    pMap->uiUnk14 = pMap->uiSize;

    if (apContext->pParticleShaderInputLayout)
        apContext->pParticleShaderInputLayout->Release();
}
}   // namespace ns_BSGraphics_Renderer_DestroyContext

// @f4 0x141d14cb0
namespace ns_BSGraphics_Renderer_SetContext {
struct ID3D11DeviceContext;

namespace BSGraphics {
	class Context {
	public:
		ID3D11DeviceContext* pDeferredContext;   // 0x00
	};

	class Renderer {
	public:
		void SetContext(Context* apContext);
	};
}

extern BSGraphics::Context* BSGraphics_pDefaultContext;           // default context
extern ID3D11DeviceContext* BSGraphics_pMainContext;           // immediate device context
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d14cb0
void BSGraphics::Renderer::SetContext(Context* apContext)
{
	Context* ctx = apContext ? apContext : BSGraphics_pDefaultContext;
	BSGraphics_pCurContext = ctx;
	BSGraphics_pContext = ctx->pDeferredContext ? ctx->pDeferredContext : BSGraphics_pMainContext;
}
}   // namespace ns_BSGraphics_Renderer_SetContext

// @f4 0x141d14d00
namespace ns_BSGraphics_Renderer_SetSRGB {
extern "C" {
    unsigned int BSGraphics_MakeSRGB(unsigned int fmt);
}

struct FormatDesc {
    char unk00[5];
    unsigned char fmt;
};

// src: PC_PDB_2019 0x141d14d00
void fn_141d14d00(FormatDesc* desc, bool srgb) {
    int f = desc->fmt;
    if (srgb) {
        f = (int)BSGraphics_MakeSRGB((unsigned int)f);
    } else {
        switch (f) {
        case 0x1d: f = 0x1c; break;
        case 0x48: f = 0x47; break;
        case 0x4b: f = 0x4a; break;
        case 0x4e: f = 0x4d; break;
        case 0x5b: f = 0x57; break;
        case 0x5d: f = 0x58; break;
        case 0x63: f = 0x62; break;
        default: break;
        }
    }
    desc->fmt = (unsigned char)f;
}
}   // namespace ns_BSGraphics_Renderer_SetSRGB

// @f4 0x141d14e40
namespace ns_BSGraphics_Renderer_IsBufferWritePending {
// An object with a pointer at +0x20.
struct Holder
{
	void* unk00;      // 00
	void* unk08;      // 08
	void* unk10;      // 10
	void* unk18;      // 18
	void* m_pointer;  // 20
};

// True when the object holds a pointer at +0x20. The first argument is not read.
bool BSGraphics_Renderer_IsBufferWritePending(void* a_unused, const Holder* a_holder)
{
	return a_holder->m_pointer != 0;
}
}   // namespace ns_BSGraphics_Renderer_IsBufferWritePending

// @f4 0x141d14e50
namespace ns_BSGraphics_Renderer_CreateRenderTarget {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSTLocklessQueue
{
    template <class T, unsigned int SIZE, unsigned int FLAGS>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();
    private:
        char cData[0xa00];
    };
}

extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> FreeRenderTargets_Queued_QueueA_0;   // the render target indices given back
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> FreeRenderTargets_Free_QueueA_0;   // the emptied index holders
extern long RenderTargetCount_2;                           // the next new render target index
extern ID3D11Device* BSGraphics_pDevice;                  // the device

namespace BSGraphics
{
    // src: PC_PDB_2019 (RenderTargetProperties: size, format, the copy/unordered-access/mip flags, the mip level and
    // the render target whose texture a mip view uses)
    struct RenderTargetProperties
    {
        unsigned int uiWidth;              // 0x00
        unsigned int uiHeight;             // 0x04
        DXGI_FORMAT eFormat;               // 0x08
        unsigned int uiClearColor;         // 0x0c
        bool bCopyable;                    // 0x10
        bool bSupportUnorderedAccess;      // 0x11
        bool bAllowMipGeneration;          // 0x12
        int iMipLevel;                     // 0x14
        unsigned int uiTextureTarget;      // 0x18
    };

    // src: PC_PDB_2019 (RenderTarget, 0x30 bytes: its texture and copy, and their views)
    struct RenderTarget
    {
        ID3D11Texture2D* pTexture;                 // 0x00
        ID3D11Texture2D* pCopyTexture;             // 0x08
        ID3D11RenderTargetView* pRTView;           // 0x10
        ID3D11ShaderResourceView* pSRView;         // 0x18
        ID3D11ShaderResourceView* pCopySRView;     // 0x20
        ID3D11UnorderedAccessView* pUAView;        // 0x28
    };

    class Renderer
    {
    protected:
        unsigned int CreateRenderTarget(int aId, const wchar_t* apName, const RenderTargetProperties& aProperties);

    public:
        char cData[0xa68];
        RenderTarget pRenderTargets[1];   // 0xa68
    };
}

// Creates a render target: a new texture with its views, or views on one mip level of another target's texture.
// Returns the index the target was given.
// src: PC_PDB_2019 0x141d14e50
unsigned int BSGraphics::Renderer::CreateRenderTarget(int aId, const wchar_t* apName, const RenderTargetProperties& aProperties)
{
    ScopedMemoryContext tempMemContext23(0x25);
    unsigned int uiIndex;
    unsigned int* pFreeIndex = FreeRenderTargets_Queued_QueueA_0.Next();
    if (pFreeIndex)
    {
        uiIndex = *pFreeIndex;
        FreeRenderTargets_Free_QueueA_0.Add(pFreeIndex);
    }
    else
    {
        uiIndex = _InterlockedIncrement(&RenderTargetCount_2) - 1;
    }

    if (aProperties.iMipLevel == -1)
    {
        D3D11_TEXTURE2D_DESC desc;
        desc.Width = aProperties.uiWidth;
        desc.Height = aProperties.uiHeight;
        desc.MipLevels = !aProperties.bAllowMipGeneration;
        desc.ArraySize = 1;
        desc.Format = aProperties.eFormat;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = aProperties.bSupportUnorderedAccess
            ? D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET | D3D11_BIND_UNORDERED_ACCESS
            : D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        if (aProperties.bAllowMipGeneration)
            desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        BSGraphics_pDevice->CreateTexture2D(&desc, 0, &pRenderTargets[uiIndex].pTexture);
        BSGraphics_pDevice->CreateRenderTargetView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pRTView);
        BSGraphics_pDevice->CreateShaderResourceView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pSRView);
        if (aProperties.bSupportUnorderedAccess)
            BSGraphics_pDevice->CreateUnorderedAccessView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pUAView);
        if (aProperties.bCopyable)
        {
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            BSGraphics_pDevice->CreateTexture2D(&desc, 0, &pRenderTargets[uiIndex].pCopyTexture);
            BSGraphics_pDevice->CreateShaderResourceView(pRenderTargets[uiIndex].pCopyTexture, 0, &pRenderTargets[uiIndex].pCopySRView);
        }
    }
    else
    {
        D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
        rtvDesc.Format = aProperties.eFormat;
        rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        rtvDesc.Texture2D.MipSlice = aProperties.iMipLevel;
        BSGraphics_pDevice->CreateRenderTargetView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &rtvDesc, &pRenderTargets[uiIndex].pRTView);

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        srvDesc.Format = aProperties.eFormat;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;
        srvDesc.Texture2D.MostDetailedMip = aProperties.iMipLevel;
        BSGraphics_pDevice->CreateShaderResourceView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &srvDesc, &pRenderTargets[uiIndex].pSRView);

        if (aProperties.bSupportUnorderedAccess)
        {
            D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc = {};
            uavDesc.Format = aProperties.eFormat;
            uavDesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
            uavDesc.Texture2D.MipSlice = aProperties.iMipLevel;
            BSGraphics_pDevice->CreateUnorderedAccessView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &uavDesc, &pRenderTargets[uiIndex].pUAView);
        }
    }
    return uiIndex;
}
}   // namespace ns_BSGraphics_Renderer_CreateRenderTarget

// @f4 0x141d16400
namespace ns_BSGraphics_AllocateAndMapDynamicVertexBuffer {
namespace BSGraphics
{
	// Per-thread render context. Real class name from the symbol map (Context::Context at 0x141d09960, which
	// zeroes uiCurrentBuffer and uiCurrentOffset with one qword store). Only the fields this function uses.
	struct Context
	{
		char                 unknown[0x2D90];   // a qword at 0, two RendererShadowState at 0x1B70 and 0x2480 (see ctor); not used here
		ID3D11Buffer*        pBuffers[8];
		ID3D11Query*         pQueries[8];
		unsigned int         uiQueryDone[8];
		unsigned int         uiCurrentBuffer;
		unsigned int         uiCurrentOffset;
	};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

namespace BSGraphics
{
	// src: PC_PDB_2019 0x141d16400
	void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* apContext, unsigned int aSize, unsigned int& aOutOffset, unsigned int& aOutBufferIndex)
	{
		unsigned int uiOffset = BSGraphics_pCurContext->uiCurrentOffset;
		unsigned int uiIndex = BSGraphics_pCurContext->uiCurrentBuffer;
		unsigned int uiEnd = uiOffset + aSize;

		if (uiEnd > 0x100000) {
			uiOffset = 0;
			uiEnd = aSize;
			BSGraphics_pCurContext->uiQueryDone[uiIndex] = 0;
			apContext->End(BSGraphics_pCurContext->pQueries[uiIndex]);
			uiIndex++;
			if (uiIndex >= 8)
				uiIndex = 0;
		}

		unsigned int* pQueryDone = &BSGraphics_pCurContext->uiQueryDone[uiIndex];
		if (!*pQueryDone) {
			ID3D11Query* pQuery = BSGraphics_pCurContext->pQueries[uiIndex];
			unsigned int uiFlags = D3D11_ASYNC_GETDATA_DONOTFLUSH;
			HRESULT hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			while (FAILED(hr) || !*pQueryDone) {
				Sleep(1);
				uiFlags = 0;
				hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			}
		}
		D3D11_MAPPED_SUBRESOURCE mappedData;
		apContext->Map(BSGraphics_pCurContext->pBuffers[uiIndex], 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedData);
		BSGraphics_pCurContext->uiCurrentBuffer = uiIndex;
		aOutOffset = uiOffset;
		aOutBufferIndex = uiIndex;
		BSGraphics_pCurContext->uiCurrentOffset = uiEnd;
		return (char*)mappedData.pData + uiOffset;
	}
}
}   // namespace ns_BSGraphics_AllocateAndMapDynamicVertexBuffer

// @f4 0x141d16570
namespace ns_BSGraphics_AllocateEventQuery {
struct ID3D11Query;

struct D3D11_QUERY_DESC { uint32_t Query; uint32_t MiscFlags; };

struct ID3D11Device
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual long CreateQuery(const D3D11_QUERY_DESC* pQueryDesc, ID3D11Query** ppQuery);    // 0xc0
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
struct PtrMultiProdCons { T* Next(); };
}

extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryPool_2;
extern ID3D11Device* BSGraphics_pDevice;

inline ID3D11Device& GetDevice() { return *BSGraphics_pDevice; }

namespace BSGraphics {
// src: PC_PDB_2019 0x141d16570
ID3D11Query* AllocateEventQuery()
{
    ID3D11Query* presult = EventQueryPool_2.Next();
    if (!presult)
    {
        D3D11_QUERY_DESC queryDesc = {};
        GetDevice().CreateQuery(&queryDesc, &presult);
    }
    return presult;
}
}
}   // namespace ns_BSGraphics_AllocateEventQuery

// @f4 0x141d165c0
namespace ns_BSGraphics_ReleaseEventQuery {
extern "C" uint8_t BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(void* self, void* arg);
extern "C" void* EventQueryPool_2;

extern "C" void BSGraphics_ReleaseEventQuery(void* self)
{
    if (BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(&EventQueryPool_2, self) == 0) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Func)(void*);
        Func fn = reinterpret_cast<Func>(vtable[2]);
        fn(self);
    }
}
}   // namespace ns_BSGraphics_ReleaseEventQuery

// @f4 0x141d16600
namespace ns_BSGraphics_InitEventQueries {
extern "C" ID3D11Device* BSGraphics_pDevice;
struct EventQueryQueue {
    ID3D11Query* entries[256];
    volatile long start;
    char padding0[124];
    volatile long fetched;
    char padding1[124];
    volatile long published;
    char padding2[124];
    volatile long allocated;
};
extern "C" EventQueryQueue EventQueryPool_2;  // EventQueryPool

namespace BSGraphics {
    static inline void AddEventQuery(ID3D11Query* query)
    {
        unsigned int ticket = EventQueryPool_2.allocated;
        for (;;) {
            const unsigned int next = ticket + 1;
            if (((next ^ EventQueryPool_2.fetched) & 255u) == 0) {
                Sleep(0);
            } else if (_InterlockedCompareExchange(&EventQueryPool_2.allocated, next, ticket) == ticket) {
                break;
            }
            ticket = EventQueryPool_2.allocated;
        }
        EventQueryPool_2.entries[ticket & 255u] = query;

        unsigned int ready = EventQueryPool_2.published;
        while (EventQueryPool_2.entries[ready & 255u] && EventQueryPool_2.published != EventQueryPool_2.allocated &&
               _InterlockedCompareExchange(&EventQueryPool_2.published, ready + 1, ready) == ready) {
            ready = EventQueryPool_2.published;
        }
    }

    // src: PC_PDB_2019 0x141d16600
    void InitEventQueries()
    {
        for (size_t i = 0; i < 128; ++i) {
            D3D11_QUERY_DESC queryDesc = { D3D11_QUERY_EVENT, 0 };
            ID3D11Query* pquery = 0;
            BSGraphics_pDevice->CreateQuery(&queryDesc, &pquery);
            AddEventQuery(pquery);
        }
    }
}
}   // namespace ns_BSGraphics_InitEventQueries

// @f4 0x141d166e0
namespace ns_BSGraphics_ShutdownEventQueries {
namespace BSTLocklessQueue {
template <class T, unsigned Capacity, unsigned Flags> class PtrMultiProdCons {
public:
    T* Next();
    T* Pop();

    __declspec(align(128)) T* slots[Capacity];
    __declspec(align(128)) volatile long readClaim;
    __declspec(align(128)) volatile long readCommit;
    __declspec(align(128)) volatile long writeCommit;
};
}

typedef BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryQueue;
extern "C" EventQueryQueue EventQueryPool_2;

template <class T, unsigned Capacity, unsigned Flags>
inline T* BSTLocklessQueue::PtrMultiProdCons<T, Capacity, Flags>::Pop()
{
    long claim = readClaim;
    while (claim != writeCommit) {
        const long nextClaim = static_cast<long>(static_cast<unsigned long>(claim) + 1);
        if (_InterlockedCompareExchange(&readClaim, nextClaim, claim) == claim) {
            const size_t slot = static_cast<size_t>(claim) & (Capacity - 1);
            T* query = slots[slot];
            slots[slot] = nullptr;

            long commit = readCommit;
            while (!slots[static_cast<size_t>(readCommit) & (Capacity - 1)] &&
                   readCommit != readClaim &&
                   _InterlockedCompareExchange(
                       &readCommit, static_cast<long>(static_cast<unsigned long>(commit) + 1), commit) == commit)
                commit = readCommit;
            return query;
        }
        claim = readClaim;
    }
    return nullptr;
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d166e0
void ShutdownEventQueries()
{
    EventQueryQueue& queries = EventQueryPool_2;
    for (ID3D11Query* query = queries.Next(); query; query = queries.Pop())
        query->Release();
}
}
}   // namespace ns_BSGraphics_ShutdownEventQueries

// @f4 0x141d167e0
namespace ns_BSGraphics_GetFormatBPP {
namespace BSGraphics
{
    // Texture/render-target format; values follow DXGI_FORMAT.
    enum Format
    {
        FORMAT_UNKNOWN = 0
    };

    unsigned int GetFormatBPP(Format aeFormat);
}

// src: PC_PDB_2019 0x141d167e0
unsigned int BSGraphics::GetFormatBPP(BSGraphics::Format aeFormat)
{
    unsigned int uiBPP = 0;
    switch (aeFormat)
    {
    case 1:
    case 2:
    case 3:
    case 4:
        uiBPP = 128;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        uiBPP = 96;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        uiBPP = 64;
        break;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
        uiBPP = 32;
        break;
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
        uiBPP = 16;
        break;
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
        uiBPP = 8;
        break;
    }
    return uiBPP;
}
}   // namespace ns_BSGraphics_GetFormatBPP

// @f4 0x141d168a0
namespace ns_BSGraphics_AllocateUCodeBuffer {
// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage (cbuffer)
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

extern char* BSGraphics_pUCodeBuffer;           // the preallocated microcode buffer
extern unsigned int uiOffset_BSGraphicsRenderer;    // uiOffset: bytes handed out so far

namespace BSGraphics
{
    void* AllocateUCodeBuffer(unsigned int auiSize);

    // src: PC_PDB_2019 0x141d168a0
    // Hands out microcode space from the preallocated buffer, or from the heap once the buffer is used up.
    void* AllocateUCodeBuffer(unsigned int auiSize)
    {
        void* pResult;
        if (uiOffset_BSGraphicsRenderer + auiSize < 0x408800)
            pResult = BSGraphics_pUCodeBuffer + uiOffset_BSGraphicsRenderer;
        else
            pResult = MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
        uiOffset_BSGraphicsRenderer += auiSize;
        return pResult;
    }
}
}   // namespace ns_BSGraphics_AllocateUCodeBuffer

// @f4 0x141d16920
namespace ns_BSGraphics_SetDirtyRenderTargets {
namespace BSGraphics
{
    // src: PC_PDB_2019 enum BSGraphics::SetRenderTargetMode (enumerator names reasoned from their use here)
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_CLEAR_DEPTH = 1,
        SRTM_CLEAR_STENCIL = 2,
        SRTM_RESTORE = 3,
        SRTM_NO_CLEAR = 4,
        SRTM_FORCE_COPY_RESTORE = 5,
    };

    // src: PC_PDB_2019 struct BSGraphics::RendererShadowState (2320 bytes; gaps for the members not used here)
    struct RendererShadowState
    {
        int uiDirty;                                              // 0x000
        int uiVSTextureDirty;                                     // 0x004
        int uiVSTextureStateDirty;                                // 0x008
        int uiDSTextureDirty;                                     // 0x00c
        int uiDSTextureStateDirty;                                // 0x010
        int uiPSTextureDirty;                                     // 0x014
        int uiPSTextureStateDirty;                                // 0x018
        int uiCSTextureDirty;                                     // 0x01c
        int uiCSTextureStateDirty;                                // 0x020
        int uiCSUAVDirty;                                         // 0x024
        bool bReadOnlyDepth;                                      // 0x028
        bool bReadOnlyStencil;                                    // 0x029
        bool UsesVertexIndexBuffer;                               // 0x02a
        int iRenderTargets[8];                                    // 0x02c
        int iDepthStencil;                                        // 0x04c
        int iDepthStencilSlice;                                   // 0x050
        int iCubeMapRenderTarget;                                 // 0x054
        int iCubeMapRenderTargetView;                             // 0x058
        SetRenderTargetMode eSetRenderTargetMode[8];              // 0x05c
        SetRenderTargetMode eSetDepthStencilMode;                 // 0x07c
        SetRenderTargetMode eSetCubeMapRenderTargetMode;          // 0x080
        unsigned char ucUnknown084[0x8e0 - 0x84];                 // 0x084: viewport, depth, raster, blend and texture states
        float ClearColor[4];                                      // 0x8e0
        float PreviousClearColor[4];                              // 0x8f0
        unsigned char ClearStencil;                               // 0x900
        unsigned char ucUnknown901[0x910 - 0x901];                // 0x901: the members after the clear values
    };

    // src: reasoned layout (the per-thread renderer context: its shadow state and the state saved for a restore)
    struct RendererContext
    {
        unsigned char ucUnknown0000[0x1b70];                      // 0x0000: constant buffers and the rest of the context
        RendererShadowState kShadowState;                         // 0x1b70
        RendererShadowState kSavedShadowState;                    // 0x2480
    };

    // src: reasoned layout (render target views by target index, from the access offsets)
    struct RenderTargetData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11Texture2D* pTextureCopy;                            // 0x08
        ID3D11RenderTargetView* pRTV;                             // 0x10
        ID3D11ShaderResourceView* pSRV;                           // 0x18
        ID3D11ShaderResourceView* pSRVCopy;                       // 0x20
        ID3D11UnorderedAccessView* pUAV;                          // 0x28
    };

    // src: reasoned layout (one depth view per slice for each read-only combination)
    struct DepthStencilData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11DepthStencilView* pViews[4];                        // 0x08
        ID3D11DepthStencilView* pReadOnlyDepthViews[4];           // 0x28
        ID3D11DepthStencilView* pReadOnlyStencilViews[4];         // 0x48
        ID3D11DepthStencilView* pReadOnlyViews[4];                // 0x68
        ID3D11ShaderResourceView* pDepthSRV;                      // 0x88
        ID3D11ShaderResourceView* pStencilSRV;                    // 0x90
    };

    // src: reasoned layout (one render target view per cube face)
    struct CubeMapRenderTargetData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11RenderTargetView* pCubeSideRTV[6];                  // 0x08
        ID3D11ShaderResourceView* pSRV;                           // 0x38
    };

    // src: reasoned layout (the renderer's target tables, from the access offsets)
    struct RendererData
    {
        unsigned char ucUnknown000[0xa58];                        // 0x000: device, swap chains, windows
        RenderTargetData pRenderTargets[101];                     // 0xa58
        DepthStencilData pDepthStencils[13];                      // 0x1ee8
        CubeMapRenderTargetData pCubeMapRenderTargets[2];         // 0x26b0
    };

    void SetDirtyRenderTargets();
}

extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern BSGraphics::RendererData* BSGraphics_pData;
extern bool BSGraphics_Renderer_bContextRollOptimEnabledS;

// src: PC_PDB_2019 0x141d16920
void BSGraphics::SetDirtyRenderTargets()
{
    RendererShadowState& kState = BSGraphics_pCurContext ? BSGraphics_pCurContext->kShadowState : BSGraphics_pDefaultContext->kShadowState;
    if (kState.uiDirty & 1)
    {
        ID3D11RenderTargetView* prt[8];
        unsigned int uiCount;
        if (kState.iCubeMapRenderTarget != -1)
        {
            uiCount = 1;
            prt[0] = BSGraphics_pData->pCubeMapRenderTargets[kState.iCubeMapRenderTarget].pCubeSideRTV[kState.iCubeMapRenderTargetView];
            if (kState.eSetCubeMapRenderTargetMode == SRTM_CLEAR)
            {
                BSGraphics_pContext->ClearRenderTargetView(prt[0], kState.ClearColor);
                kState.eSetCubeMapRenderTargetMode = SRTM_RESTORE;
            }
        }
        else
        {
            for (uiCount = 0; uiCount < 8 && kState.iRenderTargets[uiCount] != -1; ++uiCount)
            {
                prt[uiCount] = BSGraphics_pData->pRenderTargets[kState.iRenderTargets[uiCount]].pRTV;
                if (kState.eSetRenderTargetMode[uiCount] == SRTM_CLEAR)
                {
                    BSGraphics_pContext->ClearRenderTargetView(prt[uiCount], kState.ClearColor);
                    kState.eSetRenderTargetMode[uiCount] = SRTM_RESTORE;
                }
            }
        }

        if (kState.eSetDepthStencilMode == SRTM_CLEAR || kState.eSetDepthStencilMode == SRTM_FORCE_COPY_RESTORE)
        {
            kState.bReadOnlyDepth = false;
            kState.bReadOnlyStencil = false;
        }
        else if (kState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH)
        {
            kState.bReadOnlyDepth = false;
        }
        else if (kState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL)
        {
            kState.bReadOnlyStencil = false;
        }
        ID3D11DepthStencilView** ppDepthViews;
        if (kState.bReadOnlyDepth && kState.bReadOnlyStencil)
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pReadOnlyViews;
        else if (kState.bReadOnlyDepth)
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pReadOnlyDepthViews;
        else if (kState.bReadOnlyStencil)
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pReadOnlyStencilViews;
        else
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pViews;

        const int iSlice = kState.iDepthStencilSlice;
        if (ppDepthViews[iSlice])
        {
            unsigned int uiClearFlags = 0;
            if (kState.eSetDepthStencilMode == SRTM_CLEAR || kState.eSetDepthStencilMode == SRTM_FORCE_COPY_RESTORE)
                uiClearFlags = D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL;
            else if (kState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL)
                uiClearFlags = D3D11_CLEAR_STENCIL;
            else if (kState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH)
                uiClearFlags = D3D11_CLEAR_DEPTH;
            if (uiClearFlags)
            {
                BSGraphics_pContext->ClearDepthStencilView(ppDepthViews[iSlice], uiClearFlags, 1.0f, 0);
                kState.eSetDepthStencilMode = SRTM_RESTORE;
            }
        }
        if (uiCount)
        {
            BSGraphics_pContext->OMSetRenderTargets(uiCount, prt, ppDepthViews[iSlice]);
        }
        else
        {
            ID3D11RenderTargetView* pnullView = 0;
            BSGraphics_pContext->OMSetRenderTargets(1, &pnullView, ppDepthViews[iSlice]);
        }
        if (BSGraphics_Renderer_bContextRollOptimEnabledS)
        {
            RendererShadowState& kSaved = BSGraphics_pCurContext ? BSGraphics_pCurContext->kSavedShadowState : BSGraphics_pDefaultContext->kSavedShadowState;
            kSaved.bReadOnlyDepth = kState.bReadOnlyDepth;
            memcpy_s(kSaved.iRenderTargets, sizeof(kSaved.iRenderTargets), kState.iRenderTargets, sizeof(kState.iRenderTargets));
            kSaved.iDepthStencil = kState.iDepthStencil;
            kSaved.iDepthStencilSlice = kState.iDepthStencilSlice;
            kSaved.iCubeMapRenderTarget = kState.iCubeMapRenderTarget;
            kSaved.iCubeMapRenderTargetView = kState.iCubeMapRenderTargetView;
            memcpy_s(kSaved.eSetRenderTargetMode, sizeof(kSaved.eSetRenderTargetMode), kState.eSetRenderTargetMode,
                     sizeof(kState.eSetRenderTargetMode));
            kSaved.eSetDepthStencilMode = kState.eSetDepthStencilMode;
            kSaved.eSetCubeMapRenderTargetMode = kState.eSetCubeMapRenderTargetMode;
        }
    }
}
}   // namespace ns_BSGraphics_SetDirtyRenderTargets

// @f4 0x141d16c00
namespace ns_BSGraphics_SetDirtyStates {
// Flushes the dirty parts of the cached render state to the device context.

struct Viewport
{
    float x, y, w, h, minZ, maxZ;
};

class DeviceContext
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void PSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x40
    virtual void v09();
    virtual void PSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x50
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void IASetInputLayout(void* layout); // 0x88
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void IASetPrimitiveTopology(uint32_t topology); // 0xc0
    virtual void VSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0xc8
    virtual void VSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0xd0
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void OMSetBlendState(void* state, const float* factor, uint32_t mask); // 0x118
    virtual void OMSetDepthStencilState(void* state, uint32_t ref); // 0x120
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void RSSetState(void* state); // 0x158
    virtual void RSSetViewports(uint32_t count, const Viewport* viewports); // 0x160
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void DSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x1f8
    virtual void v64();
    virtual void DSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x208
    virtual void v66();
    virtual void CSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x218
    virtual void CSSetUnorderedAccessViews(uint32_t start, uint32_t count, void* const* views, const uint32_t* counts); // 0x220
    virtual void v69();
    virtual void CSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x230
};

struct VertexShader
{
    uint8_t  pad00[0x60];
    uint64_t inputMask; // 0x60
};

struct RenderState
{
    uint32_t      dirty;            // 0x000
    uint32_t      vsViewDirty;      // 0x004
    uint32_t      vsSamplerDirty;   // 0x008
    uint32_t      dsViewDirty;      // 0x00c
    uint32_t      dsSamplerDirty;   // 0x010
    uint32_t      psViewDirty;      // 0x014
    uint32_t      psSamplerDirty;   // 0x018
    uint32_t      csViewDirty;      // 0x01c
    uint32_t      csSamplerDirty;   // 0x020
    uint32_t      csAccessDirty;    // 0x024
    uint8_t       pad028[2];
    uint8_t       useLayout;        // 0x02a
    uint8_t       pad02b[0x65];
    Viewport      viewport;         // 0x090
    int32_t       depthMode;        // 0x0a8
    int32_t       stencilMode;      // 0x0ac
    int32_t       depthOverride;    // 0x0b0
    uint32_t      stencilRef;       // 0x0b4
    int32_t       fillMode;         // 0x0b8
    int32_t       cullMode;         // 0x0bc
    int32_t       depthBias;        // 0x0c0
    int32_t       scissor;          // 0x0c4
    int32_t       blendMode;        // 0x0c8
    int32_t       blendAlpha;       // 0x0cc
    int32_t       blendWrite;       // 0x0d0
    uint8_t       blendFlag;        // 0x0d4
    uint32_t      blendExtra;       // 0x0d8
    int32_t       vsAddress[16];    // 0x0dc
    int32_t       vsFilter[16];     // 0x11c
    void*         vsViews[16];      // 0x160
    uint32_t      vsLevel[16];      // 0x1e0
    int32_t       dsAddress[16];    // 0x220
    int32_t       dsFilter[16];     // 0x260
    void*         dsViews[16];      // 0x2a0
    uint32_t      dsLevel[16];      // 0x320
    int32_t       psAddress[16];    // 0x360
    int32_t       psFilter[16];     // 0x3a0
    void*         psViews[16];      // 0x3e0
    uint32_t      psLevel[16];      // 0x460
    int32_t       csAddress[16];    // 0x4a0
    int32_t       csFilter[16];     // 0x4e0
    void*         csViews[16];      // 0x520
    uint32_t      csLevel[16];      // 0x5a0
    void*         csAccess[20];     // 0x5e0
    uint64_t      vertexDesc;       // 0x680
    VertexShader* vertexShader;     // 0x688
    uint8_t       pad690[0x18];
    uint32_t      topology;         // 0x6a8
    uint8_t       pad6ac[0x264];
};

bool BSTScatterTableKernel_SetAt_BSGraphicsRenderer(struct LayoutMap* map, struct LayoutEntry* entries, uint32_t hash, uint64_t* key, void** value, uint32_t* slot);
void BSTScatterTableBase_Rehash_BSGraphicsRenderer(struct LayoutMap* map);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct LayoutEntry
{
    uint64_t     key;
    void*        value;
    LayoutEntry* next;
};

struct LayoutMap
{
    uint32_t     pad00;
    uint32_t     capacity;  // 0x04
    uint32_t     freeCount;
    uint32_t     lastFree;
    LayoutEntry* sentinel;  // 0x10
    void*        pad18;
    LayoutEntry* entries;   // 0x20

    LayoutEntry* Find(LayoutEntry* table, uint32_t hash, uint64_t key) const
    {
        LayoutEntry* result = 0;
        if (table) {
            LayoutEntry* e = &table[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(uint64_t key, void*& value, uint32_t& hash) const
    {
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        LayoutEntry* e = Find(entries, hash, key);
        bool ok = e != 0;
        if (ok)
            value = e->value;
        return ok;
    }

    void Insert(uint32_t hash, const uint64_t& key, void* const& value, uint32_t& slot)
    {
        while (!BSTScatterTableKernel_SetAt_BSGraphicsRenderer(this, entries, hash, const_cast<uint64_t*>(&key), const_cast<void**>(&value), &slot))
            BSTScatterTableBase_Rehash_BSGraphicsRenderer(this);
    }
};

struct RendererData
{
    uint8_t     pad0000[0x1b70];
    RenderState state;         // 0x1b70
    RenderState shadow;        // 0x2480
    uint8_t     pad2d90[0x228];
    LayoutMap   layouts;       // 0x2fb8
};

struct RendererOwner
{
    void* unk00;
    void* unk08;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern RendererData* BSGraphics_pDefaultContext;
extern RendererOwner* BSGraphics_pData;
extern uint8_t BSGraphics_Renderer_bContextRollOptimEnabledS;
extern void* BSGraphics_DepthStencilStateObject[][39];
extern void* BSGraphics_DepthStencilExStateObject[];
extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* BSGraphics_AlphaBlendStateObject[][2][13];
extern void* BSGraphics_SamplerStateObject[][5][16];
extern const float BlendFactor_BSGraphicsRenderer_2[4];

void BSD3DResourceCreator_Flush(void* a, DeviceContext* context);
bool BSGraphics_RendererShadowState_QSameStates(RenderState* state, RenderState* shadow);
void BSGraphics_SetDirtyRenderTargets();
void* BSGraphics_CreateInputLayout(uint64_t desc);

extern __declspec(thread) DeviceContext* BSGraphics_pContext;

static inline RenderState* GetState()
{
    RendererData* d = BSGraphics_pCurContext;
    if (d)
        return &d->state;
    return &BSGraphics_pDefaultContext->state;
}

static inline RenderState* GetShadow()
{
    RendererData* d = BSGraphics_pCurContext;
    if (d)
        return &d->shadow;
    return &BSGraphics_pDefaultContext->shadow;
}

static inline void* GetDepthState(int32_t depth, int32_t stencil)
{
    return BSGraphics_DepthStencilStateObject[depth][stencil];
}

void BSGraphics_SetDirtyStates(bool shadersOnly, bool keepLayout)
{
    RenderState* __restrict state = GetState();
    BSD3DResourceCreator_Flush(BSGraphics_pData->unk08, BSGraphics_pContext);
    if (state->dirty) {
        RenderState* shadow = GetShadow();
        bool targets = (state->dirty & 1) != 0;
        if (BSGraphics_Renderer_bContextRollOptimEnabledS && shadow->dirty != 0xffffffff && BSGraphics_RendererShadowState_QSameStates(state, shadow))
            state->dirty = 0;
        shadow->dirty = 0;
        if ((shadersOnly && targets) || (state->dirty & 1))
            BSGraphics_SetDirtyRenderTargets();
        if (state->dirty & 2) {
            Viewport* vp = &state->viewport;
            BSGraphics_pContext->RSSetViewports(1, vp);
            shadow->viewport.x = vp->x;
            shadow->viewport.y = vp->y;
            shadow->viewport.w = vp->w;
            shadow->viewport.h = vp->h;
            shadow->viewport.minZ = vp->minZ;
            shadow->viewport.maxZ = vp->maxZ;
        }
        uint32_t flags = state->dirty;
        if (flags & 4) {
            int32_t over = state->depthOverride;
            if (over == 0)
                BSGraphics_pContext->OMSetDepthStencilState(GetDepthState(state->depthMode, state->stencilMode), state->stencilRef);
            else
                BSGraphics_pContext->OMSetDepthStencilState(BSGraphics_DepthStencilExStateObject[over], 0xff);
            shadow->depthMode = state->depthMode;
            shadow->depthOverride = over;
            shadow->stencilMode = state->stencilMode;
            shadow->stencilRef = state->stencilRef;
        }
        if (flags & 8) {
            DeviceContext* context = BSGraphics_pContext;
            int32_t fill = state->fillMode;
            int32_t cull = state->cullMode;
            int32_t bias = state->depthBias;
            int32_t scissor = state->scissor;
            context->RSSetState(BSGraphics_RasterStateObject[fill][cull][bias][scissor]);
            shadow->fillMode = fill;
            shadow->cullMode = cull;
            shadow->depthBias = bias;
            shadow->scissor = scissor;
        }
        if (flags & 0x10) {
            DeviceContext* context = BSGraphics_pContext;
            int32_t mode = state->blendMode;
            int32_t alpha = state->blendAlpha;
            int32_t write = state->blendWrite;
            context->OMSetBlendState(BSGraphics_AlphaBlendStateObject[mode][alpha][write], BlendFactor_BSGraphicsRenderer_2, 0xffffffff);
            shadow->blendFlag = state->blendFlag;
            shadow->blendMode = mode;
            shadow->blendExtra = state->blendExtra;
            shadow->blendAlpha = alpha;
            shadow->blendWrite = write;
        }
        if (!shadersOnly) {
            if (!keepLayout && (flags & 0x20)) {
                VertexShader* shader = state->vertexShader;
                if (shader) {
                    if (state->useLayout) {
                        uint64_t desc = shader->inputMask & state->vertexDesc;
                        uint64_t key = desc;
                        RendererData* data = BSGraphics_pCurContext;
                        void* layout;
                        uint32_t slot;
                        if (!data->layouts.Lookup(desc, layout, slot)) {
                            layout = BSGraphics_CreateInputLayout(desc);
                            void* created = layout;
                            uint32_t hash;
                            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, desc, 0);
                            data->layouts.Insert(hash, key, created, slot);
                        }
                        BSGraphics_pContext->IASetInputLayout(layout);
                        shadow->vertexDesc = state->vertexDesc;
                        shadow->vertexShader = shader;
                    } else {
                        BSGraphics_pContext->IASetInputLayout(0);
                    }
                }
            }
            if (flags & 0x40) {
                uint32_t topology = state->topology;
                BSGraphics_pContext->IASetPrimitiveTopology(topology);
                shadow->topology = topology;
            }
            if (keepLayout)
                flags &= 0x20;
            else
                flags = 0;
            state->dirty = flags;
        }
    }

    if (!shadersOnly) {
        unsigned long i;
        uint32_t mask;
        while (state->csAccessDirty) {
            _BitScanForward(&i, state->csAccessDirty);
            state->csAccessDirty &= ~(1 << i);
            BSGraphics_pContext->CSSetUnorderedAccessViews(i, 1, &state->csAccess[i], 0);
        }
        mask = state->vsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->vsSamplerDirty = mask;
            BSGraphics_pContext->VSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->vsAddress[i]][state->vsFilter[i]][state->vsLevel[i]]);
        }
        while (state->vsViewDirty) {
            _BitScanForward(&i, state->vsViewDirty);
            state->vsViewDirty &= ~(1 << i);
            BSGraphics_pContext->VSSetShaderResources(i, 1, &state->vsViews[i]);
        }
        mask = state->dsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->dsSamplerDirty = mask;
            BSGraphics_pContext->DSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->dsAddress[i]][state->dsFilter[i]][state->dsLevel[i]]);
        }
        while (state->dsViewDirty) {
            _BitScanForward(&i, state->dsViewDirty);
            state->dsViewDirty &= ~(1 << i);
            BSGraphics_pContext->DSSetShaderResources(i, 1, &state->dsViews[i]);
        }
        mask = state->psSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->psSamplerDirty = mask;
            BSGraphics_pContext->PSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->psAddress[i]][state->psFilter[i]][state->psLevel[i]]);
        }
        mask = state->csSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->csSamplerDirty = mask;
            BSGraphics_pContext->CSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->csAddress[i]][state->csFilter[i]][state->csLevel[i]]);
        }
        while (state->psViewDirty) {
            _BitScanForward(&i, state->psViewDirty);
            state->psViewDirty &= ~(1 << i);
            BSGraphics_pContext->PSSetShaderResources(i, 1, &state->psViews[i]);
        }
        while (state->csViewDirty) {
            _BitScanForward(&i, state->csViewDirty);
            state->csViewDirty &= ~(1 << i);
            BSGraphics_pContext->CSSetShaderResources(i, 1, &state->csViews[i]);
        }
    }
}
}   // namespace ns_BSGraphics_SetDirtyStates

// @f4 0x141d18040
namespace ns_BSGraphics_CreateConstantBuffers {
// Creates the renderer's pools of dynamic constant buffers: for each pool, one buffer for every multiple of 16 bytes
// up to the pool's limit (slot 0 stays unused), then three single buffers of fixed sizes.

typedef unsigned int UINT;

enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3,
};

enum D3D11_BIND_FLAG
{
    D3D11_BIND_CONSTANT_BUFFER = 0x4,
};

enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000,
};

// The Direct3D 11 buffer description.  src: Windows SDK (d3d11.h)
struct D3D11_BUFFER_DESC
{
    UINT ByteWidth;           // 00
    D3D11_USAGE Usage;        // 04
    UINT BindFlags;           // 08
    UINT CPUAccessFlags;      // 0C
    UINT MiscFlags;           // 10
    UINT StructureByteStride; // 14
};

struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Buffer;

// The start of the Direct3D 11 device interface.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const D3D11_BUFFER_DESC* desc, const D3D11_SUBRESOURCE_DATA* initialData,
                                        ID3D11Buffer** buffer) = 0;
};

extern ID3D11Device* BSGraphics_pDevice;

struct ConstantBufferCache
{
    uint64_t unk00; // 00
    ID3D11Buffer* buffers8[541]; // 8: one buffer per 16-byte size below 0x21D0
    ID3D11Buffer* buffers10F0[20]; // 10F0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1190[10]; // 1190: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers11E0[28]; // 11E0: one buffer per 16-byte size below 0x1C0
    ID3D11Buffer* buffers12C0[20]; // 12C0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1360[10]; // 1360: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers13B0[20]; // 13B0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1450[20]; // 1450: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers14F0[10]; // 14F0: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers1540[20]; // 1540: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers15E0[36]; // 15E0: one buffer per 16-byte size below 0x240
    ID3D11Buffer* buffers1700[20]; // 1700: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers17A0[40]; // 17A0: one buffer per 16-byte size below 0x280
    ID3D11Buffer* buffers18E0[20]; // 18E0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1980[20]; // 1980: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1A20[34]; // 1A20: one buffer per 16-byte size below 0x220
    ID3D11Buffer* unk1B30;   // 1B30
    ID3D11Buffer* unk1B38;   // 1B38
    ID3D11Buffer* unk1B40;   // 1B40
    ID3D11Buffer* unk1B48;   // 1B48
};

void BSGraphics_CreateConstantBuffers(ConstantBufferCache* cache)
{
    D3D11_BUFFER_DESC desc;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;

    for (uint32_t index = 1; index < 541; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers8[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers10F0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1190[index]);
    }
    for (uint32_t index = 1; index < 28; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers11E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers12C0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1360[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers13B0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1450[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers14F0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1540[index]);
    }
    for (uint32_t index = 1; index < 36; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers15E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1700[index]);
    }
    for (uint32_t index = 1; index < 40; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers17A0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers18E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1980[index]);
    }
    for (uint32_t index = 1; index < 34; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->buffers1A20[index]);
    }

    desc.ByteWidth = 0x2F0;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->unk1B38);
    desc.ByteWidth = 0x240;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->unk1B40);
    desc.ByteWidth = 0xFFF0;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, &cache->unk1B48);
}
}   // namespace ns_BSGraphics_CreateConstantBuffers

// @f4 0x141d18450
namespace ns_BSGraphics_CreateDynamicGeometryBuffer {
struct ID3D11Buffer;
struct ID3D11Query;
struct ID3D11Device;
enum D3D11_USAGE { D3D11_USAGE_DEFAULT, D3D11_USAGE_IMMUTABLE, D3D11_USAGE_DYNAMIC };
enum {
  D3D11_BIND_VERTEX_BUFFER = 1,
  D3D11_BIND_INDEX_BUFFER = 2,
  D3D11_CPU_ACCESS_WRITE = 0x10000,
  D3D11_QUERY_EVENT = 0
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags, StructureByteStride;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
struct DeviceMethods {
  void *unknownMethods[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const D3D11_SUBRESOURCE_DATA *,
                       ID3D11Buffer **);
  void *resourceAndStateMethods[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
namespace DirectX {
namespace PackedVector {
inline unsigned short XMConvertFloatToHalf(float value) {
  unsigned bits = *reinterpret_cast<const unsigned *>(&value);
  unsigned sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  unsigned mantissa;
  if (bits > 0x47ffefff) {
    mantissa = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      unsigned shift = 113 - (bits >> 23);
      bits = ((bits & 0x7fffff) | 0x800000) >> shift;
    } else {
      bits += 0xc8000000;
    }
    mantissa = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<unsigned short>(sign | mantissa);
}
} // namespace PackedVector
} // namespace DirectX

class MemoryManager {
public:
  struct AutoScrapBuffer {
    void *pPtr;
    AutoScrapBuffer(size_t size, size_t alignment);
    ~AutoScrapBuffer();
  };
};
extern ID3D11Device *BSGraphics_pDevice;
namespace BSGraphics {
class Context {
public:
  char rendererState[11664];
  ID3D11Buffer *pDynamicVertexBuffer[8];
  ID3D11Query *pDynamicVertexBufferAvailQuery[8];
  int bDynamicVertexBufferAvail[8];
  unsigned uiCurrentDynamicVertexBuffer, uiCurrentDynamicVertexBufferOffset;
  ID3D11Buffer *pSharedParticleIndexBuffer, *pSharedParticleStaticBuffer;
};

// src: PC_PDB_2019 0x141d18450
void CreateDynamicGeometryBuffer(Context *apContext) {
  D3D11_BUFFER_DESC vbdesc;
  vbdesc.ByteWidth = 1024 * 1024;
  vbdesc.Usage = D3D11_USAGE_DYNAMIC;
  vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vbdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
  vbdesc.MiscFlags = 0;
  vbdesc.StructureByteStride = 0;
  for (unsigned i = 0; i < 8; ++i) {
    BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &vbdesc, 0,
                                         &apContext->pDynamicVertexBuffer[i]);
    D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
    BSGraphics_pDevice->methods->CreateQuery(BSGraphics_pDevice, &queryDesc,
                                        &apContext->pDynamicVertexBufferAvailQuery[i]);
    apContext->bDynamicVertexBufferAvail[i] = 1;
  }
  MemoryManager::AutoScrapBuffer indices(1024 * 6 * sizeof(unsigned short), 8);
  unsigned short *pindicesA = static_cast<unsigned short *>(indices.pPtr);
  unsigned short vertex = 0;
  for (unsigned i = 0; i < 1024; ++i) {
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex;
    vertex -= 2;
    *pindicesA++ = vertex;
    vertex += 2;
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex++;
  }
  D3D11_BUFFER_DESC ibdesc = {1024 * 12, D3D11_USAGE_DEFAULT, D3D11_BIND_INDEX_BUFFER, 0, 0, 0};
  D3D11_SUBRESOURCE_DATA ibdata;
  ibdata.pSysMem = indices.pPtr;
  BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &ibdesc, &ibdata,
                                       &apContext->pSharedParticleIndexBuffer);
  MemoryManager::AutoScrapBuffer texcoords(1024 * 8 * sizeof(unsigned short), 8);
  unsigned short *ptexcoordsA = static_cast<unsigned short *>(texcoords.pPtr);
  const unsigned short zero = DirectX::PackedVector::XMConvertFloatToHalf(0.0f);
  const unsigned short one = DirectX::PackedVector::XMConvertFloatToHalf(1.0f);
  for (unsigned i = 0; i < 1024; ++i) {
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = zero;
  }
  vbdesc.ByteWidth = 1024 * 16;
  vbdesc.Usage = D3D11_USAGE_DEFAULT;
  vbdesc.CPUAccessFlags = 0;
  vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vbdesc.MiscFlags = 0;
  vbdesc.StructureByteStride = 0;
  D3D11_SUBRESOURCE_DATA vbdata;
  vbdata.pSysMem = texcoords.pPtr;
  BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &vbdesc, &vbdata,
                                       &apContext->pSharedParticleStaticBuffer);
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_CreateDynamicGeometryBuffer

// @f4 0x141d18740
namespace ns_BSGraphics_DestroyConstantBuffers {
struct _GUID;
struct IUnknown {
    virtual long QueryInterface(const _GUID& iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};

struct ID3D11DeviceContext;

namespace BSGraphics {
struct Context {
    ID3D11DeviceContext* deferredContext;
    ID3D11Buffer* shaderConstantBuffer[541];
    ID3D11Buffer* vertexShaderConstantBufferTechnique[20];
    ID3D11Buffer* vertexShaderConstantBufferMaterial[10];
    ID3D11Buffer* vertexShaderConstantBufferGeometry[28];
    ID3D11Buffer* hullShaderConstantBufferTechnique[20];
    ID3D11Buffer* hullShaderConstantBufferMaterial[10];
    ID3D11Buffer* hullShaderConstantBufferGeometry[20];
    ID3D11Buffer* domainShaderConstantBufferTechnique[20];
    ID3D11Buffer* domainShaderConstantBufferMaterial[10];
    ID3D11Buffer* domainShaderConstantBufferGeometry[20];
    ID3D11Buffer* pixelShaderConstantBufferTechnique[36];
    ID3D11Buffer* pixelShaderConstantBufferMaterial[20];
    ID3D11Buffer* pixelShaderConstantBufferGeometry[40];
    ID3D11Buffer* computeShaderConstantBufferTechnique[20];
    ID3D11Buffer* computeShaderConstantBufferMaterial[20];
    ID3D11Buffer* computeShaderConstantBufferGeometry[34];
    ID3D11Buffer* alphaTestConstantBuffer;
    ID3D11Buffer* perFrameConstantBuffer;
    ID3D11Buffer* computeConstantBuffer;
    ID3D11Buffer* instanceTransformConstantBuffer;
};

// src: REASONED from the constant buffer pools and the renderer context layout
void ReleaseConstantBuffers(Context* context) {
    for (size_t slot = 1; slot < _countof(context->shaderConstantBuffer); ++slot)
        context->shaderConstantBuffer[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->vertexShaderConstantBufferTechnique); ++slot)
        context->vertexShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->vertexShaderConstantBufferMaterial); ++slot)
        context->vertexShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->vertexShaderConstantBufferGeometry); ++slot)
        context->vertexShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->hullShaderConstantBufferTechnique); ++slot)
        context->hullShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->hullShaderConstantBufferMaterial); ++slot)
        context->hullShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->hullShaderConstantBufferGeometry); ++slot)
        context->hullShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->domainShaderConstantBufferTechnique); ++slot)
        context->domainShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->domainShaderConstantBufferMaterial); ++slot)
        context->domainShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->domainShaderConstantBufferGeometry); ++slot)
        context->domainShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->pixelShaderConstantBufferTechnique); ++slot)
        context->pixelShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->pixelShaderConstantBufferMaterial); ++slot)
        context->pixelShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->pixelShaderConstantBufferGeometry); ++slot)
        context->pixelShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->computeShaderConstantBufferTechnique); ++slot)
        context->computeShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->computeShaderConstantBufferMaterial); ++slot)
        context->computeShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->computeShaderConstantBufferGeometry); ++slot)
        context->computeShaderConstantBufferGeometry[slot]->Release();
    context->perFrameConstantBuffer->Release();
    context->computeConstantBuffer->Release();
    context->instanceTransformConstantBuffer->Release();
}
}
}   // namespace ns_BSGraphics_DestroyConstantBuffers

// @f4 0x141d189b0
namespace ns_BSGraphics_InitD3D {
extern "C" void* memset(void*, int, uint64_t);

struct Context;

struct Renderer
{
    uint8_t pad0[0x88];
    void* mBackBuffer;
    void* mDepthBuffer;
    uint8_t pad98[0x8];
    void* mMSAABuffer;
    uint8_t pada8[0x9c0];
    void* mSwapChainTarget;
    void* mSwapChainTarget2;
    uint8_t pada78[0x8];
    void* mSwapChainTarget3;
};

struct RendererInitOSData
{
    uint8_t pad0[0x2c];
    uint32_t mCreateSwapChain;
};

extern Renderer* BSGraphics_pData;
extern unsigned char BSGraphics_gRenderTargetManager[];
extern void (*BSGraphics_gRenderTargetManager_Create)();
extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) int etMemContextS_2;
extern __declspec(thread) Context* BSGraphics_pCurContext;

void BSGraphics_CreateD3DAndSwapChain();
void BSGraphics_CreateSwapChainRenderTarget(unsigned int);
void BSGraphics_RenderTargetManager_DestroyRenderTargets(void*);
void BSGraphics_CreateAlphaBlendStateObjects();
void BSGraphics_CreateDepthStencilStateObjects();
void BSGraphics_CreateRasterStateObjects();
void BSGraphics_CreateSamplerStateObjects();
Context* BSGraphics_Context_ctor(Context*);
void BSGraphics_CreateDynamicGeometryBuffer(Context*);
void BSGraphics_CreateConstantBuffers(Context*);

static inline void* Allocate(uint64_t size, uint32_t alignment, bool aligned)
{
    return MemoryManager::Instance().Allocate(size, alignment, aligned);
}

enum MEM_CONTEXT
{
    kRenderer = 0x18
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    int previousContext;
};

void BSGraphics_InitD3D(const RendererInitOSData& aOSData)
{
    memset((uint8_t*)BSGraphics_pData + 0x1d48, 0, 0x7b8);
    BSGraphics_CreateD3DAndSwapChain();

    if (aOSData.mCreateSwapChain != 0)
    {
        BSGraphics_CreateSwapChainRenderTarget(0);
        BSGraphics_pData->mSwapChainTarget = BSGraphics_pData->mBackBuffer;
        BSGraphics_pData->mSwapChainTarget2 = BSGraphics_pData->mDepthBuffer;
        BSGraphics_pData->mSwapChainTarget3 = BSGraphics_pData->mMSAABuffer;
    }

    BSGraphics_RenderTargetManager_DestroyRenderTargets(BSGraphics_gRenderTargetManager);

    if (BSGraphics_gRenderTargetManager_Create)
        BSGraphics_gRenderTargetManager_Create();

    BSGraphics_CreateAlphaBlendStateObjects();
    BSGraphics_CreateDepthStencilStateObjects();
    BSGraphics_CreateRasterStateObjects();
    BSGraphics_CreateSamplerStateObjects();

    Context* context = 0;
    {
        AutoMemContext memContext(kRenderer);
        void* memory = Allocate(0x2ff0, 0, false);
        if (memory)
            context = BSGraphics_Context_ctor((Context*)memory);
        else
            context = 0;
        BSGraphics_CreateDynamicGeometryBuffer(context);
        BSGraphics_CreateConstantBuffers(context);
    }

    BSGraphics_pDefaultContext = context;
    BSGraphics_pCurContext = context;
}
}   // namespace ns_BSGraphics_InitD3D

// @f4 0x141d18b20
namespace ns_BSGraphics_InitOcclusionQueries {
// src: PC_PDB_2019 0x141d18b20

namespace BSGraphics
{
    typedef struct
    {
        ID3D11Query* pQuery;
        volatile long state;
        unsigned int pad;
    } OcclusionQuery;

    void InitOcclusionQueries();
}

namespace BSTLocklessQueue
{
    typedef struct
    {
        BSGraphics::OcclusionQuery* m_slots[512];
        char pad0[0x80];
        volatile long m_tail;
        char pad1[0x7c];
        volatile long m_outHead;
        char pad2[0x7c];
        volatile long m_head;
        char pad3[0x80];

        void Add(BSGraphics::OcclusionQuery* apElement)
        {
            long head = m_head;
            for (;;)
            {
                long next = head + 1;
                if (((m_tail ^ next) & 0x1ff) == 0)
                {
                    Sleep(0);
                    head = m_head;
                    continue;
                }
                if (_InterlockedCompareExchange((long*)&m_head, next, head) == head)
                    break;
                head = m_head;
            }
            m_slots[head & 0x1ff] = apElement;
            long outHead = m_outHead;
            while (m_slots[outHead & 0x1ff] != 0)
            {
                if (m_outHead == m_head)
                    break;
                if (_InterlockedCompareExchange((long*)&m_outHead, outHead + 1, outHead) != outHead)
                    break;
                outHead = m_outHead;
            }
        }
    } PtrMultiProdConsOcclusionQueue;
}

extern BSGraphics::OcclusionQuery BSGraphics_OcclusionQueryA[256];
extern BSTLocklessQueue::PtrMultiProdConsOcclusionQueue BSGraphics_OcclusionQueryPool;
extern ID3D11Device* BSGraphics_pDevice;

void BSGraphics::InitOcclusionQueries()
{
    for (unsigned int i = 0; i < 256; ++i)
    {
        if (!BSGraphics_OcclusionQueryA[i].pQuery)
        {
            D3D11_QUERY_DESC queryDesc;
            queryDesc.Query = D3D11_QUERY_OCCLUSION;
            queryDesc.MiscFlags = 0;
            BSGraphics_pDevice->CreateQuery(&queryDesc, &BSGraphics_OcclusionQueryA[i].pQuery);
            _InterlockedExchange(&BSGraphics_OcclusionQueryA[i].state, 0);
            BSGraphics_OcclusionQueryPool.Add(&BSGraphics_OcclusionQueryA[i]);
        }
    }
}
}   // namespace ns_BSGraphics_InitOcclusionQueries

// @f4 0x141d18c40
namespace ns_BSGraphics_CSSetBufferUAV {
// The per-thread object that receives the flag update.  src: reasoned name
class TlsObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Update(uint32_t bit, int one, void* argument, void* zero);  // slot 0x220

    uint8_t m_pad08[8];
};

// The default argument when no object is supplied.  src: reasoned name
extern "C" uint8_t pnullview_BSGraphicsRenderer[];
// The default target object.  src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// Thread-local state at .tls offsets 0xb18 and 0xb20.  src: reasoned name
extern "C" __declspec(thread) TlsObject* BSGraphics_pContext;
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The object carrying the flag word at +0x24.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x24];
    uint32_t m_flags24;  // +0x24
};

// The thread's settings block, or the process-wide fallback.  src: reasoned name
__forceinline FlagObject* GetFlagObject()
{
    void* base = BSGraphics_pCurContext;
    if (base != NULL)
        return (FlagObject*)((char*)base + 0x1b70);
    return (FlagObject*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Clears the given bit in the thread's flag object.  src: reasoned name
void ClearFlag(uint32_t bit, void* object)
{
    void* argument = object != NULL ? (char*)object + 0x20 : (char*)pnullview_BSGraphicsRenderer;

    BSGraphics_pContext->Update(bit, 1, argument, NULL);

    GetFlagObject()->m_flags24 &= ~(1u << bit);
}
}   // namespace ns_BSGraphics_CSSetBufferUAV

// @f4 0x141d18ce0
namespace ns_BSGraphics_CSSetBufferSR {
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
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
    };
    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };
    void CSSetBufferSR(unsigned int aSlot, Buffer* apBuffer);
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern ID3D11ShaderResourceView* pnullview_BSGraphicsRenderer_2;

// src: PC_PDB_2019 0x141d18ce0
void BSGraphics::CSSetBufferSR(unsigned int aSlot, Buffer* apBuffer)
{
    BSGraphics_pContext->CSSetShaderResources(aSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullview_BSGraphicsRenderer_2);
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    state.uiCSTextureDirty &= ~(1U << aSlot);
}
}   // namespace ns_BSGraphics_CSSetBufferSR

// @f4 0x141d18d70
namespace ns_BSGraphics_VSSetBufferSR {
// Binds a vertex-shader shader resource view and clears the matching dirty bit.
// BSGraphics::VSSetBufferSR  // src: PDB 1.10.155

extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern void* pnullview_BSGraphicsRenderer_3;                     // null shader-resource view  // src: PDB 1.10.155

struct D3D11DeviceContextVtbl
{
    char pad_0000[0xC8];
    void (__fastcall *VSSetShaderResources)(void* aContext, unsigned int aStartSlot, unsigned int aNumViews, void** aResources);
};

struct D3D11DeviceContext
{
    D3D11DeviceContextVtbl* vtable;
};

struct BSGraphicsBuffer
{
    char pad_0000[0x18];
    void* pShaderResource;  // 0018
};

struct BSGraphicsRendererShadowState
{
    int uiDirty;                    // 0000
    unsigned int uiVSTextureDirty;  // 0004
};

struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

void BSGraphics_VSSetBufferSR(unsigned int aSlot, BSGraphicsBuffer* apBuffer)
{
    unsigned int numViews = 1;
    void** resources;
    if (apBuffer != nullptr)
        resources = &apBuffer->pShaderResource;
    else
        resources = &pnullview_BSGraphicsRenderer_3;

    D3D11DeviceContext* device = (D3D11DeviceContext*)BSGraphics_pContext;
    device->vtable->VSSetShaderResources(device, aSlot, numViews, resources);

    BSGraphicsRendererShadowState* state;
    if (BSGraphics_pCurContext != nullptr)
        state = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        state = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;
    state->uiVSTextureDirty &= ~(numViews << aSlot);
}
}   // namespace ns_BSGraphics_VSSetBufferSR

// @f4 0x141d18e40
namespace ns_BSGraphics_ClearBufferUAVSRV {
extern "C" void BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(void* self, void* obj);
extern "C" void BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(void* self, void* obj);
extern "C" void* BSGraphics_pData;

struct BSGraphics_ClearBufferUAVSRV_Struct {
    uint8_t unk00[0x3c];
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void BSGraphics_ClearBufferUAVSRV(BSGraphics_ClearBufferUAVSRV_Struct* self)
{
    if (self->unk3c > 0) {
        void* mgr = BSGraphics_pData;
        BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 8), self);
    }
    if (self->unk40 > 0) {
        void* mgr = BSGraphics_pData;
        BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 8), self);
    }
}
}   // namespace ns_BSGraphics_ClearBufferUAVSRV

// @f4 0x141d18e90
namespace ns_BSGraphics_CopyBuffer {
struct Arg1;
struct Localm28;
struct Arg3;
class Object;

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Localm28
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};
#pragma pack(pop)

struct Arg3
{
	unsigned __int64 u0;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int, void*);
};

void BSGraphics_CopyBuffer(Object* apThis, Arg1* apArg1, unsigned int auiArg2, Arg3* apArg3, unsigned int auiArg4, unsigned int auiArg5)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apArg1->u0;
	kLocalm28.u0 = (unsigned int)auiArg4;
	kLocalm28.uc = (unsigned int)auiArg4 + (unsigned int)auiArg5;
	kLocalm28.u4 = 0;
	kLocalm28.u10 = 1;
	kLocalm28.u14 = 1;
	apThis->V46(v0, 0, (unsigned int)auiArg2, 0, 0, apArg3->u0, 0, &kLocalm28);
}
}   // namespace ns_BSGraphics_CopyBuffer

// @f4 0x141d18f10
namespace ns_BSGraphics_CreateTextureArrayHelper {
extern "C" void* BSGraphics_pDevice;
extern "C" void BSGraphics_RegisterD3DTexture(void* texture);
extern "C" void* BSGraphics_CreateTexture(const void* header, bool flag);

struct D3D11_TEXTURE2D_DESC { char data[0x40]; };
struct TextureHeader { char data[0x40]; };
struct Texture { char data[0x40]; };

struct Desc20 {
    uint32_t a;
    uint32_t b;
    uint32_t pad0;
    uint32_t c;
    uint32_t pad1;
    uint32_t d;
};

namespace BSGraphics {
// src: PC_PDB_2019 0x141d18f10
Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& desc, const TextureHeader& header) {
    void* texture2D = 0;
    int hr = ((int (*)(void*, void*, void*, void**))(*(void***)BSGraphics_pDevice)[0x28 / 8])(BSGraphics_pDevice, &desc, 0, &texture2D);
    if (hr < 0 || !texture2D) return 0;

    BSGraphics_RegisterD3DTexture(texture2D);
    Texture* tex = (Texture*)BSGraphics_CreateTexture(&header, false);
    *(void**)((char*)tex + 8) = texture2D;
    *(char*)((char*)tex + 0x3c) = 0;
    *(void**)((char*)tex + 0x10) = 0;

    uint32_t flags = *(uint32_t*)((char*)&desc + 0x28);
    Desc20 s = {};
    s.a = *(uint32_t*)((char*)&desc + 0x10);
    uint32_t b;
    if ((flags & 4) > 0) b = 0xa; else b = 5;
    s.c = *(uint32_t*)((char*)&desc + 8);
    s.b = b;
    if (flags & 4) {
        s.d = *(uint32_t*)((char*)&desc + 0xc) / 6;
    } else {
        s.d = *(uint32_t*)((char*)&desc + 0xc);
    }

    ((void (*)(void*, void*, void*, void*))(*(void***)BSGraphics_pDevice)[0x38 / 8])(BSGraphics_pDevice, texture2D, &s, tex);
    return tex;
}
}
}   // namespace ns_BSGraphics_CreateTextureArrayHelper
