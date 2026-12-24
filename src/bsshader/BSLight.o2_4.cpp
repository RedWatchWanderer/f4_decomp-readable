// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x142b4ca90
namespace ns_init_BSLight_spFadeNodeListFenceObject {
void atexit_atonexit(void (*)());
void atexit_BSLight_spFadeNodeListFenceObject();

void init_BSLight_spFadeNodeListFenceObject()
{
    atexit_atonexit(atexit_BSLight_spFadeNodeListFenceObject);
}
}   // namespace ns_init_BSLight_spFadeNodeListFenceObject
