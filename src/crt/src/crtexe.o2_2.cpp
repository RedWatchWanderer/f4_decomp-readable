// Functions of crt/src/crtexe in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937000
namespace ns_WinMainCRTStartup {
// src: reasoned name

void security_init_cookie();
void* tmainCRTStartup();

void* WinMainCRTStartup()
{
    security_init_cookie();
    return tmainCRTStartup();
}
}   // namespace ns_WinMainCRTStartup
