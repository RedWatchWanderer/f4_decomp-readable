// Functions of bsgraphics/win32/directxtex/DirectXTexImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <dxgiformat.h>

// @f4 0x141d3ed90
namespace ns_DirectX_ScratchImage_Initialize {
// src: PC_PDB_2019 0x141d3ed90
// src: DirectXTex (MIT, Microsoft) DirectXTexImage.cpp, 2012 release: ScratchImage::Initialize

void* ourMemalign(unsigned int auiAlignment, size_t asSize);

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

enum TEX_MISC_FLAG { TEX_MISC_TEXTURECUBE = 0x4 };
enum CP_FLAGS { CP_FLAGS_NONE = 0x0 };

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

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class ScratchImage {
public:
  HRESULT Initialize(const TexMetadata& mdata);
  void Release();

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

inline bool IsVideo( DXGI_FORMAT fmt ) { return false; }
inline bool IsValid( DXGI_FORMAT fmt )
{
    return ( static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99 );
}

bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);
bool _CalculateMipLevels3D(size_t width, size_t height, size_t depth, size_t& mipLevels);
__declspec(noalias) void _DetermineImageArray(const TexMetadata& metadata, DWORD cpFlags, size_t& nImages, size_t& pixelSize);   // Q14: noalias chosen for the bytes
bool _SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, DWORD cpFlags, Image* images, size_t nImages);

HRESULT ScratchImage::Initialize( const TexMetadata& mdata )
{
    if ( !IsValid(mdata.format) || IsVideo(mdata.format) )
        return E_INVALIDARG;

    size_t mipLevels = mdata.mipLevels;

    switch( mdata.dimension )
    {
    case TEX_DIMENSION_TEXTURE1D:
        if ( !mdata.width || mdata.height != 1 || mdata.depth != 1 || !mdata.arraySize )
            return E_INVALIDARG;

        if ( !_CalculateMipLevels(mdata.width,1,mipLevels) )
            return E_INVALIDARG;
        break;

    case TEX_DIMENSION_TEXTURE2D:
        if ( !mdata.width || !mdata.height || mdata.depth != 1 || !mdata.arraySize )
            return E_INVALIDARG;

        if ( mdata.miscFlags & TEX_MISC_TEXTURECUBE )
        {
            if ( (mdata.arraySize % 6) != 0 )
                return E_INVALIDARG;
        }

        if ( !_CalculateMipLevels(mdata.width,mdata.height,mipLevels) )
            return E_INVALIDARG;
        break;

    case TEX_DIMENSION_TEXTURE3D:
        if ( !mdata.width || !mdata.height || !mdata.depth || mdata.arraySize != 1 )
            return E_INVALIDARG;

        if ( !_CalculateMipLevels3D(mdata.width,mdata.height,mdata.depth,mipLevels) )
            return E_INVALIDARG;
        break;

    default:
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    Release();

    _metadata.width = mdata.width;
    _metadata.height = mdata.height;
    _metadata.depth = mdata.depth;
    _metadata.arraySize = mdata.arraySize;
    _metadata.mipLevels = mipLevels;
    _metadata.miscFlags = mdata.miscFlags & TEX_MISC_TEXTURECUBE;
    _metadata.format = mdata.format;
    _metadata.dimension = mdata.dimension;

    size_t pixelSize, nimages;
    _DetermineImageArray( _metadata, CP_FLAGS_NONE, nimages, pixelSize );

    _image = new Image[ nimages ];
    if ( !_image )
        return E_OUTOFMEMORY;

    _nimages = nimages;
    memset( _image, 0, sizeof(Image) * nimages );

    _memory = reinterpret_cast<uint8_t*>( ourMemalign( 16, pixelSize ) );
    if ( !_memory )
    {
        Release();
        return E_OUTOFMEMORY;
    }
    _size = pixelSize;
    if ( !_SetupImageArray( _memory, pixelSize, _metadata, CP_FLAGS_NONE, _image, nimages ) )
    {
        Release();
        return E_FAIL;
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_ScratchImage_Initialize
