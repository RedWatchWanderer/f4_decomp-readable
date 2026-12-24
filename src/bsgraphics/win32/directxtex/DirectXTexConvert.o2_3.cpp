// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141d3ff50
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("E_POINTER")
#pragma push_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
namespace ns_DirectX_Convert_DirectX_Image_DXGI_FORMAT_u_long_float_DirectX_ScratchImage {
// src: PC_PDB_2019 0x141d3ff50, DirectXTex (DirectXTexConvert.cpp), DirectX::Convert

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
    DXGI_FORMAT_BC7_UNORM_SRGB = 99,
    DXGI_FORMAT_FORCE_UINT = 0xffffffff
};

struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
typedef _GUID WICPixelFormatGUID;

#define E_POINTER ((long)0x80004003L)
#define E_INVALIDARG ((long)0x80070057L)
#define HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED ((long)0x80070032L)

namespace DirectX
{
    struct Image
    {
        unsigned __int64 width;
        unsigned __int64 height;
        DXGI_FORMAT format;
        unsigned __int64 rowPitch;
        unsigned __int64 slicePitch;
        unsigned char* pixels;
    };

    class ScratchImage
    {
    public:
        long Initialize2D(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 arraySize, unsigned __int64 mipLevels);
        void Release();
        const Image* GetImage(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const;
    };

    bool IsTypeless(DXGI_FORMAT fmt);
    bool _DXGIToWIC(DXGI_FORMAT format, _GUID& guid);

    inline bool IsValid(DXGI_FORMAT fmt)
    {
        return (static_cast<unsigned __int64>(fmt) >= 1 && static_cast<unsigned __int64>(fmt) <= 99);
    }

    inline bool IsCompressed(DXGI_FORMAT fmt)
    {
        switch (fmt)
        {
        case DXGI_FORMAT_BC1_TYPELESS:
        case DXGI_FORMAT_BC1_UNORM:
        case DXGI_FORMAT_BC1_UNORM_SRGB:
        case DXGI_FORMAT_BC2_TYPELESS:
        case DXGI_FORMAT_BC2_UNORM:
        case DXGI_FORMAT_BC2_UNORM_SRGB:
        case DXGI_FORMAT_BC3_TYPELESS:
        case DXGI_FORMAT_BC3_UNORM:
        case DXGI_FORMAT_BC3_UNORM_SRGB:
        case DXGI_FORMAT_BC4_TYPELESS:
        case DXGI_FORMAT_BC4_UNORM:
        case DXGI_FORMAT_BC4_SNORM:
        case DXGI_FORMAT_BC5_TYPELESS:
        case DXGI_FORMAT_BC5_UNORM:
        case DXGI_FORMAT_BC5_SNORM:
        case DXGI_FORMAT_BC6H_TYPELESS:
        case DXGI_FORMAT_BC6H_UF16:
        case DXGI_FORMAT_BC6H_SF16:
        case DXGI_FORMAT_BC7_TYPELESS:
        case DXGI_FORMAT_BC7_UNORM:
        case DXGI_FORMAT_BC7_UNORM_SRGB:
            return true;
        default:
            return false;
        }
    }
}

// file-local converters of DirectXTexConvert.cpp
long DirectX_ConvertUsingWIC(const DirectX::Image& srcImage, const WICPixelFormatGUID& pfGUID, const WICPixelFormatGUID& targetGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertUsingWIC
long DirectX_ConvertFromWIC(const DirectX::Image& srcImage, const WICPixelFormatGUID& pfGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertFromWIC
long DirectX_ConvertToWIC(const DirectX::Image& srcImage, const WICPixelFormatGUID& targetGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertToWIC
long DirectX_Convert(const DirectX::Image& srcImage, unsigned long filter, const DirectX::Image& destImage);   // _Convert

namespace DirectX
{
    long Convert(const Image& srcImage, DXGI_FORMAT format, unsigned long filter, float threshold, ScratchImage& image)
    {
        if ((srcImage.format == format) || !IsValid(format))
            return E_INVALIDARG;

        if (!srcImage.pixels)
            return E_POINTER;

        if (IsCompressed(srcImage.format) || IsCompressed(format)
            || IsTypeless(srcImage.format) || IsTypeless(format))
            return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;

        if ((srcImage.width > 0xFFFFFFFF) || (srcImage.height > 0xFFFFFFFF))
            return E_INVALIDARG;

        long hr = image.Initialize2D(format, srcImage.width, srcImage.height, 1, 1);
        if (hr < 0)
            return hr;

        const Image* rimage = image.GetImage(0, 0, 0);
        if (!rimage)
        {
            image.Release();
            return E_POINTER;
        }

        WICPixelFormatGUID pfGUID;
        if (_DXGIToWIC(srcImage.format, pfGUID))
        {
            WICPixelFormatGUID targetGUID;
            if (_DXGIToWIC(format, targetGUID))
            {
                // both formats are WIC supported
                hr = DirectX_ConvertUsingWIC(srcImage, pfGUID, targetGUID, filter, threshold, *rimage);
            }
            else
            {
                // only the source format is WIC supported
                hr = DirectX_ConvertFromWIC(srcImage, pfGUID, filter, threshold, *rimage);
            }
        }
        else
        {
            WICPixelFormatGUID targetGUID;
            if (_DXGIToWIC(format, targetGUID))
            {
                // only the target format is WIC supported
                hr = DirectX_ConvertToWIC(srcImage, targetGUID, filter, threshold, *rimage);
            }
            else
            {
                // neither format is WIC supported
                hr = DirectX_Convert(srcImage, filter, *rimage);
            }
        }

        if (hr < 0)
        {
            image.Release();
            return hr;
        }

        return 0;
    }
}
}   // namespace ns_DirectX_Convert_DirectX_Image_DXGI_FORMAT_u_long_float_DirectX_ScratchImage
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("E_POINTER")
#pragma pop_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
