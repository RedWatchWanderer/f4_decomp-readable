// Functions of bsgraphics/win32/directxtex/DirectXTexMipmaps in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141d51410
namespace ns_DirectX_GenerateMipMaps_DirectX_Image_u_long_u_int64_DirectX_ScratchImage_bool {
// src: PC_PDB_2019 0x141d51410
// src: DirectXTex apr2013 DirectXTexMipmaps.cpp, GenerateMipMaps (MIT licence, Copyright (c) Microsoft Corporation)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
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

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;

namespace DirectX
{

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width, height, depth, arraySize, mipLevels;
    uint32_t miscFlags, miscFlags2;
    DXGI_FORMAT format;
    int dimension;
};

class ScratchImage
{
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }

    long Initialize1D(DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels);
    long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;

    const TexMetadata& GetMetadata() const { return _metadata; }
    const Image* GetImages() const { return _image; }
    size_t GetImageCount() const { return _nimages; }

private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
long _ConvertToR32G32B32A32(const Image& srcImage, ScratchImage& image);
long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata, DXGI_FORMAT outFormat, ScratchImage& result);

long _GenerateMipMapsUsingWIC(const Image& baseImage, unsigned long filter, size_t levels, const GUID& pfGUID, ScratchImage& mipChain, size_t item);

inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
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

inline size_t _CountMips(size_t width, size_t height)
{
    size_t mipLevels = 1;

    while (height > 1 || width > 1)
    {
        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        ++mipLevels;
    }

    return mipLevels;
}

inline bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels)
{
    if (mipLevels > 1)
    {
        size_t maxMips = _CountMips(width, height);
        if (mipLevels > maxMips)
            return false;
    }
    else if (mipLevels == 0)
    {
        mipLevels = _CountMips(width, height);
    }
    else
    {
        mipLevels = 1;
    }
    return true;
}

long GenerateMipMaps(const Image& baseImage, unsigned long filter, size_t levels, ScratchImage& mipChain, bool allow1D)
{
    if (!IsValid(baseImage.format))
        return 0x80070057;

    if (!baseImage.pixels)
        return 0x80004003;

    if (!_CalculateMipLevels(baseImage.width, baseImage.height, levels))
        return 0x80070057;

    if (IsCompressed(baseImage.format))
    {
        return 0x80070032;
    }

    switch (filter & 0xF00000)
    {
    case 0:
    case 0x100000:
    case 0x200000:
    case 0x300000:
    case 0x400000:
        {
            GUID pfGUID;
            if (_DXGIToWIC(baseImage.format, pfGUID))
            {
                long hr = (baseImage.height > 1 || !allow1D)
                    ? mipChain.Initialize2D(baseImage.format, baseImage.width, baseImage.height, 1, levels)
                    : mipChain.Initialize1D(baseImage.format, baseImage.width, 1, levels);
                if (hr < 0)
                    return hr;

                return _GenerateMipMapsUsingWIC(baseImage, filter, levels, pfGUID, mipChain, 0);
            }
            else
            {
                ScratchImage temp;
                long hr = _ConvertToR32G32B32A32(baseImage, temp);
                if (hr < 0)
                    return hr;

                const Image* timg = temp.GetImage(0, 0, 0);
                if (!timg)
                    return 0x80004003;

                ScratchImage tMipChain;
                hr = _GenerateMipMapsUsingWIC(*timg, filter, levels, GUID_WICPixelFormat128bppRGBAFloat_2, tMipChain, 0);
                if (hr < 0)
                    return hr;

                temp.Release();

                return _ConvertFromR32G32B32A32(tMipChain.GetImages(), tMipChain.GetImageCount(), tMipChain.GetMetadata(), baseImage.format, mipChain);
            }
        }
        break;

    default:
        return 0x80070032;
    }
}

}
}   // namespace ns_DirectX_GenerateMipMaps_DirectX_Image_u_long_u_int64_DirectX_ScratchImage_bool

// @f4 0x141d516b0
namespace ns_DirectX_GenerateMipMaps_DirectXTexMipmaps {
// src: PC_PDB_2019 0x141d516b0 DirectX::GenerateMipMaps (BSGraphics/Win32/DirectXTex/DirectXTexMipmaps.cpp)
// src: DirectXTex dec2012 DirectXTexMipmaps.cpp, GenerateMipMaps(srcImages, nimages, metadata, ...)
//      (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2
};

struct _GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
};
typedef _GUID GUID;

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;   // GUID_WICPixelFormat128bppRGBAFloat

namespace DirectX
{

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;

    size_t ComputeIndex(size_t mip, size_t item, size_t slice) const;
};

class ScratchImage
{
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }

    long Initialize(const TexMetadata& mdata);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;

    const TexMetadata& GetMetadata() const { return _metadata; }
    const Image* GetImages() const { return _image; }
    size_t GetImageCount() const { return _nimages; }

