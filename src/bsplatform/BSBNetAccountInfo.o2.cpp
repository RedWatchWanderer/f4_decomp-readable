// Functions of bsplatform/BSBNetAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14256c130
namespace ns_BSTArray_int_BSTArrayHeapAllocator_InitialReserve {
extern bool BSTArrayBase_InitialReserve(BSTArrayBase& self, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int aiReserveSize, unsigned int aiItemSize);

extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct BSTArrayAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    BSTArrayAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~BSTArrayAllocatorFunctor()
    {
        vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    }
};

class BSTArrayIntHeapAllocatorReserve : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool InitialReserve(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c130
bool BSTArrayIntHeapAllocatorReserve::InitialReserve(unsigned int aiReserveSize)
{
    BSTArrayAllocatorFunctor functor(this);
    return BSTArrayBase_InitialReserve(*(BSTArrayBase*)((uint8_t*)this + 0x10), *(const BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 4u);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14256c180
namespace ns_BSTArray_int_BSTArrayHeapAllocator_SetAllocSize {
// bool BSTArray<int,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x14256c180
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor() { functor.allocator = 0; }
};

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_int_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize);
};

bool Array::BSTArray_int_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize)
{
    Functor f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, allocSize, 4);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14256c1d0
namespace ns_BSTArray_int_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_int_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_begin

// @f4 0x14256c1f0
namespace ns_BSTArray_int_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_int_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_end
