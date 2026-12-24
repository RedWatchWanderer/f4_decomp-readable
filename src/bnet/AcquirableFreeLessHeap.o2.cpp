// Functions of bnet/AcquirableFreeLessHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425f2240
namespace ns_bnet_AcquirableFreeLessHeap_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void bnet_FreeLessHeap_dtor(void* object);

namespace bnet
{

class IHeap
{
public:
    virtual ~IHeap() {}
};

}

struct Member
{
    ~Member()
    {
        bnet_FreeLessHeap_dtor(this);
    }
};

struct Object
{
    bnet::IHeap unknown000;
    Member unknown008;
};

void bnet_AcquirableFreeLessHeap_dtor(Object* object)
{
    object->~Object();
}
}   // namespace ns_bnet_AcquirableFreeLessHeap_dtor
