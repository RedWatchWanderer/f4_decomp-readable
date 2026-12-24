// Functions of bnet/InternalUser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fb4a0
namespace ns_bnet_InternalUser_SetUserJob {
struct Obj {
    char m_pad_0x0[0x15d8];
    void* m_value;
};

void bnet_InternalUser_SetUserJob(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_InternalUser_SetUserJob
