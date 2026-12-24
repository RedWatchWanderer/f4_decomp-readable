// Functions of bscompanion/BSByteBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bfd150
namespace ns_atexit_BSByteBuffer_DEFAULT_NAME {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSByteBuffer_DEFAULT_NAME;
void BSFixedString_dtor(void *object);

void atexit_BSByteBuffer_DEFAULT_NAME() { BSFixedString_dtor(&BSByteBuffer_DEFAULT_NAME); }
}   // namespace ns_atexit_BSByteBuffer_DEFAULT_NAME
