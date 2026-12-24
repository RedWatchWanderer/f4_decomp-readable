// Functions of bnet/ScopedMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1425f0da0
namespace ns_bnet_impl_ScopedMutex_bnet_impl_Mutex_ctor {
extern "C" {
    void bnet_impl_Mutex_lock(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* bnet_impl_ScopedMutex_bnet_impl_Mutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        bnet_impl_Mutex_lock(value);
    }
    return self;
}
}   // namespace ns_bnet_impl_ScopedMutex_bnet_impl_Mutex_ctor
