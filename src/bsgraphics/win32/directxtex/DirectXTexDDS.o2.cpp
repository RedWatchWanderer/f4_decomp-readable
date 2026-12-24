// Functions of bsgraphics/win32/directxtex/DirectXTexDDS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <windows.h>
#include <dxgiformat.h>
#include <ole2.h>
#include <wincodec.h>
#include <memory>

// @f4 0x141d388a0
namespace ns_DirectX_GetMetadataFromDDSMemory {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), GetMetadataFromDDSMemory
// in DirectXTexDDS.cpp: checks the arguments, then decodes the DDS header with no conversion flags.

struct TexMetadata;

// _DecodeDDSHeader
long DirectX_DecodeDDSHeader(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata, uint32_t* convFlags);

long DirectX_GetMetadataFromDDSMemory(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata)
{
    if (!source || size == 0)
        return 0x80070057; // E_INVALIDARG

    return DirectX_DecodeDDSHeader(source, size, flags, metadata, 0);
}
}   // namespace ns_DirectX_GetMetadataFromDDSMemory

// @f4 0x141d38a30
namespace ns_DirectX_LoadFromDDSMemory {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), LoadFromDDSMemory
// in DirectXTexDDS.cpp: decodes a DDS file held in memory into a scratch image.

typedef long HRESULT;

struct Image;

struct TexMetadata
{
    size_t   width;
    size_t   height;
    size_t   depth;
    size_t   arraySize;
    size_t   mipLevels;
    uint32_t miscFlags;
    int32_t  format;
    int32_t  dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void DirectX_ScratchImage_Release(ScratchImage* images);                             // ScratchImage::Release
HRESULT DirectX_ScratchImage_Initialize(ScratchImage* images, const TexMetadata& mdata); // ScratchImage::Initialize
HRESULT DirectX_DecodeDDSHeader(const void* source, size_t size, uint32_t flags, TexMetadata& metadata, uint32_t* convFlags); // _DecodeDDSHeader
HRESULT DirectX_CopyImage(const void* pixels, size_t size, const TexMetadata& metadata, uint32_t cpFlags,
    uint32_t convFlags, const uint32_t* pal8, const ScratchImage& image); // _CopyImage

HRESULT DirectX_LoadFromDDSMemory(const void* pSource, size_t size, uint32_t flags, TexMetadata* metadata, ScratchImage& image)
{
    if (!pSource || size == 0)
        return 0x80070057; // E_INVALIDARG

    DirectX_ScratchImage_Release(&image);

    uint32_t convFlagsOut = 0;
    TexMetadata mdata;
    HRESULT hr = DirectX_DecodeDDSHeader(pSource, size, flags, mdata, &convFlagsOut);
    if (hr < 0)
        return hr;
    uint32_t convFlags = convFlagsOut;

    size_t offset = sizeof(uint32_t) + 124; // magic + DDS_HEADER
    if (convFlags & 0x10000) // CONV_FLAGS_DX10
        offset += 20;        // DDS_HEADER_DXT10

    const uint32_t* pal8 = 0;
    if (convFlags & 0x8) // CONV_FLAGS_PAL8
    {
        pal8 = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(pSource) + offset);
        offset += (256 * sizeof(uint32_t));
        if (size < offset)
            return 0x80004005; // E_FAIL
    }

    hr = DirectX_ScratchImage_Initialize(&image, mdata);
    if (hr < 0)
        return hr;

    const void* pPixels = reinterpret_cast<const uint8_t*>(pSource) + offset;
    hr = DirectX_CopyImage(pPixels, size - offset, mdata, (flags & 0x1 /* DDS_FLAGS_LEGACY_DWORD */) ? 0x1 : 0,
        convFlags, pal8, image);
    if (hr < 0)
    {
        DirectX_ScratchImage_Release(&image);
        return hr;
    }
    if (metadata)
        memcpy(metadata, &mdata, sizeof(TexMetadata));

    return 0;
}
}   // namespace ns_DirectX_LoadFromDDSMemory

// @f4 0x141d390c0
namespace ns_DirectX_SaveToDDSMemory {
// src: PC_PDB_2019 0x141d390c0
// src: DirectXTex (MIT, Microsoft) DirectXTexDDS.cpp, 2012 release: SaveToDDSMemory

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  int format;
  TEX_DIMENSION dimension;
};

