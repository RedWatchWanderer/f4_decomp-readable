// Functions of bsshader/BSDecalStructuredBufferManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include "fields/BSDecalStructuredBufferManager.h"

// @f4 0x1428dd770
namespace ns_BSDecalStructuredBufferManager_AcquireBuffers {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        StructuredBuffer* CreateStructuredBuffer(unsigned int auiElementSize, unsigned int auiElements, bool abUnorderedAccess, bool abReadBack, const void* apData, bool abShaderResource, bool abDynamic);
        void UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apData, unsigned int auiElementSize, unsigned int auiElements);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDecalStructuredBufferManager
{
public:
    struct DecalBuffersDesc
    {
        uint32_t InputBufferElementSize;   // +0x0
        uint32_t OutputBufferElementSize;  // +0x4
        uint32_t ElementCount;             // +0x8
        const void* pInputData;            // +0x10
    };

    void AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** apInputBuffer, BSGraphics::StructuredBuffer** apOutputBuffer);

private:
    void CheckBuffers(unsigned int auiElementCount);

    BSGraphics::StructuredBuffer* pInputBuffer[2];  // +0x0
    BSGraphics::StructuredBuffer* pOutputBuffer;    // +0x10
    uint32_t BufferSize;                            // +0x18
    uint32_t AverageSize;                           // +0x1c
    uint32_t RemainingFrameCount;                   // +0x20
    uint32_t BufferIndex;                           // +0x24
};

// src: PC_PDB_2019 0x1428dd770
void BSDecalStructuredBufferManager::AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** apInputBuffer, BSGraphics::StructuredBuffer** apOutputBuffer)
{
    CheckBuffers(arDesc.ElementCount);
    uint32_t uiSize = BufferSize;

    pInputBuffer[BufferIndex] = (pInputBuffer[BufferIndex] == nullptr) ? BSGraphics_gRenderer.CreateStructuredBuffer(arDesc.InputBufferElementSize, uiSize, false, false, (uiSize != arDesc.ElementCount) ? nullptr : arDesc.pInputData, true, true) : pInputBuffer[BufferIndex];
    if (arDesc.pInputData && pInputBuffer[BufferIndex])
    {
        BSGraphics_gRenderer.UpdateStructuredBuffer(pInputBuffer[BufferIndex], arDesc.pInputData, arDesc.InputBufferElementSize, arDesc.ElementCount);
    }

    pOutputBuffer = pOutputBuffer ? pOutputBuffer : BSGraphics_gRenderer.CreateStructuredBuffer(arDesc.OutputBufferElementSize, uiSize, true, false, nullptr, true, false);

    *apInputBuffer = pInputBuffer[BufferIndex];
    *apOutputBuffer = pOutputBuffer;
}
}   // namespace ns_BSDecalStructuredBufferManager_AcquireBuffers

// @f4 0x1428dd880
namespace ns_BSDecalStructuredBufferManager_ReleaseBuffers {
struct BSDecalStructuredBufferManager {
    char pad00[0x24];
    uint32_t BufferIndex;  // 24
};

// Flips the low bit of the counter at +0x24.
void BSDecalStructuredBufferManager_ReleaseBuffers(BSDecalStructuredBufferManager* object)
{
    object->BufferIndex = (object->BufferIndex - 1) & 1;
}
}   // namespace ns_BSDecalStructuredBufferManager_ReleaseBuffers

// @f4 0x1428dd8a0
namespace ns_BSDecalStructuredBufferManager_InvalidateBuffers {
extern int BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_StructuredBuffer(void* manager, void* handle);

struct BSDecalStructuredBufferManager {
    void* handles[2];
    void* pOutputBuffer;
};

void BSDecalStructuredBufferManager_InvalidateBuffers(BSDecalStructuredBufferManager* owner)
{
    void** slot = owner->handles;
    uint64_t remaining = 2;
    while (remaining != 0)
    {
        void* handle = *slot;
        if (handle != 0)
        {
            BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, handle);
            *slot = 0;
        }
        ++slot;
        --remaining;
    }

