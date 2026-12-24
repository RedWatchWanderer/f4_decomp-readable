// Functions of bnet/Observer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425fcc60
namespace ns_bnet_impl_Observer_OnObservableDestruction {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void bnet_impl_Observer_OnObservableDestruction(Cls* self, void** src)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (rbx != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void* rax = *src;
    self->unk00 = nullptr;
    self->unk08 = rax;
    if (rbx != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace ns_bnet_impl_Observer_OnObservableDestruction
