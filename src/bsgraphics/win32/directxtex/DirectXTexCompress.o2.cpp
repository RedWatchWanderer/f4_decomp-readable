// Functions of bsgraphics/win32/directxtex/DirectXTexCompress in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x141d55040
namespace ns_DirectX_DefaultDecompress {
// src: DirectXTex (MIT License, Microsoft Corporation), _DefaultDecompress in
// DirectXTexCompress.cpp: picks a plain format to decode a block-compressed one into.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8G8_UNORM = 49,
    DXGI_FORMAT_R8G8_SNORM = 51,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_R8_SNORM = 63,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

DXGI_FORMAT DirectX_DefaultDecompress(DXGI_FORMAT format)
{
    switch (format)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
        return DXGI_FORMAT_R8G8B8A8_UNORM;

    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
        return DXGI_FORMAT_R8_UNORM;

    case DXGI_FORMAT_BC4_SNORM:
        return DXGI_FORMAT_R8_SNORM;

    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
        return DXGI_FORMAT_R8G8_UNORM;

    case DXGI_FORMAT_BC5_SNORM:
        return DXGI_FORMAT_R8G8_SNORM;

    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
        // BC6H is always alpha 1.0, but this format is more widely supported
        return DXGI_FORMAT_R32G32B32A32_FLOAT;

    default:
        return DXGI_FORMAT_UNKNOWN;
    }
}
}   // namespace ns_DirectX_DefaultDecompress

// @f4 0x141d550e0
namespace ns_DirectX_DecompressBC {
// src: DirectXTex (MIT License, Microsoft Corporation), _DecompressBC in
// DirectXTexCompress.cpp: decodes a block-compressed image into a plain one.

typedef __m128 XMVECTOR;
typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

typedef void (*BC_DECODE)(XMVECTOR* pColor, const uint8_t* pBC);

extern "C" void DirectX_D3DXDecodeBC1_address(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC2(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC3(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC5U(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC5S(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DirectX_D3DXDecodeBC6HU(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DirectX_D3DXDecodeBC6HS(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DirectX_D3DXDecodeBC7(XMVECTOR* pColor, const uint8_t* pBC);

size_t DirectX_BitsPerPixel(DXGI_FORMAT fmt);
bool   DirectX_StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
void   DirectX_ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, uint32_t flags);

HRESULT DecompressBC(const Image& cImage, const Image& result)
{
    if (!cImage.pixels || !result.pixels)
        return 0x80004003;

    // Image must be a multiple of 4 (degenerate sizes 1 and 2 are allowed)
    size_t width = cImage.width;
    if ((width % 4) != 0) {
        if (width != 1 && width != 2)
            return 0x80070057;
    }
    size_t height = cImage.height;
    if ((height % 4) != 0) {
        if (height != 1 && height != 2)
            return 0x80070057;
    }

    DXGI_FORMAT format = result.format;
    size_t dbpp = DirectX_BitsPerPixel(format);
    if (!dbpp)
        return 0x80004005;

    if (dbpp < 8)
        return 0x80070032;

    dbpp = (dbpp + 7) / 8;

    uint8_t* pDest = result.pixels;
    if (!pDest)
        return 0x80004003;

    DXGI_FORMAT cformat;
    switch (cImage.format) {
    case DXGI_FORMAT_BC1_TYPELESS:  cformat = DXGI_FORMAT_BC1_UNORM; break;
    case DXGI_FORMAT_BC2_TYPELESS:  cformat = DXGI_FORMAT_BC2_UNORM; break;
    case DXGI_FORMAT_BC3_TYPELESS:  cformat = DXGI_FORMAT_BC3_UNORM; break;
    case DXGI_FORMAT_BC4_TYPELESS:  cformat = DXGI_FORMAT_BC4_UNORM; break;
    case DXGI_FORMAT_BC5_TYPELESS:  cformat = DXGI_FORMAT_BC5_UNORM; break;
    case DXGI_FORMAT_BC6H_TYPELESS: cformat = DXGI_FORMAT_BC6H_UF16; break;
    case DXGI_FORMAT_BC7_TYPELESS:  cformat = DXGI_FORMAT_BC7_UNORM; break;
    default:                        cformat = cImage.format;         break;
    }

    BC_DECODE pfDecode;
    size_t sbpp;
    switch (cformat) {
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC1_address; sbpp = 8;  break;
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC2; sbpp = 16; break;
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC3; sbpp = 16; break;
    case DXGI_FORMAT_BC4_UNORM:         pfDecode = DirectX_D3DXDecodeBC4U; sbpp = 8;  break;
    case DXGI_FORMAT_BC4_SNORM:         pfDecode = DirectX_D3DXDecodeBC4S; sbpp = 8;  break;
    case DXGI_FORMAT_BC5_UNORM:         pfDecode = DirectX_D3DXDecodeBC5U; sbpp = 16; break;
    case DXGI_FORMAT_BC5_SNORM:         pfDecode = DirectX_D3DXDecodeBC5S; sbpp = 16; break;
    case DXGI_FORMAT_BC6H_UF16:         pfDecode = DirectX_D3DXDecodeBC6HU; sbpp = 16; break;
    case DXGI_FORMAT_BC6H_SF16:         pfDecode = DirectX_D3DXDecodeBC6HS; sbpp = 16; break;
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC7; sbpp = 16; break;
    default:
        return 0x80070032;
    }

    XMVECTOR temp[16];
    const uint8_t* pSrc = cImage.pixels;
    const size_t rowPitch = result.rowPitch;
    for (size_t h = 0; h < cImage.height; h += 4) {
        const uint8_t* sptr = pSrc;
        uint8_t* dptr = pDest;
        for (size_t count = 0; count < cImage.rowPitch; count += sbpp) {
            pfDecode(temp, sptr);
            DirectX_ConvertScanline(temp, 16, format, cformat, 0);

            if (!DirectX_StoreScanline(dptr, rowPitch, format, &temp[0], 4))
                return 0x80004005;

            if (result.height > 1) {
                if (!DirectX_StoreScanline(dptr + rowPitch, rowPitch, format, &temp[4], 4))
                    return 0x80004005;

                if (result.height > 2) {
                    if (!DirectX_StoreScanline(dptr + rowPitch * 2, rowPitch, format, &temp[8], 4))
                        return 0x80004005;

                    if (!DirectX_StoreScanline(dptr + rowPitch * 3, rowPitch, format, &temp[12], 4))
                        return 0x80004005;
                }
            }

            sptr += sbpp;
            dptr += dbpp * 4;
        }

        pSrc += cImage.rowPitch;
        pDest += rowPitch * 4;
    }

    return 0;
}
}   // namespace ns_DirectX_DecompressBC
