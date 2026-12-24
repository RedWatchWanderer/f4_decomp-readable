// Functions of Havok/common/base/memory/router/hkMemoryRouter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adfaf0
namespace ns_init_hkMemoryRouter_s_memoryRouter {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t atexit_hkMemoryRouter_s_memoryRouter;

void atexit_atonexit(uint32_t* key);

void init_hkMemoryRouter_s_memoryRouter()
{
    uint32_t key = TlsAlloc();
    hkMemoryRouter_s_memoryRouter = key;
    atexit_atonexit(&atexit_hkMemoryRouter_s_memoryRouter);
}
}   // namespace ns_init_hkMemoryRouter_s_memoryRouter