private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
long _ConvertToR32G32B32A32(const Image& srcImage, ScratchImage& image);
long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                              DXGI_FORMAT outFormat, ScratchImage& result);
long _GenerateMipMapsUsingWIC(const Image& baseImage, unsigned long filter, size_t levels,
                              const GUID& targetGUID, ScratchImage& mipChain, size_t item);

inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78:
    case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;

    default:
        return false;
    }
}

const unsigned long TEX_FILTER_MASK = 0xF00000;

long GenerateMipMaps(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                     unsigned long filter, size_t levels, ScratchImage& mipChain)
{
    DXGI_FORMAT format;
    if (!srcImages || !nimages || !IsValid(format = metadata.format))
        return static_cast<long>(0x80070057);

    if (metadata.dimension == TEX_DIMENSION_TEXTURE3D || IsCompressed(format))
        return static_cast<long>(0x80070032);

    if (!_CalculateMipLevels(metadata.width, metadata.height, levels))
        return static_cast<long>(0x80070057);

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case 0x100000:
    case 0x200000:
    case 0x300000:
    case 0x400000:
        {
            GUID pfGUID;
            if (_DXGIToWIC(format, pfGUID))
            {
                const size_t nlevels = levels;
                TexMetadata mdata2 = metadata;
                mdata2.mipLevels = nlevels;
                hr = mipChain.Initialize(mdata2);
                if (hr < 0)
                    return hr;

                for (size_t item = 0; item < metadata.arraySize; ++item)
                {
                    size_t index = metadata.ComputeIndex(0, item, 0);
                    if (index >= nimages)
                    {
                        mipChain.Release();
                        return static_cast<long>(0x80004005);
                    }

                    const Image& baseImage = srcImages[index];

                    hr = _GenerateMipMapsUsingWIC(baseImage, filter, nlevels, pfGUID, mipChain, item);
                    if (hr < 0)
                    {
                        mipChain.Release();
                        return hr;
                    }
                }

                return 0;
            }
            else
            {
                TexMetadata mdata2 = metadata;
                mdata2.mipLevels = levels;
                mdata2.format = DXGI_FORMAT_R32G32B32A32_FLOAT;
                ScratchImage tMipChain;
                hr = tMipChain.Initialize(mdata2);
                if (hr < 0)
                    return hr;

                for (size_t item = 0; item < metadata.arraySize; ++item)
                {
                    size_t index = metadata.ComputeIndex(0, item, 0);
                    if (index >= nimages)
                        return static_cast<long>(0x80004005);

                    const Image& baseImage = srcImages[index];

                    ScratchImage temp;
                    hr = _ConvertToR32G32B32A32(baseImage, temp);
                    if (hr < 0)
                        return hr;

                    const Image* timg = temp.GetImage(0, 0, 0);
                    if (!timg)
                        return static_cast<long>(0x80004003);

                    hr = _GenerateMipMapsUsingWIC(*timg, filter, levels, GUID_WICPixelFormat128bppRGBAFloat_2, tMipChain, item);
                    if (hr < 0)
                        return hr;
                }

                return _ConvertFromR32G32B32A32(tMipChain.GetImages(), tMipChain.GetImageCount(),
                                                tMipChain.GetMetadata(), metadata.format, mipChain);
            }
        }
        break;

    default:
        return static_cast<long>(0x80070032);
    }
}

}
}   // namespace ns_DirectX_GenerateMipMaps_DirectXTexMipmaps

// @f4 0x141d519e0
#pragma push_macro("E_FAIL")
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("E_NOTIMPL")
#pragma push_macro("E_POINTER")
#pragma push_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
namespace ns_DirectX_GenerateMipMaps3D_DirectX_Image_u_int64_u_long_u_int64_DirectX_ScratchImage {
// src: PC_PDB_2019 0x141d519e0, DirectXTex (DirectXTexMipmaps.cpp), DirectX::GenerateMipMaps3D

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

#define E_FAIL ((long)0x80004005L)
#define E_NOTIMPL ((long)0x80004001L)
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
        void Release();
    };

    enum TEX_FILTER_FLAGS
    {
        TEX_FILTER_POINT = 0x100000,
        TEX_FILTER_LINEAR = 0x200000,
        TEX_FILTER_CUBIC = 0x300000,
        TEX_FILTER_FANT = 0x400000,
        TEX_FILTER_MASK = 0xF00000,
    };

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

    inline bool ispow2(unsigned __int64 x)
    {
        return ((x != 0) && !(x & (x - 1)));
    }

    bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels);

    long GenerateMipMaps3D(const Image* baseImages, unsigned __int64 depth, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain);
}

// _Setup3DMips only writes through the mip chain it is given (its body is visible in the original unit).
// src: PC_PDB_2019 (DirectX::_Setup3DMips, _Generate3DMipsPointFilter, _Generate3DMipsBoxFilter; static in their unit)
__declspec(noalias) long DirectX_Setup3DMips(const DirectX::Image* baseImages, unsigned __int64 depth, unsigned __int64 levels, DirectX::ScratchImage& mipChain);
long DirectX_Generate3DMipsPointFilter(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);
long DirectX_Generate3DMipsBoxFilter(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);

