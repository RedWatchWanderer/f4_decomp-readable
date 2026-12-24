// Functions of bnet/NetworkLoop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <windows.h>
#include <vector>
#include <intrin.h>
#include <stdexcept>

// @f4 0x1425f4770
namespace ns_bnet_NetworkLoop_GetSleepTime {
struct Obj {
    char m_pad_0x0[0xd448];
    int m_value;
};

int bnet_NetworkLoop_GetSleepTime(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_NetworkLoop_GetSleepTime

// @f4 0x1425f4790
namespace ns_bnet_NetworkLoop_GetThreadId {
// src: PDB 1.10.155 0x1425f4790
struct Src { char pad[0xd588]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_NetworkLoop_GetThreadId(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace ns_bnet_NetworkLoop_GetThreadId

// @f4 0x1425f5f80
namespace ns_bnet_NetworkLoop_Terminate {
// Reasoned: sets the busy flag at 0xd468; returns the previous value.
struct bnet_NetworkLoop_Terminate_Object
{
    long bnet_NetworkLoop_Terminate();

    uint8_t       unk0000[0xd468];
    volatile long busy; // 0xd468
};

long bnet_NetworkLoop_Terminate_Object::bnet_NetworkLoop_Terminate()
{
    return _InterlockedExchange(&busy, 1);
}
}   // namespace ns_bnet_NetworkLoop_Terminate
