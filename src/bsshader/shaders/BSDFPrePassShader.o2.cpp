// Functions of bsshader/shaders/BSDFPrePassShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x142b4cf70
namespace ns_init_spBoneTintingMaskTexture {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_spBoneTintingMaskTexture();

void init_spBoneTintingMaskTexture()
{
    atexit_atonexit(atexit_spBoneTintingMaskTexture);
}
}   // namespace ns_init_spBoneTintingMaskTexture

// @f4 0x142b4cf80
namespace ns_init_spBoneTintingScanTexture {
void atexit_atonexit(void (*)());
void atexit_spBoneTintingScanTexture();

void init_spBoneTintingScanTexture()
{
    atexit_atonexit(atexit_spBoneTintingScanTexture);
}
}   // namespace ns_init_spBoneTintingScanTexture
