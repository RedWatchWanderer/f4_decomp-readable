// Functions of bnet/ProducerConsumerQueue/QueueInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbec0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ctor {
// Same code as 0x1418f09f0 (matched). Original name unknown.

struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

Object* bnet_ProducerConsumerQueue_QueueInternal_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ctor
