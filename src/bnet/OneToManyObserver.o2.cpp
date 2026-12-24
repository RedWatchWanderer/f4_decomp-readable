// Functions of bnet/OneToManyObserver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <algorithm>
#include <assert.h>

// @f4 0x1425eaa60
namespace ns_bnet_impl_OneToManyObserver_OnObservableDestruction {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

extern "C" void bnet_impl_OneToManyObserver_OnObservableDestruction(Cls* self)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->ptr08 = nullptr;
    if (p != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
}
}   // namespace ns_bnet_impl_OneToManyObserver_OnObservableDestruction
