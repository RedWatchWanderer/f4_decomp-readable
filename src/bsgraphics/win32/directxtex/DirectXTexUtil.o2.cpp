// Functions of bsgraphics/win32/directxtex/DirectXTexUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>

// @f4 0x141d37f80
namespace ns_DirectX_BitsPerPixel {
// src: DirectXTex (MIT License, Microsoft Corporation), BitsPerPixel in
// DirectXTexUtil.cpp: bits per pixel for each DXGI format (0 if unknown).

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

size_t DirectX_BitsPerPixel(DXGI_FORMAT fmt)
{
    switch (static_cast<int>(fmt))
    {
    case 1: case 2: case 3: case 4: // R32G32B32A32_*
        return 128;

    case 5: case 6: case 7: case 8: // R32G32B32_*
        return 96;

    case 9: case 10: case 11: case 12: case 13: case 14: // R16G16B16A16_*
    case 15: case 16: case 17: case 18:                  // R32G32_*
    case 19: case 20: case 21: case 22:                  // R32G8X24 and depth views
        return 64;

    case 23: case 24: case 25: case 26:                  // R10G10B10A2_*
    case 27: case 28: case 29: case 30: case 31: case 32: // R8G8B8A8_*
    case 33: case 34: case 35: case 36: case 37: case 38: // R16G16_*
    case 39: case 40: case 41: case 42: case 43:          // R32_*
    case 44: case 45: case 46: case 47:                   // R24G8 and depth views
    case 67: case 68: case 69:                            // R9G9B9E5, R8G8_B8G8, G8R8_G8B8
    case 87: case 88: case 89: case 90: case 91: case 92: case 93: // B8G8R8A8/X8, XR_BIAS
        return 32;

    case 48: case 49: case 50: case 51: case 52:                   // R8G8_*
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: // R16_*
    case 85: case 86:                                              // B5G6R5, B5G5R5A1
        return 16;

    case 60: case 61: case 62: case 63: case 64: case 65: // R8_*, A8_UNORM
    case 73: case 74: case 75: case 76: case 77: case 78: // BC2, BC3
    case 82: case 83: case 84:                            // BC5
    case 94: case 95: case 96: case 97: case 98: case 99: // BC6H, BC7
        return 8;

    case 66: // R1_UNORM
        return 1;

    case 70: case 71: case 72: // BC1
    case 79: case 80: case 81: // BC4
        return 4;

    default:
        return 0;
    }
}
}   // namespace ns_DirectX_BitsPerPixel
