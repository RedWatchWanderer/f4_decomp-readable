// Functions of facegen/assert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1429367a0
namespace ns_fr2Error {
// Does nothing (an empty override or callback).
void fr2Error()
{
}
}   // namespace ns_fr2Error

// @f4 0x1429367b0
namespace ns_fr2Assert {
typedef uint64_t code_t(...);

void fr2Assert_char_int(void)
{
  return;
}
}   // namespace ns_fr2Assert
