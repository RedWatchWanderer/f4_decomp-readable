// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.inl"

// @f4 0x1400221b0  bscore/BSTArray.inl:731
class MovementMessageUpdateRequestImmediate;
template unsigned int BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400221f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSProcedureRangeExecState {
struct WaypointRecord {
    uint32_t f[7];   // size 0x1c
};
}   // namespace ns_BSTArray_AddUninitialized_BGSProcedureRangeExecState
template unsigned int BSTArray<ns_BSTArray_AddUninitialized_BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140022230  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSProcedureRange {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSProcedureRange
