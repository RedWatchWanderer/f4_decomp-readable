// Functions of game/misc/AppMemory_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140d0c4f0
namespace ns_ScrapHeap_QMaxMemory {
// Returns the fixed value 0x4000000; what the value means is not known yet.
int ScrapHeap_QMaxMemory()
{
    return 0x4000000;
}
}   // namespace ns_ScrapHeap_QMaxMemory
