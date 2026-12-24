// Functions of bscompanion/BSByteBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec7d0
namespace ns_init_BSByteBuffer_DEFAULT_NAME {
class BSFixedString;

extern BSFixedString BSByteBuffer_DEFAULT_NAME;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSByteBuffer_DEFAULT_NAME();
extern int atexit_atonexit(void (*cleanup)());

void init_BSByteBuffer_DEFAULT_NAME()
{
    BSFixedString_ctor_char(&BSByteBuffer_DEFAULT_NAME, "unnamed");
    atexit_atonexit(atexit_BSByteBuffer_DEFAULT_NAME);
}
}   // namespace ns_init_BSByteBuffer_DEFAULT_NAME
