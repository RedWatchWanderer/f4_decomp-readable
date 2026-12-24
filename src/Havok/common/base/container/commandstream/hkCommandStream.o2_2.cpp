// Functions of Havok/common/base/container/commandstream/hkCommandStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfca80
namespace ns_atexit_g_errorDispatcher {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* g_errorDispatcher;

void atexit_g_errorDispatcher()
{
    g_errorDispatcher = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_g_errorDispatcher