    void* extra = owner->pOutputBuffer;
    if (extra != 0)
    {
        BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, extra);
        owner->pOutputBuffer = 0;
    }
}
}   // namespace ns_BSDecalStructuredBufferManager_InvalidateBuffers

// @f4 0x1428dd920
uint64_t * BSDecalStructuredBufferManager_ctor(uint64_t *self)

{

  *(uint32_t *)(self + 3) = 100;

  ((fields::BSDecalStructuredBufferManager *)self)->AverageSize = 100;

  self[2] = 0;

  self[4] = 0x78;

  *self = 0;

  self[1] = 0;

  return self;

}

// @f4 0x1428dd950
void BSDecalStructuredBufferManager_InvalidateBuffers();

void BSDecalStructuredBufferManager_dtor(void)
{
    BSDecalStructuredBufferManager_InvalidateBuffers();
    return;
}

// @f4 0x1428dd960
namespace ns_BSDecalStructuredBufferManager_UpdateInputBuffer {
extern char BSGraphics_gRenderer[];
struct BSDecalStructuredBufferManager {
    void* targets[4];  // 00
    char pad20[4];
    uint32_t BufferIndex;    // 24
};
void BSGraphics_Renderer_UpdateStructuredBuffer(void* renderer, void* target, void* data, uint32_t a, uint32_t b);

// Hands the data to the renderer at 0x1461e0900 for the current target, when both exist.
void BSDecalStructuredBufferManager_UpdateInputBuffer(BSDecalStructuredBufferManager* object, uint32_t a, uint32_t b, void* data)
{
    void* target = object->targets[object->BufferIndex];
    if (target && data) {
        BSGraphics_Renderer_UpdateStructuredBuffer(BSGraphics_gRenderer, target, data, a, b);
    }
}
}   // namespace ns_BSDecalStructuredBufferManager_UpdateInputBuffer

// @f4 0x1428dd9a0
namespace ns_BSDecalStructuredBufferManager_CheckBuffers {
struct BSDecalStructuredBufferManager
{
    uint8_t unk00[0x18];
    uint32_t BufferSize;
    uint32_t AverageSize;
    uint32_t RemainingFrameCount;
};

void BSDecalStructuredBufferManager_InvalidateBuffers(BSDecalStructuredBufferManager* buffer);

void BSDecalStructuredBufferManager_CheckBuffers(BSDecalStructuredBufferManager* buffer, uint32_t amount)
{
    uint32_t pos = buffer->BufferSize;
    if (amount > pos)
    {
        BSDecalStructuredBufferManager_InvalidateBuffers(buffer);
        uint32_t block = buffer->AverageSize;
        uint32_t remainder = amount % block;
        buffer->RemainingFrameCount = 0x78;
        buffer->BufferSize = amount + (block - remainder);
        return;
    }

    uint32_t block = buffer->AverageSize;
    if (pos > block && amount < pos - block)
    {
        if (--buffer->RemainingFrameCount != 0)
            return;
        BSDecalStructuredBufferManager_InvalidateBuffers(buffer);
        buffer->BufferSize -= buffer->AverageSize;
    }
    buffer->RemainingFrameCount = 0x78;
}
}   // namespace ns_BSDecalStructuredBufferManager_CheckBuffers

// @f4 0x1428dda30
namespace ns_BSDecalStructuredBufferManager_lambda_fce800ae_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSDecalStructuredBufferManager_lambda_fce800ae_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSDecalStructuredBufferManager_lambda_fce800ae_operator_call

// @f4 0x1428ddac0
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDecalStructuredBufferManager_lambda_8e37d6c1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428ddae0
namespace ns_BSDecalStructuredBufferManager_lambda_8e37d6c1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDecalStructuredBufferManager_lambda_8e37d6c1_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSDecalStructuredBufferManager_lambda_8e37d6c1_helper_func_cdecl

// @f4 0x142b502f0
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager;

void init_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager);
}

// @f4 0x142c0bc20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager
