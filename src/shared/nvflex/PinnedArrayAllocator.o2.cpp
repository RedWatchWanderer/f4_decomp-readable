// Functions of shared/nvflex/PinnedArrayAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <atomic>

// @f4 0x14026ad40
namespace ns_NVFlex_PinnedArrayAllocator_Allocate {
// The game's allocator (import thunk).  src: shared symbol map
extern "C" void* flexAlloc(int aSize);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    int m_i8;    // 0x08
};

// Allocates the element buffer and records its stride.
// src: reasoned name
bool NVFlex_PinnedArrayAllocator_Allocate(Self* self, int a2, int a3)
{
    self->m_p0 = flexAlloc(a2 * a3);
    if (self->m_p0 != NULL)
    {
        self->m_i8 = a2;
        return true;
    }
    return false;
}
}   // namespace ns_NVFlex_PinnedArrayAllocator_Allocate

// @f4 0x14026ad90
namespace ns_NVFlex_PinnedArrayAllocator_Reallocate {
extern "C" void* flexAlloc(unsigned int size);
extern "C" void flexFree(void* ptr);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

namespace NVFlex
{

class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int aNewSize, unsigned int aElemSize)
    {
        bool success = false;
        pBuffer = flexAlloc(aNewSize * aElemSize);
        if (pBuffer != 0)
        {
            uiAllocSize = aNewSize;
            success = true;
        }
        return success;
    }

    bool Reallocate(
        unsigned int aMinNewSizeInItems,
        unsigned int aFrontCopyCount,
        unsigned int aShiftCount,
        unsigned int aBackCopyCount,
        unsigned int aElemSize);

    void* pBuffer;
    unsigned int uiAllocSize;
};

}

// src: PC_PDB_2019 0x14026ad90
bool NVFlex::PinnedArrayAllocator::Reallocate(
    unsigned int aMinNewSizeInItems,
    unsigned int aFrontCopyCount,
    unsigned int aShiftCount,
    unsigned int aBackCopyCount,
    unsigned int aElemSize)
{
    unsigned int newSize = aMinNewSizeInItems;
    unsigned int doubled = uiAllocSize * 2;
    if (doubled > aMinNewSizeInItems)
    {
        newSize = doubled;
    }

    bool success;
    if (pBuffer == 0)
    {
        success = Allocate(newSize, aElemSize);
    }
    else
    {
        void* newBuffer = flexAlloc(newSize * aElemSize);
        success = (newBuffer != 0);
        if (success)
        {
            if (aFrontCopyCount != 0)
            {
                unsigned int frontBytes = aFrontCopyCount * aElemSize;
                memmove_s(newBuffer, frontBytes, pBuffer, frontBytes);
            }
            if (aBackCopyCount != 0)
            {
                unsigned int backBytes = aBackCopyCount * aElemSize;
                unsigned int dstOffset = (aFrontCopyCount + aShiftCount) * aElemSize;
                unsigned int srcOffset = aFrontCopyCount * aElemSize;
                memmove_s(
                    static_cast<uint8_t*>(newBuffer) + dstOffset,
                    backBytes,
                    static_cast<uint8_t*>(pBuffer) + srcOffset,
                    backBytes);
            }
            flexFree(pBuffer);
            pBuffer = newBuffer;
            uiAllocSize = newSize;
        }
    }
    return success;
}
}   // namespace ns_NVFlex_PinnedArrayAllocator_Reallocate

// @f4 0x14026ae90
namespace ns_NVFlex_PinnedArrayAllocator_Deallocate {
uint64_t flexFree_2(uint64_t);

uint32_t NVFlex_PinnedArrayAllocator_Deallocate(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        flexFree_2(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return 0;
}
}   // namespace ns_NVFlex_PinnedArrayAllocator_Deallocate

// @f4 0x14026aee0
namespace ns_lambda_95e10740_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_95e10740_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_95e10740_operator_call

// @f4 0x14026af60
namespace ns_lambda_4cd9fae4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4cd9fae4_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_4cd9fae4_operator_call

// @f4 0x14026aff0
namespace ns_lambda_d1671a3f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1671a3f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_d1671a3f_operator_call
