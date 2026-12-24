// Functions of bnet/IProducerConsumerQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1425af810
namespace ns_bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
}

void bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_dtor(void* self)
{
    *(void**)self = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable;
}
}   // namespace ns_bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_dtor