struct Image {
  size_t width;
  size_t height;
  int format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class Blob {
public:
  HRESULT Initialize(size_t size);
  void Release();
  void* GetBufferPointer() const { return _buffer; }
  size_t GetBufferSize() const { return _size; }

private:
  void* _buffer;
  size_t _size;
};

__declspec(noalias) HRESULT _EncodeDDSHeader(const TexMetadata& metadata, DWORD flags, void* pDestination, size_t maxsize, size_t& required);   // Q14: noalias chosen for the bytes

HRESULT SaveToDDSMemory( const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, Blob& blob )
{
    if ( !images || (nimages == 0) )
        return E_INVALIDARG;

    // Determine memory required
    size_t required = 0;
    HRESULT hr = _EncodeDDSHeader( metadata, flags, 0, 0, required );
    if ( FAILED(hr) )
        return hr;

    for( size_t i = 0; i < nimages; ++i )
    {
        required += images[ i ].slicePitch;
        if ( !images[ i ].pixels )
            return E_POINTER;
    }


    blob.Release();

    hr = blob.Initialize( required );
    if ( FAILED(hr) )
        return hr;

    uint8_t* pDestination = reinterpret_cast<uint8_t*>( blob.GetBufferPointer() );

    hr = _EncodeDDSHeader( metadata, flags, pDestination, blob.GetBufferSize(), required );
    if ( FAILED(hr) )
    {
        blob.Release();
        return hr;
    }

    size_t remaining = blob.GetBufferSize() - required;
    pDestination += required;

    if ( !remaining )
    {
        blob.Release();
        return E_FAIL;
    }

    switch( metadata.dimension )
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        {
            size_t index = 0;
            for( size_t item = 0; item < metadata.arraySize; ++item )
            {
                for( size_t level = 0; level < metadata.mipLevels; ++level )
                {
                    if ( index >= nimages )
                    {
                        blob.Release();
                        return E_FAIL;
                    }

                    size_t pixsize = images[ index ].slicePitch;
                    if ( memcpy_s( pDestination, remaining, images[ index ].pixels, pixsize ) )
                    {
                        blob.Release();
                        return E_FAIL;
                    }
                    pDestination += pixsize;
                    remaining -= pixsize;

                    ++index;
                }
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        {
            if ( metadata.arraySize != 1 )
            {
                blob.Release();
                return E_FAIL;
            }

            size_t d = metadata.depth;

            size_t index = 0;
            for( size_t level = 0; level < metadata.mipLevels; ++level )
            {
                for( size_t slice = 0; slice < d; ++slice )
                {
                    if ( index >= nimages )
                    {
                        blob.Release();
                        return E_FAIL;
                    }

                    size_t pixsize = images[ index ].slicePitch;
                    if ( memcpy_s( pDestination, remaining, images[ index ].pixels, pixsize ) )
                    {
                        blob.Release();
                        return E_FAIL;
                    }
                    pDestination += pixsize;
                    remaining -= pixsize;

                    ++index;
                }

                if ( d > 1 )
                    d >>= 1;
            }
        }
        break;

    default:
        blob.Release();
        return E_FAIL;
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_SaveToDDSMemory

// @f4 0x141d393a0
namespace ns_DirectX_SaveToDDSFile_DirectX_Image_u_int64_DirectX_TexMetadata_u_long_wchar_t {
// src: PC_PDB_2019 0x141d393a0
// src: DirectXTex (MIT, Microsoft) DirectXTexDDS.cpp, 2012 release: SaveToDDSFile

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  int format;
  TEX_DIMENSION dimension;
};

struct Image {
  size_t width;
  size_t height;
  int format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct handle_closer {
  void operator()(HANDLE h) {
    if (h)
      CloseHandle(h);
  }
};

typedef std::unique_ptr<void, handle_closer> ScopedHandle;

inline HANDLE safe_handle(HANDLE h) {
  return (h == INVALID_HANDLE_VALUE) ? 0 : h;
}

__declspec(noalias) HRESULT _EncodeDDSHeader(const TexMetadata& metadata, DWORD flags, void* pDestination, size_t maxsize, size_t& required);   // Q14: noalias chosen for the bytes

HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, const wchar_t* szFile) {
  if (!szFile)
    return E_INVALIDARG;

  const size_t MAX_HEADER_SIZE = 4 + 124 + 20;
  uint8_t header[MAX_HEADER_SIZE];
  size_t required;
  HRESULT hr = _EncodeDDSHeader(metadata, flags, header, MAX_HEADER_SIZE, required);
  if (FAILED(hr))
    return hr;

  ScopedHandle hFile(safe_handle(CreateFileW(szFile, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0)));
  if (!hFile) {
    return HRESULT_FROM_WIN32(GetLastError());
  }

  DWORD bytesWritten;
  if (!WriteFile(hFile.get(), header, static_cast<DWORD>(required), &bytesWritten, 0)) {
    return HRESULT_FROM_WIN32(GetLastError());
  }

  if (bytesWritten != required) {
    return E_FAIL;
  }

  switch (metadata.dimension) {
  case TEX_DIMENSION_TEXTURE1D:
  case TEX_DIMENSION_TEXTURE2D: {
    size_t index = 0;
    for (size_t item = 0; item < metadata.arraySize; ++item) {
      for (size_t level = 0; level < metadata.mipLevels; ++level, ++index) {
        if (index >= nimages)
          return E_FAIL;

        if (!images[index].pixels)
          return E_POINTER;

        size_t pixsize = images[index].slicePitch;

        if (!WriteFile(hFile.get(), images[index].pixels, static_cast<DWORD>(pixsize), &bytesWritten, 0)) {
          return HRESULT_FROM_WIN32(GetLastError());
        }

        if (bytesWritten != pixsize) {
          return E_FAIL;
        }
      }
    }
  } break;

  case TEX_DIMENSION_TEXTURE3D: {
    if (metadata.arraySize != 1)
      return E_FAIL;

    size_t d = metadata.depth;

    size_t index = 0;
    for (size_t level = 0; level < metadata.mipLevels; ++level) {
      for (size_t slice = 0; slice < d; ++slice, ++index) {
        if (index >= nimages)
          return E_FAIL;

        if (!images[index].pixels)
          return E_POINTER;

        size_t pixsize = images[index].slicePitch;

        if (!WriteFile(hFile.get(), images[index].pixels, static_cast<DWORD>(pixsize), &bytesWritten, 0)) {
          return HRESULT_FROM_WIN32(GetLastError());
        }

        if (bytesWritten != pixsize) {
          return E_FAIL;
        }
      }

      if (d > 1)
        d >>= 1;
    }
  } break;

  default:
    return E_FAIL;
  }

  return S_OK;
}

}
}   // namespace ns_DirectX_SaveToDDSFile_DirectX_Image_u_int64_DirectX_TexMetadata_u_long_wchar_t

// @f4 0x141d396a0
namespace ns_DirectX_EncodeDDSHeader {
enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R32G32_FLOAT = 16,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R16G16_UNORM = 35,
    DXGI_FORMAT_R32_FLOAT = 41,
    DXGI_FORMAT_R8G8_UNORM = 49,
    DXGI_FORMAT_R16_FLOAT = 54,
    DXGI_FORMAT_R16_UNORM = 56,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_A8_UNORM = 65,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct DDS_PIXELFORMAT {
    uint32_t size;
    uint32_t flags;
    uint32_t fourCC;
    uint32_t RGBBitCount;
    uint32_t RBitMask;
    uint32_t GBitMask;
    uint32_t BBitMask;
    uint32_t ABitMask;
};

struct DDS_HEADER {
    uint32_t size;
    uint32_t flags;
    uint32_t height;
    uint32_t width;
    uint32_t pitchOrLinearSize;
    uint32_t depth;
    uint32_t mipMapCount;
    uint32_t reserved1[11];
    DDS_PIXELFORMAT ddspf;
    uint32_t caps;
    uint32_t caps2;
    uint32_t caps3;
    uint32_t caps4;
    uint32_t reserved2;
};

struct DDS_HEADER_DXT10 {
    DXGI_FORMAT dxgiFormat;
    uint32_t resourceDimension;
    uint32_t miscFlag;
    uint32_t arraySize;
    uint32_t miscFlags2;
};

extern "C" {
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DXT1;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DXT3;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DXT5;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC4_UNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC4_SNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC5_UNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC5_SNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_R8G8_B8G8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_G8R8_G8B8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8R8G8B8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_X8R8G8B8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8B8G8R8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_G16R16;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_R5G6B5;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A1R5G5B5;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_L8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_L16;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8L8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DX10;
}

namespace DirectX {

enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags);

static __forceinline bool IsCompressed(DXGI_FORMAT fmt) {
    return (fmt >= DXGI_FORMAT_BC1_TYPELESS && fmt <= DXGI_FORMAT_BC5_SNORM) ||
           (fmt >= DXGI_FORMAT_BC6H_TYPELESS && fmt <= DXGI_FORMAT_BC7_UNORM_SRGB);
}

// src: PC_PDB_2019 0x141d396a0
long _EncodeDDSHeader(const TexMetadata& metadata, unsigned long flags, void* pDestination, size_t maxsize, size_t& required) {
    if (metadata.arraySize > 1) {
        if ((metadata.arraySize != 6) || (metadata.dimension != TEX_DIMENSION_TEXTURE2D) || !(metadata.miscFlags & 4)) {
            flags |= 0x10000;
        }
    }

    DDS_PIXELFORMAT ddpf = { 0 };
    if (!(flags & 0x10000)) {
        switch (metadata.format) {
            case DXGI_FORMAT_R8G8B8A8_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8B8G8R8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R16G16_UNORM:          memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_G16R16, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R8G8_UNORM:            memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8L8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R16_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_L16, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R8_UNORM:              memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_L8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_A8_UNORM:              memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R8G8_B8G8_UNORM:       memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_R8G8_B8G8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_G8R8_G8B8_UNORM:       memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_G8R8_G8B8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC1_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_DXT1, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC2_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_DXT3, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC3_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_DXT5, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC4_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC4_UNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC4_SNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC4_SNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC5_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC5_UNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC5_SNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC5_SNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B5G6R5_UNORM:          memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_R5G6B5, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B5G5R5A1_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A1R5G5B5, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B8G8R8A8_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8R8G8B8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B8G8R8X8_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_X8R8G8B8, sizeof(DDS_PIXELFORMAT)); break;

            case DXGI_FORMAT_R32G32B32A32_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 116;
                break;
            case DXGI_FORMAT_R16G16B16A16_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 113;
                break;
            case DXGI_FORMAT_R16G16B16A16_UNORM:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 36;
                break;
            case DXGI_FORMAT_R16G16B16A16_SNORM:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 110;
                break;
            case DXGI_FORMAT_R32G32_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 115;
                break;
            case DXGI_FORMAT_R16G16_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 112;
                break;
            case DXGI_FORMAT_R32_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 114;
                break;
            case DXGI_FORMAT_R16_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 111;
                break;
            default:
                break;
        }
    }

    required = sizeof(uint32_t) + sizeof(DDS_HEADER);
    if (ddpf.size == 0) {
        required += sizeof(DDS_HEADER_DXT10);
    }

    if (!pDestination) {
        return 0;
    }

    if (maxsize < required) {
        return static_cast<long>(0x8007007Au);
    }

    *reinterpret_cast<uint32_t*>(pDestination) = 0x20534444u;
    DDS_HEADER* header = reinterpret_cast<DDS_HEADER*>(reinterpret_cast<uint8_t*>(pDestination) + sizeof(uint32_t));
    memset(header, 0, sizeof(DDS_HEADER));
    header->size = sizeof(DDS_HEADER);
    header->flags = 0x1007u;
    header->caps = 0x1000u;

    if (metadata.mipLevels > 0) {
        header->flags |= 0x20000u;
        if (metadata.mipLevels > 0xFFFFFFFFu) {
            return static_cast<long>(0x80070057u);
        }
        header->mipMapCount = static_cast<uint32_t>(metadata.mipLevels);
        if (header->mipMapCount > 1) {
            header->caps |= 0x400008u;
        }
    }

    switch (metadata.dimension) {
        case TEX_DIMENSION_TEXTURE1D:
            if (metadata.height > 0xFFFFFFFFu) {
                return static_cast<long>(0x80070057u);
            }
            header->height = static_cast<uint32_t>(metadata.height);
            header->depth = 1;
            header->width = 1;
            break;

        case TEX_DIMENSION_TEXTURE2D:
            if (metadata.height > 0xFFFFFFFFu || metadata.width > 0xFFFFFFFFu) {
                return static_cast<long>(0x80070057u);
            }
            header->height = static_cast<uint32_t>(metadata.height);
            header->width = static_cast<uint32_t>(metadata.width);
            header->depth = 1;
            if (metadata.miscFlags & 4) {
                header->caps |= 0x8u;
                header->caps2 |= 0xFE00u;
            }
            break;

        case TEX_DIMENSION_TEXTURE3D:
            if (metadata.height > 0xFFFFFFFFu || metadata.width > 0xFFFFFFFFu || metadata.depth > 0xFFFFFFFFu) {
                return static_cast<long>(0x80070057u);
            }
            header->flags |= 0x800000u;
            header->caps2 |= 0x200000u;
            header->height = static_cast<uint32_t>(metadata.height);
            header->width = static_cast<uint32_t>(metadata.width);
            header->depth = static_cast<uint32_t>(metadata.depth);
            break;

        default:
            return static_cast<long>(0x80004005u);
    }

    size_t rowPitch, slicePitch;
    ComputePitch(metadata.format, metadata.width, metadata.height, rowPitch, slicePitch, 0);

    if (slicePitch > 0xFFFFFFFFu || rowPitch > 0xFFFFFFFFu) {
        return static_cast<long>(0x80004005u);
    }

    if (IsCompressed(metadata.format)) {
        header->flags |= 0x80000u;
        header->pitchOrLinearSize = static_cast<uint32_t>(slicePitch);
    } else {
        header->flags |= 0x8u;
        header->pitchOrLinearSize = static_cast<uint32_t>(rowPitch);
    }

    if (ddpf.size == 0) {
        memcpy_s(&header->ddspf, sizeof(header->ddspf), &DirectX_DDSPF_DX10, sizeof(DDS_PIXELFORMAT));

        DDS_HEADER_DXT10* ext = reinterpret_cast<DDS_HEADER_DXT10*>(
            reinterpret_cast<uint8_t*>(header) + sizeof(DDS_HEADER));
        memset(ext, 0, sizeof(DDS_HEADER_DXT10));
        ext->dxgiFormat = metadata.format;
        ext->resourceDimension = metadata.dimension;

        if (metadata.arraySize > 0xFFFFFFFFu) {
            return static_cast<long>(0x80070057u);
        }

        if (metadata.miscFlags & 4) {
            ext->miscFlag |= 4;
            ext->arraySize = static_cast<uint32_t>(metadata.arraySize / 6);
        } else {
            ext->arraySize = static_cast<uint32_t>(metadata.arraySize);
        }
    } else {
        memcpy_s(&header->ddspf, sizeof(header->ddspf), &ddpf, sizeof(ddpf));
    }

    return 0;
}

} // namespace DirectX
}   // namespace ns_DirectX_EncodeDDSHeader

// @f4 0x141d39d00
namespace ns_DirectX_GetDXGIFormat {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetDXGIFormat
// in DirectXTexDDS.cpp: looks a DDS pixel format up in the legacy format table.

struct DDS_PIXELFORMAT
{
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwFourCC;
    uint32_t dwRGBBitCount;
    uint32_t dwRBitMask;
    uint32_t dwGBitMask;
    uint32_t dwBBitMask;
    uint32_t dwABitMask;
};

struct LegacyDDS
{
    int32_t         format;
    uint32_t        convFlags;
    DDS_PIXELFORMAT ddpf;
};

extern const LegacyDDS g_LegacyDDSMap_DirectXTexDDS[44]; // g_LegacyDDSMap

int32_t DirectX_GetDXGIFormat(const DDS_PIXELFORMAT& ddpf, uint32_t flags, uint32_t* convFlags)
{
    const size_t MAP_SIZE = sizeof(g_LegacyDDSMap_DirectXTexDDS) / sizeof(LegacyDDS);
    size_t index = 0;
    for (index = 0; index < MAP_SIZE; ++index)
    {
        const LegacyDDS* entry = &g_LegacyDDSMap_DirectXTexDDS[index];

        if (ddpf.dwFlags & entry->ddpf.dwFlags)
        {
            if (entry->ddpf.dwFlags & 0x4 /* DDS_FOURCC */)
            {
                if (ddpf.dwFourCC == entry->ddpf.dwFourCC)
                    break;
            }
            else if (entry->ddpf.dwFlags & 0x20 /* DDS_PAL8 */)
            {
                if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
                    break;
            }
            else if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
            {
                // RGB, RGBA, ALPHA, LUMINANCE
                if (ddpf.dwRBitMask == entry->ddpf.dwRBitMask
                    && ddpf.dwGBitMask == entry->ddpf.dwGBitMask
                    && ddpf.dwBBitMask == entry->ddpf.dwBBitMask
                    && ddpf.dwABitMask == entry->ddpf.dwABitMask)
                    break;
            }
        }
    }

    if (index >= MAP_SIZE)
        return 0; // DXGI_FORMAT_UNKNOWN

    uint32_t cflags = g_LegacyDDSMap_DirectXTexDDS[index].convFlags;
    int32_t format = g_LegacyDDSMap_DirectXTexDDS[index].format;

    if ((cflags & 0x1 /* CONV_FLAGS_EXPAND */) && (flags & 0x2 /* DDS_FLAGS_NO_LEGACY_EXPANSION */))
        return 0;

    if ((format == 24 /* DXGI_FORMAT_R10G10B10A2_UNORM */) && (flags & 0x4 /* DDS_FLAGS_NO_R10B10G10A2_FIXUP */))
    {
        cflags ^= 0x4; // CONV_FLAGS_SWIZZLE
    }

    if (convFlags)
        *convFlags = cflags;

    return format;
}
}   // namespace ns_DirectX_GetDXGIFormat

