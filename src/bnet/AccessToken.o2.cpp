// Functions of bnet/AccessToken in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <new>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x14267f850
namespace ns_bnet_AccessToken_IsSet {
bool bnet_AccessToken_IsSet(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x470) != 0x6u;
}
}   // namespace ns_bnet_AccessToken_IsSet
