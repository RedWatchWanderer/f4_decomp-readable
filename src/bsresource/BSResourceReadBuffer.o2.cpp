// Functions of bsresource/BSResourceReadBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141b8ee70
namespace ns_BSResource_ReadBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_343;
void* BufferDesc_ctor(void*);

void BSResource_ReadBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_343 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_343 = BufferDesc_ctor(BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSResource_ReadBuffer_InitSDM

// @f4 0x141b8eea0
namespace ns_BSResource_ReadBuffer_KillSDM {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_343;

extern "C" void BSResource_ReadBuffer_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_343;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
        }
        BSTSingletonSDMBase_pinstanceS_343 = nullptr;
    }
}
}   // namespace ns_BSResource_ReadBuffer_KillSDM

// @f4 0x141b8ef10
namespace ns_BSResource_ReadBuffer_AllocateAlign {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace
{
    // src: reasoned names for the allocation header and its link and size.
    struct ReadBufferAllocation
    {
        ReadBufferAllocation* previous;
        size_t size;
    };

    // src: PC_PDB_2019 0x141b8f0b0 for BufferDesc, reasoned names for its fields.
    struct BufferDesc
    {
        void* backingAllocation;
        unsigned char* buffer;
        unsigned char* next;
        unsigned char* end;
        ReadBufferAllocation* lastAllocation;
        BSSpinLock lock;
    };
}

extern BufferDesc* BSTSingletonSDMBase_pinstanceS_343;

namespace BSResource
{
namespace ReadBuffer
{
    // src: PC_PDB_2019 0x141b8ef10
    void* AllocateAlign(unsigned __int64 aSize, unsigned __int64 aAlignment)
    {
        BufferDesc* desc = BSTSingletonSDMBase_pinstanceS_343;
        void* allocation = 0;

        do {
            if (desc->lock.owningThread != GetCurrentThreadId()) {
                const unsigned long threadId = GetCurrentThreadId();
                if (desc->lock.owningThread == threadId) {
                    _InterlockedIncrement(reinterpret_cast<volatile long*>(&desc->lock.lockCount)); // Q14: BSSpinLock.h:31
                } else {
                    const bool acquired =
                        _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&desc->lock.lockCount), 1, 0) == 0; // Q14: BSSpinLock.h:31
                    if (!acquired)
                        break;
                    desc->lock.owningThread = threadId;
                    _mm_mfence();
                }
            }

            unsigned int alignment = 16;
            if (static_cast<unsigned int>(aAlignment) < alignment)
                alignment = static_cast<unsigned int>(aAlignment);

            if (desc->buffer != allocation) {
                ReadBufferAllocation* header = reinterpret_cast<ReadBufferAllocation*>(desc->next);
                unsigned char* data = reinterpret_cast<unsigned char*>(header + 1);

                if (alignment) {
                    const unsigned int misalignment = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(data)) & (alignment - 1);
                    if (misalignment) {
                        data += alignment - misalignment;
                        header = reinterpret_cast<ReadBufferAllocation*>(data) - 1;
                    }
                }

                const unsigned int size = static_cast<unsigned int>(aSize);
                unsigned char* next = data + size;
                if (next < desc->end) {
                    header->size = size;
                    ReadBufferAllocation* previous = desc->lastAllocation;
                    allocation = data;
                    header->previous = previous;
                    desc->lastAllocation = header;
                    desc->next = next;
                }
            }

        } while (false);

        return allocation;
    }
}
}
}   // namespace ns_BSResource_ReadBuffer_AllocateAlign

// @f4 0x141b8efe0
namespace ns_BSResource_ReadBuffer_Allocate {
void BSResource_ReadBuffer_AllocateAlign(void*, int);

void BSResource_ReadBuffer_Allocate(void* apArg1)
{
    BSResource_ReadBuffer_AllocateAlign(apArg1, 0x10);
}
}   // namespace ns_BSResource_ReadBuffer_Allocate

// @f4 0x141b8eff0
namespace ns_BSResource_ReadBuffer_Deallocate {
namespace BSResource {
namespace ReadBuffer {

struct BufferNode {
    BufferNode* next;       // src: reasoned name
    int32_t flags;
};

struct BufferDescriptors {
    void* pad0;
    BufferNode* endMarker;      // src: reasoned name
    BufferNode* scanCursor;     // src: reasoned name
    void* pad18;
    BufferNode* freeHead;       // src: reasoned name
    BSSpinLock lock;
};

void Deallocate(void* apPtr);

}
}

extern BSResource::ReadBuffer::BufferDescriptors* BSTSingletonSDMBase_pinstanceS_343;

// src: PC_PDB_2019 0x141b8eff0
void BSResource::ReadBuffer::Deallocate(void* apPtr)
{
    BufferDescriptors* inst = BSTSingletonSDMBase_pinstanceS_343;
    if (inst->endMarker) {
        uint64_t freeBit = 0x80000000u;
        uint64_t* header = reinterpret_cast<uint64_t*>(apPtr) - 1;
        *header |= freeBit;
        BufferNode* node = inst->freeHead;
        bool bDone = false;
        do {
            if (!node) {
                inst->scanCursor = inst->endMarker;
                bDone = true;
            } else if (!(node->flags & freeBit)) {
                bDone = true;
            } else {
                inst->scanCursor = node;
                node = node->next;
            }
        } while (!bDone);
        inst->freeHead = node;
    }
    if (inst->scanCursor == inst->endMarker)
        inst->lock.Unlock();
}
}   // namespace ns_BSResource_ReadBuffer_Deallocate