// @f4 0x141d39dd0
namespace ns_DirectX_DecodeDDSHeader {
// src: PC_PDB_2019 0x141d39dd0 DirectX::_DecodeDDSHeader (BSGraphics/Win32/DirectXTex/DirectXTexDDS.cpp)
// src: DirectXTex dec2012 DirectXTexDDS.cpp, _DecodeDDSHeader and DDS.h
//      (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_TYPELESS = 92,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93
};

namespace DirectX
{

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

enum TEX_MISC_FLAG
{
    TEX_MISC_TEXTURECUBE = 0x4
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
};

enum DDS_FLAGS
{
    DDS_FLAGS_FORCE_RGB = 0x8,
    DDS_FLAGS_NO_16BPP = 0x10
};

enum CONV_FLAGS
{
    CONV_FLAGS_EXPAND = 0x1,
    CONV_FLAGS_NOALPHA = 0x2,
    CONV_FLAGS_SWIZZLE = 0x4,
    CONV_FLAGS_DX10 = 0x10000
};

const uint32_t DDS_MAGIC = 0x20534444;
const uint32_t DDS_FOURCC = 0x4;
const uint32_t DDS_HEIGHT = 0x2;
const uint32_t DDS_HEADER_FLAGS_VOLUME = 0x800000;
const uint32_t DDS_CUBEMAP = 0x200;
const uint32_t DDS_CUBEMAP_ALLFACES = 0xfe00;
const uint32_t DDS_DX10 = 0x30315844;

enum DDS_RESOURCE_DIMENSION
{
    DDS_DIMENSION_TEXTURE1D = 2,
    DDS_DIMENSION_TEXTURE2D = 3,
    DDS_DIMENSION_TEXTURE3D = 4
};

enum DDS_RESOURCE_MISC_FLAG
{
    DDS_RESOURCE_MISC_TEXTURECUBE = 0x4
};

struct DDS_PIXELFORMAT
{
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwFourCC;
    uint32_t dwRGBBitCount;
    uint32_t dwRBitMask;
    uint32_t dwGBitMask;
    uint32_t dwBBitMask;
    uint32_t dwABitMask;
};

struct DDS_HEADER
{
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwHeight;
    uint32_t dwWidth;
    uint32_t dwPitchOrLinearSize;
    uint32_t dwDepth;
    uint32_t dwMipMapCount;
    uint32_t dwReserved1[11];
    DDS_PIXELFORMAT ddspf;
    uint32_t dwCaps;
    uint32_t dwCaps2;
    uint32_t dwCaps3;
    uint32_t dwCaps4;
    uint32_t dwReserved2;
};

struct DDS_HEADER_DXT10
{
    DXGI_FORMAT dxgiFormat;
    uint32_t resourceDimension;
    uint32_t miscFlag;
    uint32_t arraySize;
    uint32_t reserved;
};

struct LegacyDDS
{
    DXGI_FORMAT format;
    unsigned long convFlags;
    DDS_PIXELFORMAT ddpf;
};

extern const LegacyDDS g_LegacyDDSMap_DirectXTexDDS[44];   // g_LegacyDDSMap

const uint32_t DDS_PAL8 = 0x20;
const uint32_t DDS_FLAGS_NO_LEGACY_EXPANSION = 0x1;
const uint32_t DDS_FLAGS_NO_R10B10G10A2_FIXUP = 0x2;

static DXGI_FORMAT _GetDXGIFormat(const DDS_PIXELFORMAT& ddpf, unsigned long flags, unsigned long* convFlags)
{
    const size_t MAP_SIZE = sizeof(g_LegacyDDSMap_DirectXTexDDS) / sizeof(LegacyDDS);
    size_t index = 0;
    for (index = 0; index < MAP_SIZE; ++index)
    {
        const LegacyDDS* entry = &g_LegacyDDSMap_DirectXTexDDS[index];

        if (ddpf.dwFlags & entry->ddpf.dwFlags)
        {
            if (entry->ddpf.dwFlags & DDS_FOURCC)
            {
                if (ddpf.dwFourCC == entry->ddpf.dwFourCC)
                    break;
            }
            else if (entry->ddpf.dwFlags & DDS_PAL8)
            {
                if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
                    break;
            }
            else if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
            {
                if (ddpf.dwRBitMask == entry->ddpf.dwRBitMask
                    && ddpf.dwGBitMask == entry->ddpf.dwGBitMask
                    && ddpf.dwBBitMask == entry->ddpf.dwBBitMask
                    && ddpf.dwABitMask == entry->ddpf.dwABitMask)
                    break;
            }
        }
    }

    if (index >= MAP_SIZE)
        return DXGI_FORMAT_UNKNOWN;

    unsigned long cflags = g_LegacyDDSMap_DirectXTexDDS[index].convFlags;
    DXGI_FORMAT format = g_LegacyDDSMap_DirectXTexDDS[index].format;

    if ((cflags & CONV_FLAGS_EXPAND) && (flags & DDS_FLAGS_NO_LEGACY_EXPANSION))
        return DXGI_FORMAT_UNKNOWN;

    if ((format == 24) && (flags & DDS_FLAGS_NO_R10B10G10A2_FIXUP))
    {
        cflags ^= CONV_FLAGS_SWIZZLE;
    }

    if (convFlags)
        *convFlags = cflags;

    return format;
}

long _DecodeDDSHeader(const void* pSource, size_t size, unsigned long flags, TexMetadata& metadata,
                      unsigned long* convFlags)
{
    if (!pSource)
        return static_cast<long>(0x80070057);

    memset(&metadata, 0, sizeof(TexMetadata));

    if (size < (sizeof(DDS_HEADER) + sizeof(uint32_t)))
    {
        return static_cast<long>(0x8007000d);
    }

    uint32_t dwMagicNumber = *reinterpret_cast<const uint32_t*>(pSource);
    if (dwMagicNumber != DDS_MAGIC)
    {
        return static_cast<long>(0x80004005);
    }

    const DDS_HEADER* pHeader = reinterpret_cast<const DDS_HEADER*>((const uint8_t*)pSource + sizeof(uint32_t));

    if (pHeader->dwSize != sizeof(DDS_HEADER)
        || pHeader->ddspf.dwSize != sizeof(DDS_PIXELFORMAT))
    {
        return static_cast<long>(0x80004005);
    }

    metadata.mipLevels = pHeader->dwMipMapCount;
    if (metadata.mipLevels == 0)
        metadata.mipLevels = 1;

    if ((pHeader->ddspf.dwFlags & DDS_FOURCC)
        && (DDS_DX10 == pHeader->ddspf.dwFourCC))
    {
        if (size < (sizeof(DDS_HEADER) + sizeof(uint32_t) + sizeof(DDS_HEADER_DXT10)))
        {
            return static_cast<long>(0x80004005);
        }

        const DDS_HEADER_DXT10* d3d10ext = reinterpret_cast<const DDS_HEADER_DXT10*>((const uint8_t*)pSource + sizeof(uint32_t) + sizeof(DDS_HEADER));
        if (convFlags)
            *convFlags |= CONV_FLAGS_DX10;

        metadata.arraySize = d3d10ext->arraySize;
        if (metadata.arraySize == 0)
        {
            return static_cast<long>(0x8007000d);
        }

        metadata.format = d3d10ext->dxgiFormat;

        switch (d3d10ext->resourceDimension)
        {
        case DDS_DIMENSION_TEXTURE1D:
            if ((pHeader->dwFlags & DDS_HEIGHT) && pHeader->dwHeight != 1)
            {
                return static_cast<long>(0x8007000d);
            }

            metadata.width = pHeader->dwWidth;
            metadata.height = 1;
            metadata.depth = 1;
            metadata.dimension = TEX_DIMENSION_TEXTURE1D;
            break;

        case DDS_DIMENSION_TEXTURE2D:
            if (d3d10ext->miscFlag & DDS_RESOURCE_MISC_TEXTURECUBE)
            {
                metadata.miscFlags |= TEX_MISC_TEXTURECUBE;
                metadata.arraySize *= 6;
            }

            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = 1;
            metadata.dimension = TEX_DIMENSION_TEXTURE2D;
            break;

        case DDS_DIMENSION_TEXTURE3D:
            if (!(pHeader->dwFlags & DDS_HEADER_FLAGS_VOLUME))
            {
                return static_cast<long>(0x8007000d);
            }

            if (metadata.arraySize > 1)
                return static_cast<long>(0x80070032);

            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = pHeader->dwDepth;
            metadata.dimension = TEX_DIMENSION_TEXTURE3D;
            break;

        default:
            return static_cast<long>(0x8007000d);
        }
    }
    else
    {
        metadata.arraySize = 1;

        if (pHeader->dwFlags & DDS_HEADER_FLAGS_VOLUME)
        {
            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = pHeader->dwDepth;
            metadata.dimension = TEX_DIMENSION_TEXTURE3D;
        }
        else
        {
            if (pHeader->dwCaps2 & DDS_CUBEMAP)
            {
                if ((pHeader->dwCaps2 & DDS_CUBEMAP_ALLFACES) != DDS_CUBEMAP_ALLFACES)
                    return static_cast<long>(0x80070032);

                metadata.arraySize = 6;
                metadata.miscFlags |= TEX_MISC_TEXTURECUBE;
            }

            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = 1;
            metadata.dimension = TEX_DIMENSION_TEXTURE2D;
        }

        metadata.format = _GetDXGIFormat(pHeader->ddspf, flags, convFlags);

        if (metadata.format == DXGI_FORMAT_UNKNOWN)
            return static_cast<long>(0x80070032);
    }

    if (flags & DDS_FLAGS_FORCE_RGB)
    {
        switch (metadata.format)
        {
        case DXGI_FORMAT_B8G8R8A8_UNORM:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE;
            break;

        case DXGI_FORMAT_B8G8R8X8_UNORM:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE | CONV_FLAGS_NOALPHA;
            break;

        case DXGI_FORMAT_B8G8R8A8_TYPELESS:
            metadata.format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE;
            break;

        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE;
            break;

        case DXGI_FORMAT_B8G8R8X8_TYPELESS:
            metadata.format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE | CONV_FLAGS_NOALPHA;
            break;

        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE | CONV_FLAGS_NOALPHA;
            break;
        }
    }

    if (flags & DDS_FLAGS_NO_16BPP)
    {
        switch (metadata.format)
        {
        case DXGI_FORMAT_B5G6R5_UNORM:
        case DXGI_FORMAT_B5G5R5A1_UNORM:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM;
            if (convFlags)
            {
                *convFlags |= CONV_FLAGS_EXPAND;
                if (metadata.format == DXGI_FORMAT_B5G6R5_UNORM)
                    *convFlags |= CONV_FLAGS_NOALPHA;
            }
        }
    }

    return 0;
}

}
}   // namespace ns_DirectX_DecodeDDSHeader

// @f4 0x141d3b0a0
namespace ns_std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_Delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_Delete

// @f4 0x141d3b0e0
namespace ns_std_unique_ptr_DirectX_Image_0_std_default_delete_DirectX_Image_0_Delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_DirectX_Image_0_std_default_delete_DirectX_Image_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_DirectX_Image_0_std_default_delete_DirectX_Image_0_Delete

// @f4 0x141d3b1a0
namespace ns_std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Buffer
{
    void std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset(void* newData);

    void* data;
};

void Buffer::std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset(void* newData)
{
    void* old = data;
    if (newData != old)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        data = newData;
    }
}
}   // namespace ns_std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset
