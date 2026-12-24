// Functions of bnet/ScopedSharedMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1425f9670
namespace ns_bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_ctor {
extern "C" {
    void bnet_impl_WinSRWMutex_lock_shared(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        bnet_impl_WinSRWMutex_lock_shared(value);
    }
    return self;
}
}   // namespace ns_bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_ctor

// @f4 0x1425f9cf0
namespace ns_bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_dtor {
void bnet_impl_WinSRWMutex_unlock_shared(void* apObject);

void bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_dtor(void** apThis)
{
	if (*apThis)
		bnet_impl_WinSRWMutex_unlock_shared(*apThis);
}
}   // namespace ns_bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_dtor
