// Functions of Umbra/Query in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1428af3e0
namespace ns_Umbra_Query_init_Umbra_Tome {
class _Umbra_QueryState_ctor {public:_Umbra_QueryState_ctor(void*,size_t);};
extern void* Umbra_QueryState_setQueryData(_Umbra_QueryState_ctor*,void*,unsigned);
// src: aligned arena construction and setup, 0x1428af3e0
void* Umbra_Query_init_Umbra_Tome(void* memory,void* state){void* aligned=!memory?0:reinterpret_cast<void*>((reinterpret_cast<size_t>(memory)+7)&~size_t(7));void* data=reinterpret_cast<void*>((reinterpret_cast<size_t>(aligned)+0xef)&~size_t(15));size_t capacity=reinterpret_cast<size_t>(memory)-reinterpret_cast<size_t>(data)+0x19000;_Umbra_QueryState_ctor* arena=new(aligned) _Umbra_QueryState_ctor(data,capacity);return Umbra_QueryState_setQueryData(arena,state,0);}
}   // namespace ns_Umbra_Query_init_Umbra_Tome

// @f4 0x1428af450
namespace ns_Umbra_Query_init_Umbra_TomeCollection {
// src: reasoned name / Umbra 0x1428af450

struct _Umbra_QueryState_ctor {
    _Umbra_QueryState_ctor(void* mem, size_t memSize);
};

extern "C" void Umbra_QueryState_setQueryData(void* ctx, void* p1, void* p2);

void Umbra_Query_init_Umbra_TomeCollection(void* buffer, void* collection)
{
    if (!collection)
        return;

    void* aligned;
    if (!buffer) {
        aligned = (void*)0;
    } else {
        aligned = (void*)(((uintptr_t)buffer + 7) & ~7);
    }

    void* mem = (void*)(((uintptr_t)aligned + 0xef) & ~0xf);
    size_t memSize = ((uintptr_t)buffer - (uintptr_t)mem) + 0x19000;

    _Umbra_QueryState_ctor* ctx = new (aligned) _Umbra_QueryState_ctor(mem, memSize);
    Umbra_QueryState_setQueryData(ctx, nullptr, collection);
}
}   // namespace ns_Umbra_Query_init_Umbra_TomeCollection
