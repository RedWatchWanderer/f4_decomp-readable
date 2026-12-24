// Functions of bnet/UserProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425fcae0
namespace ns_bnet_UserProcessor_GetUser {
// The lock at +0x188 of the owner; locked and unlocked out of line.
struct OwnerLock {
    uint32_t uiState;
};

void bnet_impl_WinSRWMutex_lock_shared(OwnerLock* apLock);   // lock
void bnet_impl_WinSRWMutex_unlock_shared(OwnerLock* apLock);   // unlock

template <class T>
struct OwnerLockPolicy {
    static void Lock(T& arLock) { bnet_impl_WinSRWMutex_lock_shared(&arLock); }
    static void Unlock(T& arLock) { bnet_impl_WinSRWMutex_unlock_shared(&arLock); }
};

// bnet::UserLock, named after its destructor.
class bnet_UserLock_dtor {
public:
    ~bnet_UserLock_dtor();

    void* pData;
};

typedef bnet_UserLock_dtor UserLock;

class Source {
public:
    UserLock bnet_UserProvider_GetUser();   // builds the value into the caller's slot

    char pad00[0x10];
};

namespace bnet {
class UserProcessor {
public:
    UserLock GetUser();

    char pad000[0x178];
    Source kSource;      // 0x178
    OwnerLock kLock;     // 0x188
};
}

// src: PDB 1.10.155 0x1425fcae0
UserLock bnet::UserProcessor::GetUser()
{
    BSAutoLock<OwnerLock, OwnerLockPolicy> lock(&kLock);
    return kSource.bnet_UserProvider_GetUser();
}
}   // namespace ns_bnet_UserProcessor_GetUser