long DirectX::GenerateMipMaps3D(const Image* baseImages, unsigned __int64 depth, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain)
{
    if (!baseImages || !depth)
        return E_INVALIDARG;

    DXGI_FORMAT format = baseImages[0].format;
    unsigned __int64 width = baseImages[0].width;
    unsigned __int64 height = baseImages[0].height;

    if (!ispow2(width) || !ispow2(height) || !ispow2(depth))
        return E_INVALIDARG;

    if (!_CalculateMipLevels3D(width, height, depth, levels))
        return E_INVALIDARG;

    for (unsigned __int64 slice = 0; slice < depth; ++slice)
    {
        if (!baseImages[slice].pixels)
            return E_POINTER;

        if (baseImages[slice].format != format || baseImages[slice].width != width || baseImages[slice].height != height)
        {
            // All base images must be the same format, width, and height
            return E_FAIL;
        }
    }

    if (IsCompressed(format))
    {
        // We don't support generating mipmaps from compressed images, as those should be generated before compression
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;
    }

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case TEX_FILTER_FANT:
        hr = DirectX_Setup3DMips(baseImages, depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = DirectX_Generate3DMipsBoxFilter(depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_POINT:
        hr = DirectX_Setup3DMips(baseImages, depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = DirectX_Generate3DMipsPointFilter(depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_LINEAR:
        // Need to implement a 3D bi-linear filter (2x2x2)
        return E_NOTIMPL;

    case TEX_FILTER_CUBIC:
        // Need to implement a 3D bi-cubic filter (3x3x3)
        return E_NOTIMPL;

    default:
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;
    }
}
}   // namespace ns_DirectX_GenerateMipMaps3D_DirectX_Image_u_int64_u_long_u_int64_DirectX_ScratchImage
#pragma pop_macro("E_FAIL")
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("E_NOTIMPL")
#pragma pop_macro("E_POINTER")
#pragma pop_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")

// @f4 0x141d51ed0
namespace ns_DirectX_CalculateMipLevels {
bool DirectX_CalculateMipLevels(uint64_t width, uint64_t height, uint64_t* out)
{
    uint64_t n = *out;
    uint64_t count = 1;
    if (n > 1) {
        while (height > 1 || width > 1) {
            if (height > 1)
                height >>= 1;
            if (width > 1)
                width >>= 1;
            ++count;
        }
        if (n > count)
            return false;
    } else {
        if (n == 0) {
            while (height > 1 || width > 1) {
                if (height > 1)
                    height >>= 1;
                if (width > 1)
                    width >>= 1;
                ++count;
            }
        }
        *out = count;
    }
    return true;
}
}   // namespace ns_DirectX_CalculateMipLevels

// @f4 0x141d51f40
namespace ns_DirectX_CountMips3D {
// src: DirectXTex (MIT License, Microsoft Corporation), _CountMips3D in
// DirectXTexMipmaps.cpp: number of mip levels down to 1x1x1.

size_t DirectX_CountMips3D(size_t width, size_t height, size_t depth)
{
    size_t mipLevels = 1;

    while (height > 1 || width > 1 || depth > 1)
    {
        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        if (depth > 1)
            depth >>= 1;

        ++mipLevels;
    }

    return mipLevels;
}
}   // namespace ns_DirectX_CountMips3D

// @f4 0x141d51f80
namespace ns_DirectX_CalculateMipLevels3D {
namespace DirectX
{
    static unsigned __int64 DirectX_CountMips3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth)
    {
        if (width <= 1 && height <= 1 && depth <= 1)
            return 1;
        return 1 + DirectX_CountMips3D(width > 1 ? width >> 1 : width, height > 1 ? height >> 1 : height, depth > 1 ? depth >> 1 : depth);
    }

    static inline bool _IsPowerOf2(unsigned __int64 value)
    {
        return value != 0 && (value & (value - 1)) == 0;
    }

    // src: PC_PDB_2019 0x141d51f80
    bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels)
    {
        unsigned __int64 requested = mipLevels;
        if (requested > 1)
        {
            if (!_IsPowerOf2(width) || !_IsPowerOf2(height) || !_IsPowerOf2(depth))
                return false;
            if (requested > DirectX_CountMips3D(width, height, depth))
                return false;
        }
        else
        {
            if (requested == 0 && _IsPowerOf2(width) && _IsPowerOf2(height) && _IsPowerOf2(depth))
            {
                mipLevels = DirectX_CountMips3D(width, height, depth);
                return true;
            }
            mipLevels = 1;
        }
        return true;
    }
}
}   // namespace ns_DirectX_CalculateMipLevels3D
