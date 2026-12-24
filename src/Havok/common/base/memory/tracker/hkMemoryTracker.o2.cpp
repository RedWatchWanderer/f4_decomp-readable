// Functions of Havok/common/base/memory/tracker/hkMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcb40
namespace ns_atexit_hkMemoryTracker_getInstance_dummy {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkMemoryTracker_vftable;
extern void* dummy_hkMemoryTracker;

void atexit_hkMemoryTracker_getInstance_dummy()
{
    dummy_hkMemoryTracker = &hkMemoryTracker_vftable;
}
}   // namespace ns_atexit_hkMemoryTracker_getInstance_dummy
