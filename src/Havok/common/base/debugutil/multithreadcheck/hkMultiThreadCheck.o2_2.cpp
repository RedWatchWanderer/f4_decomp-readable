// Functions of Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfca70
namespace ns_atexit_hkMultiThreadCheck_s_stackTracer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkMultiThreadCheck_s_stackTracer;
void hkStackTracer_dtor(void *object);

void atexit_hkMultiThreadCheck_s_stackTracer() { hkStackTracer_dtor(&hkMultiThreadCheck_s_stackTracer); }
}   // namespace ns_atexit_hkMultiThreadCheck_s_stackTracer
