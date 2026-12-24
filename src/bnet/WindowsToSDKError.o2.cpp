// Functions of bnet/WindowsToSDKError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <cassert>

// @f4 0x142642c50
namespace ns_bnet_WindowsToSDKError_GetError {
uint64_t bnet_WindowsToSDKError_GetError(unsigned error) {
    uint64_t result = uint64_t(1) << 48;
    switch (error) {
    case 0: result = 0; break;
    case 18: result = (uint64_t(26) << 48) | 3; break;
    case 8: result = (uint64_t(26) << 48) | 0; break;
    case 6: result = (uint64_t(26) << 48) | 2; break;
    case 50: result = (uint64_t(26) << 48) | 5; break;
    case 259: result = (uint64_t(26) << 48) | 4; break;
    case 122: result = (uint64_t(26) << 48) | 1; break;
    case 87: result = (uint64_t(26) << 48) | 6; break;
    case 12001: result = (uint64_t(27) << 48) | 0; break;
    case 12005: result = (uint64_t(3) << 48) | 0; break;
    case 12006: result = (uint64_t(3) << 48) | 1; break;
    case 12029: result = (uint64_t(3) << 48) | 5; break;
    case 12002: result = (uint64_t(3) << 48) | 6; break;
    case 12007: result = (uint64_t(3) << 48) | 7; break;
    case 12017: result = (uint64_t(3) << 48) | 8; break;
    case 12004: result = (uint64_t(27) << 48) | 1; break;
    case 12009: result = (uint64_t(27) << 48) | 2; break;
    case 12011: result = (uint64_t(27) << 48) | 3; break;
    case 12012: result = (uint64_t(27) << 48) | 4; break;
    case 12015: result = (uint64_t(27) << 48) | 5; break;
    case 12018: result = (uint64_t(27) << 48) | 6; break;
    case 12019: result = (uint64_t(27) << 48) | 7; break;
    case 12030: result = (uint64_t(27) << 48) | 8; break;
    case 12032: result = (uint64_t(27) << 48) | 9; break;
    case 12044: result = (uint64_t(27) << 48) | 10; break;
    case 12100: result = (uint64_t(27) << 48) | 11; break;
    case 12101: result = (uint64_t(27) << 48) | 12; break;
    case 12102: result = (uint64_t(27) << 48) | 13; break;
    case 12103: result = (uint64_t(27) << 48) | 14; break;
    case 12150: result = (uint64_t(27) << 48) | 15; break;
    case 12152: result = (uint64_t(27) << 48) | 16; break;
    case 12153: result = (uint64_t(27) << 48) | 17; break;
    case 12154: result = (uint64_t(27) << 48) | 18; break;
    case 12155: result = (uint64_t(27) << 48) | 19; break;
    case 12156: result = (uint64_t(27) << 48) | 20; break;
    case 12178: result = (uint64_t(27) << 48) | 21; break;
    case 12166: result = (uint64_t(27) << 48) | 22; break;
    case 12167: result = (uint64_t(27) << 48) | 23; break;
    case 12176: result = (uint64_t(27) << 48) | 24; break;
    case 12177: result = (uint64_t(27) << 48) | 25; break;
    case 12172: result = (uint64_t(27) << 48) | 26; break;
    case 12175: result = (uint64_t(27) << 48) | 27; break;
    case 12037: result = (uint64_t(27) << 48) | 28; break;
    case 12038: result = (uint64_t(27) << 48) | 29; break;
    case 12045: result = (uint64_t(27) << 48) | 30; break;
    case 12057: result = (uint64_t(27) << 48) | 31; break;
    case 12157: result = (uint64_t(27) << 48) | 32; break;
    case 12169: result = (uint64_t(27) << 48) | 33; break;
    case 12170: result = (uint64_t(27) << 48) | 34; break;
    case 12179: result = (uint64_t(27) << 48) | 35; break;
    case 12180: result = (uint64_t(27) << 48) | 36; break;
    case 12181: result = (uint64_t(27) << 48) | 37; break;
    case 12182: result = (uint64_t(27) << 48) | 38; break;
    case 12183: result = (uint64_t(27) << 48) | 39; break;
    case 12184: result = (uint64_t(27) << 48) | 40; break;
    case 12185: result = (uint64_t(27) << 48) | 41; break;
    case 12186: result = (uint64_t(27) << 48) | 42; break;
    }
    return result;
}
}   // namespace ns_bnet_WindowsToSDKError_GetError
