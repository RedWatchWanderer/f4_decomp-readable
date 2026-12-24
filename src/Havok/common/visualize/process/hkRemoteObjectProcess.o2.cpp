// Functions of Havok/common/visualize/process/hkRemoteObjectProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a8eff0
namespace ns_hkRemoteObjectClientSideListener_sendObject {
struct CallbackHolder
{
    uint64_t unk00;
    void (*callback)(void* arg);
};

void hkRemoteObjectClientSideListener_sendObject(CallbackHolder* holder, void* arg)
{
    if (holder->callback != 0)
        holder->callback(arg);
}
}   // namespace ns_hkRemoteObjectClientSideListener_sendObject
