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
struct Object {
    char pad00[0x24];
    uint32_t parity;  // 24
};

// Flips the low bit of the counter at +0x24.
void BSDecalStructuredBufferManager_ReleaseBuffers(Object* object)
{
    object->parity = (object->parity - 1) & 1;
}
}   // namespace ns_BSDecalStructuredBufferManager_ReleaseBuffers

// @f4 0x1428dd8a0
namespace ns_BSDecalStructuredBufferManager_InvalidateBuffers {
extern int BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_StructuredBuffer(void* manager, void* handle);

struct HandleOwner {
    void* handles[2];
    void* extra;
};

void BSDecalStructuredBufferManager_InvalidateBuffers(HandleOwner* owner)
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

    void* extra = owner->extra;
    if (extra != 0)
    {
        BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, extra);
        owner->extra = 0;
    }
}
}   // namespace ns_BSDecalStructuredBufferManager_InvalidateBuffers

// @f4 0x1428dd920
namespace ns_BSDecalStructuredBufferManager_ctor {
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
}   // namespace ns_BSDecalStructuredBufferManager_ctor

// @f4 0x1428dd950
namespace ns_BSDecalStructuredBufferManager_dtor {
void BSDecalStructuredBufferManager_InvalidateBuffers();

void BSDecalStructuredBufferManager_dtor(void)
{
    BSDecalStructuredBufferManager_InvalidateBuffers();
    return;
}
}   // namespace ns_BSDecalStructuredBufferManager_dtor

// @f4 0x1428dd960
namespace ns_BSDecalStructuredBufferManager_UpdateInputBuffer {
extern char BSGraphics_gRenderer[];
struct Object {
    void* targets[4];  // 00
    char pad20[4];
    uint32_t index;    // 24
};
void BSGraphics_Renderer_UpdateStructuredBuffer(void* renderer, void* target, void* data, uint32_t a, uint32_t b);

// Hands the data to the renderer at 0x1461e0900 for the current target, when both exist.
void BSDecalStructuredBufferManager_UpdateInputBuffer(Object* object, uint32_t a, uint32_t b, void* data)
{
    void* target = object->targets[object->index];
    if (target && data) {
        BSGraphics_Renderer_UpdateStructuredBuffer(BSGraphics_gRenderer, target, data, a, b);
    }
}
}   // namespace ns_BSDecalStructuredBufferManager_UpdateInputBuffer

// @f4 0x1428dd9a0
namespace ns_BSDecalStructuredBufferManager_CheckBuffers {
struct HandleOwner
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

void BSDecalStructuredBufferManager_InvalidateBuffers(HandleOwner* buffer);

void BSDecalStructuredBufferManager_CheckBuffers(HandleOwner* buffer, uint32_t amount)
{
    uint32_t pos = buffer->unk18;
    if (amount > pos)
    {
        BSDecalStructuredBufferManager_InvalidateBuffers(buffer);
        uint32_t block = buffer->unk1c;
        uint32_t remainder = amount % block;
        buffer->unk20 = 0x78;
        buffer->unk18 = amount + (block - remainder);
        return;
    }

    uint32_t block = buffer->unk1c;
    if (pos > block && amount < pos - block)
    {
        if (--buffer->unk20 != 0)
            return;
        BSDecalStructuredBufferManager_InvalidateBuffers(buffer);
        buffer->unk18 -= buffer->unk1c;
    }
    buffer->unk20 = 0x78;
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
namespace ns_BSDecalStructuredBufferManager_lambda_8e37d6c1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDecalStructuredBufferManager_lambda_8e37d6c1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSDecalStructuredBufferManager_lambda_8e37d6c1_operator_call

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
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager;

void init_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager

// @f4 0x142c0bc20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDecalStructuredBufferManager
