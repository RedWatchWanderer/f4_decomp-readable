// Functions of Havok/common/base/memory/router/hkMemoryRouter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbfb0
namespace ns_atexit_hkMemoryRouter_s_memoryRouter {
struct RouterCleanup : hkMemoryRouter
{
    static void ReleaseSlot()
    {
        s_memoryRouter.~hkThreadLocalData();
    }
};

void atexit_hkMemoryRouter_s_memoryRouter()
{
    RouterCleanup::ReleaseSlot();
}
}   // namespace ns_atexit_hkMemoryRouter_s_memoryRouter
