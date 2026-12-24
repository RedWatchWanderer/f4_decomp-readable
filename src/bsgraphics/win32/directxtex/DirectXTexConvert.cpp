// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>
#include "MemoryManager.h"
#include <intrin.h>
#include <memory>
#include <emmintrin.h>

// @f4 0x141d44370
namespace ns_DirectX_ConvertToR32G32B32A32 {
extern "C" int DirectX_ScratchImage_Initialize2D(void* self, uint32_t a, void* b, void* c, uint64_t d, uint64_t e);
extern "C" void* DirectX_ScratchImage_GetImage(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void DirectX_ScratchImage_Release(void* self);
extern "C" bool DirectX_LoadScanline(void* a, void* b, void* c, void* d, uint32_t e);

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint8_t unk20[8];
    void* unk28;
};

struct Src {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    void* unk28;
};

extern "C" int DirectX_ConvertToR32G32B32A32(Cls* self, void* arg)
{
    if (self->unk28 == nullptr) {
        return static_cast<int>(0x80004003);
    }
    int r = DirectX_ScratchImage_Initialize2D(arg, 2, self->unk00, reinterpret_cast<void*>(self->unk08), 1, 1);
    if (r < 0) {
        return r;
    }
    Src* src = static_cast<Src*>(DirectX_ScratchImage_GetImage(arg, 0, 0, 0));
    if (src == nullptr) {
        DirectX_ScratchImage_Release(arg);
        return static_cast<int>(0x80004003);
    }
    void* rsi = src->unk28;
    if (rsi == nullptr) {
        DirectX_ScratchImage_Release(arg);
        return static_cast<int>(0x80004003);
    }
    uint8_t* rbp = static_cast<uint8_t*>(self->unk28);
    uint64_t i = 0;
    if (self->unk08 > i) {
        do {
            if (!DirectX_LoadScanline(rsi, self->unk00, rbp, reinterpret_cast<void*>(self->unk18), self->unk10)) {
                DirectX_ScratchImage_Release(arg);
                return static_cast<int>(0x80004005);
            }
            rbp += self->unk18;
            rsi = static_cast<uint8_t*>(rsi) + src->unk18;
            ++i;
        } while (i < self->unk08);
    }
    return 0;
}
}   // namespace ns_DirectX_ConvertToR32G32B32A32

// @f4 0x141d444b0
namespace ns_DirectX_ConvertFromR32G32B32A32_DirectX_Image_DirectX_Image {
// src: PC_PDB_2019 0x141d444b0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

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

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

long _ConvertFromR32G32B32A32(const Image& srcImage, const Image& destImage)
{
    if (!srcImage.pixels || !destImage.pixels)
        return static_cast<long>(0x80004003);

    if (srcImage.width != destImage.width || srcImage.height != destImage.height)
        return static_cast<long>(0x80004005);

    const uint8_t* pSrc = srcImage.pixels;
    uint8_t* pDest = destImage.pixels;

    for (size_t h = 0; h < srcImage.height; ++h)
    {
        if (!_StoreScanline(pDest, destImage.rowPitch, destImage.format, reinterpret_cast<const __m128*>(pSrc), srcImage.width))
            return static_cast<long>(0x80004005);

        pSrc += srcImage.rowPitch;
        pDest += destImage.rowPitch;
    }

    return 0;
}

}
}   // namespace ns_DirectX_ConvertFromR32G32B32A32_DirectX_Image_DirectX_Image

// @f4 0x141d44570
namespace ns_DirectX_ConvertFromR32G32B32A32_DirectX_Image_DXGI_FORMAT_DirectX_ScratchImage {
// src: PC_PDB_2019 0x141d44570
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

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

class ScratchImage
{
public:
    long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
};

long _ConvertFromR32G32B32A32(const Image& srcImage, const Image& destImage);

long _ConvertFromR32G32B32A32(const Image& srcImage, DXGI_FORMAT format, ScratchImage& image)
{
    if (!srcImage.pixels)
        return static_cast<long>(0x80004003);

    long hr = image.Initialize2D(format, srcImage.width, srcImage.height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = image.GetImage(0, 0, 0);
    if (!img)
    {
        image.Release();
        return static_cast<long>(0x80004003);
    }

    hr = _ConvertFromR32G32B32A32(srcImage, *img);
    if (hr < 0)
    {
        image.Release();
        return hr;
    }

    return 0;
}

}
}   // namespace ns_DirectX_ConvertFromR32G32B32A32_DirectX_Image_DXGI_FORMAT_DirectX_ScratchImage

// @f4 0x141d44620
namespace ns_DirectX_ConvertFromR32G32B32A32_DirectXTexConvert {
// src: PC_PDB_2019 0x141d44620
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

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
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    uint32_t dimension;
};

class ScratchImage
{
public:
    long Initialize(const TexMetadata& mdata);
    void Release();
    size_t GetImageCount() const { return m_nimages; }
    const Image* GetImages() const { return m_image; }

private:
    size_t m_nimages;
    size_t m_size;
    TexMetadata m_metadata;
    Image* m_image;
    uint8_t* m_memory;
};

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata, DXGI_FORMAT format, ScratchImage& result)
{
    if (!srcImages)
        return static_cast<long>(0x80004003);

    result.Release();

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    long hr = result.Initialize(mdata2);
    if (hr < 0)
        return hr;

    if (nimages != result.GetImageCount())
    {
        result.Release();
        return static_cast<long>(0x80004005);
    }

    const Image* dest = result.GetImages();
    if (!dest)
    {
        result.Release();
        return static_cast<long>(0x80004003);
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = srcImages[index];
        const Image& dst = dest[index];

        if (src.width != dst.width || src.height != dst.height)
        {
            result.Release();
            return static_cast<long>(0x80004005);
        }

        const uint8_t* pSrc = src.pixels;
        uint8_t* pDest = dst.pixels;
        if (!pSrc || !pDest)
        {
            result.Release();
            return static_cast<long>(0x80004003);
        }

        for (size_t h = 0; h < src.height; ++h)
        {
            if (!_StoreScanline(pDest, dst.rowPitch, format, reinterpret_cast<const __m128*>(pSrc), src.width))
            {
                result.Release();
                return static_cast<long>(0x80004005);
            }

            pSrc += src.rowPitch;
            pDest += dst.rowPitch;
        }
    }

    return 0;
}

}
}   // namespace ns_DirectX_ConvertFromR32G32B32A32_DirectXTexConvert

// @f4 0x141d44d50
namespace ns_DirectX_TableDecodeGamma22 {
// Scale applied to the squared component before the table lookup.
extern float real_437e0000;
// Lookup table of 256 values, linearly interpolated.
extern float g_fDecodeGamma22_DirectXTexConvert[];

// Maps each of the four components through the lookup table, indexed by the scaled square of
// the component and linearly interpolated between neighbouring entries.
__m128 DirectX_TableDecodeGamma22(const float* color)
{
    float result[4];
    _mm_storeu_ps(result, _mm_loadu_ps(color));
    for (int i = 0; i < 4; ++i) {
        float x = result[i] * result[i] * real_437e0000;
        uint32_t index = static_cast<uint32_t>(x);
        index = std::min(index, 254u);
        float frac = x - static_cast<float>(index);
        result[i] = (g_fDecodeGamma22_DirectXTexConvert[index + 1] - g_fDecodeGamma22_DirectXTexConvert[index]) * frac + g_fDecodeGamma22_DirectXTexConvert[index];
    }
    return _mm_loadu_ps(result);
}
}   // namespace ns_DirectX_TableDecodeGamma22

// @f4 0x141d44ef0
namespace ns_DirectX_ConvertCompare {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


int DirectX_ConvertCompare(void* apArg1, Object* apArg2, Object2* apArg3)
{
    if (apArg2->m0 == apArg3->m0)
    {
        return 0;
    }
    return (apArg2->m0 < apArg3->m0 ? -1 : 1);
}
}   // namespace ns_DirectX_ConvertCompare

// @f4 0x141d44f20
namespace ns_DirectX_ConvertUsingWIC {
// src: PC_PDB_2019 0x141d44f20 DirectX::_ConvertUsingWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long DirectX_ConvertUsingWIC(const DirectX::Image& srcImage, const GUID& pfGUID, const GUID& targetGUID,
                   unsigned long filter, float threshold, const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(pfGUID, targetGUID, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)srcImage.width, (unsigned int)srcImage.height, pfGUID,
                                    (unsigned int)srcImage.rowPitch, (unsigned int)srcImage.slicePitch,
                                    srcImage.pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), targetGUID, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)destImage.rowPitch, (unsigned int)destImage.slicePitch, destImage.pixels);
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_ConvertUsingWIC

// @f4 0x141d450e0
namespace ns_DirectX_ConvertFromWIC {
// src: PC_PDB_2019 0x141d450e0 DirectX::_ConvertFromWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long DirectX_ConvertFromWIC(const DirectX::Image& srcImage, const GUID& pfGUID, unsigned long filter, float threshold,
                   const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(pfGUID, GUID_WICPixelFormat128bppRGBAFloat_2, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  DirectX::ScratchImage temp;
  hr = temp.Initialize2D(DXGI_FORMAT_R32G32B32A32_FLOAT, srcImage.width, srcImage.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* timg = temp.GetImage(0, 0, 0);
  if (!timg) return (long)0x80004003;

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)srcImage.width, (unsigned int)srcImage.height, pfGUID,
                                    (unsigned int)srcImage.rowPitch, (unsigned int)srcImage.slicePitch,
                                    srcImage.pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), GUID_WICPixelFormat128bppRGBAFloat_2, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)timg->rowPitch, (unsigned int)timg->slicePitch, timg->pixels);
  if (hr < 0) return hr;

  uint8_t* pSrc = timg->pixels;
  uint8_t* pDest = destImage.pixels;
  if (!pSrc || !pDest) return (long)0x80004003;

  for (size_t h = 0; h < srcImage.height; ++h) {
    DirectX::_ConvertScanline((DirectX::XMVECTOR*)pSrc, srcImage.width, destImage.format,
                              DXGI_FORMAT_R32G32B32A32_FLOAT, filter);
    if (!DirectX::_StoreScanline(pDest, destImage.rowPitch, destImage.format, (const DirectX::XMVECTOR*)pSrc,
                                 srcImage.width))
      return (long)0x80004005;
    pSrc += timg->rowPitch;
    pDest += destImage.rowPitch;
  }
  return 0;
}
}   // namespace ns_DirectX_ConvertFromWIC

// @f4 0x141d453b0
namespace ns_DirectX_ConvertToWIC {
// src: PC_PDB_2019 0x141d453b0 DirectX::_ConvertToWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long DirectX_ConvertToWIC(const DirectX::Image& srcImage, const GUID& targetGUID, unsigned long filter, float threshold,
                   const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(GUID_WICPixelFormat128bppRGBAFloat_2, targetGUID, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  DirectX::ScratchImage temp;
  hr = temp.Initialize2D(DXGI_FORMAT_R32G32B32A32_FLOAT, srcImage.width, srcImage.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* timg = temp.GetImage(0, 0, 0);
  if (!timg) return (long)0x80004003;

  const uint8_t* pSrc = srcImage.pixels;
  if (!pSrc) return (long)0x80004003;

  uint8_t* pDest = timg->pixels;
  if (!pDest) return (long)0x80004003;

  for (size_t h = 0; h < srcImage.height; ++h) {
    if (!DirectX::_LoadScanline((DirectX::XMVECTOR*)pDest, srcImage.width, pSrc, srcImage.rowPitch, srcImage.format))
      return (long)0x80004005;
    DirectX::_ConvertScanline((DirectX::XMVECTOR*)pDest, srcImage.width, DXGI_FORMAT_R32G32B32A32_FLOAT,
                              srcImage.format, filter);
    pSrc += srcImage.rowPitch;
    pDest += timg->rowPitch;
  }

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)timg->width, (unsigned int)timg->height, GUID_WICPixelFormat128bppRGBAFloat_2,
                                    (unsigned int)timg->rowPitch, (unsigned int)timg->slicePitch,
                                    timg->pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), targetGUID, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)destImage.rowPitch, (unsigned int)destImage.slicePitch, destImage.pixels);
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_ConvertToWIC

// @f4 0x141d45680
namespace ns_DirectX_Convert_DirectXTexConvert {
typedef long HRESULT;
typedef unsigned long DWORD;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

struct aligned_deleter
{
    void operator()(void* p) throw() { MemoryManager::Instance().Deallocate(p, true); }
};

namespace DirectX
{
typedef __m128 XMVECTOR;

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

typedef std::unique_ptr<XMVECTOR, aligned_deleter> ScopedAlignedArrayXMVECTOR;

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format) throw();
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count) throw();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, DWORD flags) throw();

// src: PC_PDB_2019 0x141d45680
HRESULT _Convert(const Image& srcImage, DWORD filter, const Image& destImage) throw()
{
    const size_t scanlineSize = sizeof(XMVECTOR) * srcImage.width;
    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::Instance().Allocate(scanlineSize, 16, true)));
    if (!scanline)
        return static_cast<HRESULT>(0x8007000eL);

    const uint8_t* pSrc = srcImage.pixels;
    uint8_t* pDest = destImage.pixels;
    if (!pSrc || !pDest)
        return static_cast<HRESULT>(0x80004003L);

    for (size_t h = 0; h < srcImage.height; ++h)
    {
        if (!_LoadScanline(scanline.get(), srcImage.width, pSrc, srcImage.rowPitch, srcImage.format))
            return static_cast<HRESULT>(0x80004005L);

        _ConvertScanline(scanline.get(), srcImage.width, destImage.format, srcImage.format, filter);

        if (!_StoreScanline(pDest, destImage.rowPitch, destImage.format, scanline.get(), srcImage.width))
            return static_cast<HRESULT>(0x80004005L);

        pSrc += srcImage.rowPitch;
        pDest += destImage.rowPitch;
    }

    return 0;
}
}
}   // namespace ns_DirectX_Convert_DirectXTexConvert

// @f4 0x141d458d0
namespace ns_std_unique_ptr_m128_aligned_deleter_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint8_t* heap, uint32_t* state);
void MemoryManager_Deallocate(uint8_t* heap, void* block, bool flag);

void std_unique_ptr_m128_aligned_deleter_dtor(void** blockHolder) {
    void* block = *blockHolder;
    if (block == nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_std_unique_ptr_m128_aligned_deleter_dtor

// @f4 0x141d45930
namespace ns_aligned_deleter_operator_call {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void aligned_deleter_operator_call(void*, void* object)
{
    if (object != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
}
}   // namespace ns_aligned_deleter_operator_call

// @f4 0x141d45980
namespace ns_DirectX_IsTypeless {
// src: DirectXTex (MIT License, Microsoft Corporation), IsTypeless in
// DirectXTex.inl: true for the DXGI formats without a fixed number type.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

bool DirectX_IsTypeless(DXGI_FORMAT fmt)
{
    switch (static_cast<int>(fmt))
    {
    case 1:  // R32G32B32A32_TYPELESS
    case 5:  // R32G32B32_TYPELESS
    case 9:  // R16G16B16A16_TYPELESS
    case 15: // R32G32_TYPELESS
    case 19: // R32G8X24_TYPELESS
    case 21: // R32_FLOAT_X8X24_TYPELESS
    case 22: // X32_TYPELESS_G8X24_UINT
    case 23: // R10G10B10A2_TYPELESS
    case 27: // R8G8B8A8_TYPELESS
    case 33: // R16G16_TYPELESS
    case 39: // R32_TYPELESS
    case 44: // R24G8_TYPELESS
    case 46: // R24_UNORM_X8_TYPELESS
    case 47: // X24_TYPELESS_G8_UINT
    case 48: // R8G8_TYPELESS
    case 53: // R16_TYPELESS
    case 60: // R8_TYPELESS
    case 70: // BC1_TYPELESS
    case 73: // BC2_TYPELESS
    case 76: // BC3_TYPELESS
    case 79: // BC4_TYPELESS
    case 82: // BC5_TYPELESS
    case 90: // B8G8R8A8_TYPELESS
    case 92: // B8G8R8X8_TYPELESS
    case 94: // BC6H_TYPELESS
    case 97: // BC7_TYPELESS
        return true;

    default:
        return false;
    }
}
}   // namespace ns_DirectX_IsTypeless

// @f4 0x141d45a20
namespace ns_DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute {
extern "C" {
    extern __m128 DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask;
}

extern "C" __m128 DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute(__m128 a1, __m128 a2)
{
    __m128 mask = DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask;
    __m128 v0 = _mm_load_ps(reinterpret_cast<float*>(&a2));
    __m128 v1 = _mm_load_ps(reinterpret_cast<float*>(&a1));
    __m128 v2 = _mm_shuffle_ps(v0, v0, 0xC6);
    __m128 v3 = _mm_shuffle_ps(v1, v1, 0xC6);
    __m128 v4 = _mm_and_ps(v2, mask);
    __m128 v5 = _mm_andnot_ps(mask, v3);
    __m128 res = _mm_or_ps(v5, v4);
    return res;
}
}   // namespace ns_DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute

// @f4 0x141d45a50
namespace ns_DirectX_XMConvertVectorFloatToInt {
// src: PC_PDB_2019 0x141d45a50
// src: Windows SDK 8.0 DirectXMathConvert.inl (DirectXMath 3.03); DirectXTex jan2013 DirectXTexConvert.cpp

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };

    inline operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 DirectX_g_XMMaxInt;
extern const XMVECTORF32 DirectX_g_XMAbsMask;

XMVECTOR XMConvertVectorFloatToInt(FXMVECTOR VFloat, uint32_t MulExponent)
{
    XMVECTOR vResult = _mm_set_ps1((float)(1U << MulExponent));
    vResult = _mm_mul_ps(vResult, VFloat);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult, DirectX_g_XMMaxInt);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResult = _mm_and_ps(vOverflow, DirectX_g_XMAbsMask);
    vOverflow = _mm_andnot_ps(vOverflow, _mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow, vResult);
    return vOverflow;
}

}
}   // namespace ns_DirectX_XMConvertVectorFloatToInt

// @f4 0x141d45a90
namespace ns_DirectX_XMConvertVectorFloatToUInt {
// src: PC_PDB_2019 0x141d45a90
// src: Windows SDK 8.0 DirectXMathConvert.inl (DirectXMath 3.03); DirectXTex jan2013 DirectXTexConvert.cpp

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };

    inline operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 DirectX_g_XMZero;
extern const XMVECTORF32 DirectX_g_XMMaxUInt;
extern const XMVECTORF32 DirectX_g_XMUnsignedFix;
extern const XMVECTORF32 DirectX_g_XMNegativeZero;

XMVECTOR XMConvertVectorFloatToUInt(FXMVECTOR VFloat, uint32_t MulExponent)
{
    XMVECTOR vResult = _mm_set_ps1(static_cast<float>(1U << MulExponent));
    vResult = _mm_mul_ps(vResult, VFloat);
    vResult = _mm_max_ps(vResult, DirectX_g_XMZero);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult, DirectX_g_XMMaxUInt);
    XMVECTOR vValue = DirectX_g_XMUnsignedFix;
    XMVECTOR vMask = _mm_cmpge_ps(vResult, vValue);
    vValue = _mm_and_ps(vValue, vMask);
    vResult = _mm_sub_ps(vResult, vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask, DirectX_g_XMNegativeZero);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti), vMask);
    vResult = _mm_or_ps(vResult, vOverflow);
    return vResult;
}

}
}   // namespace ns_DirectX_XMConvertVectorFloatToUInt

// @f4 0x141d45af0
namespace ns_DirectX_XMConvertVectorIntToFloat {
// Reasoned: four fixed-point integers to floats, scaled by 2^-shift (the scale built from its float bits).
__m128 DirectX_XMConvertVectorIntToFloat(const __m128i& value, int32_t shift)
{
    __m128 scale = _mm_castsi128_ps(_mm_set1_epi32(0x3F800000 - (shift << 23)));
    return _mm_mul_ps(scale, _mm_cvtepi32_ps(value));
}
}   // namespace ns_DirectX_XMConvertVectorIntToFloat

// @f4 0x141d45b10
namespace ns_DirectX_PackedVector_XMLoadByte2 {
struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

__m128 DirectX_PackedVector_XMLoadByte2(const int8_t* p)
{
    Vec4 v;
    v.z = 0.0f;
    v.w = 0.0f;
    v.x = (float)p[0];
    v.y = (float)p[1];
    return _mm_load_ps(&v.x);
}
}   // namespace ns_DirectX_PackedVector_XMLoadByte2

// @f4 0x141d45b80
namespace ns_DirectX_PackedVector_XMLoadByteN2 {
extern "C" float real_3c010204;

extern "C" __m128 DirectX_PackedVector_XMLoadByteN2(const uint8_t* self)
{
    __declspec(align(16)) float buf[4];
    if (self[0] == 0x80) {
        buf[0] = -1.0f;
    } else {
        buf[0] = static_cast<float>(static_cast<int8_t>(self[0])) * real_3c010204;
    }
    if (self[1] == 0x80) {
        buf[1] = -1.0f;
    } else {
        buf[1] = static_cast<float>(static_cast<int8_t>(self[1])) * real_3c010204;
    }
    buf[2] = 0.0f;
    buf[3] = 0.0f;
    return _mm_load_ps(buf);
}
}   // namespace ns_DirectX_PackedVector_XMLoadByteN2

// @f4 0x141d45c40
namespace ns_DirectX_PackedVector_XMLoadFloat3PK {
// src: PC_PDB_2019 0x141d45c40
// src: DirectXMath mar2013 DirectXPackedVector.inl

namespace DirectX
{

typedef __m128 XMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };
};

extern const XMVECTORF32 DirectX_g_XMMask3;

struct XMFLOAT3PK
{
    uint32_t xm : 6;
    uint32_t xe : 5;
    uint32_t ym : 6;
    uint32_t ye : 5;
    uint32_t zm : 5;
    uint32_t ze : 5;
};

namespace PackedVector
{

XMVECTOR XMLoadFloat3PK(const XMFLOAT3PK* pSource)
{
    __declspec(align(16)) uint32_t Result[4];
    uint32_t Mantissa;
    uint32_t Exponent;

    Mantissa = pSource->xm;

    if (pSource->xe == 0x1f)
    {
        Result[0] = 0x7f800000 | (pSource->xm << 17);
    }
    else
    {
        if (pSource->xe != 0)
        {
            Exponent = pSource->xe;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x40) == 0);

            Mantissa &= 0x3F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[0] = ((Exponent + 112) << 23) | (Mantissa << 17);
    }

    Mantissa = pSource->ym;

    if (pSource->ye == 0x1f)
    {
        Result[1] = 0x7f800000 | (pSource->ym << 17);
    }
    else
    {
        if (pSource->ye != 0)
        {
            Exponent = pSource->ye;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x40) == 0);

            Mantissa &= 0x3F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[1] = ((Exponent + 112) << 23) | (Mantissa << 17);
    }

    Mantissa = pSource->zm;

    if (pSource->ze == 0x1f)
    {
        Result[2] = 0x7f800000 | (pSource->zm << 17);
    }
    else
    {
        if (pSource->ze != 0)
        {
            Exponent = pSource->ze;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x20) == 0);

            Mantissa &= 0x1F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[2] = ((Exponent + 112) << 23) | (Mantissa << 18);
    }

    XMVECTOR V = _mm_load_ps(reinterpret_cast<const float*>(Result));
    return _mm_and_ps(V, DirectX_g_XMMask3.v);
}

}

}
}   // namespace ns_DirectX_PackedVector_XMLoadFloat3PK

// @f4 0x141d45d70
namespace ns_DirectX_PackedVector_XMLoadFloat3SE {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

extern const XMVECTOR DirectX_g_XMMask3;   // g_XMMask3

inline XMVECTOR XMLoadFloat3A(const XMFLOAT3A* pSource)
{
    __m128 V = _mm_load_ps(&pSource->x);
    return _mm_and_ps(V, DirectX_g_XMMask3);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3SE
{
    union
    {
        struct
        {
            uint32_t xm : 9;
            uint32_t ym : 9;
            uint32_t zm : 9;
            uint32_t e : 5;
        };
        uint32_t v;
    };
};

XMVECTOR XMLoadFloat3SE(const XMFLOAT3SE* pSource);

// src: PC_PDB_2019 0x141d45d70
XMVECTOR XMLoadFloat3SE(const XMFLOAT3SE* pSource)
{
    __declspec(align(16)) uint32_t Result[4];
    uint32_t Mantissa;
    uint32_t Exponent, ExpBits;

    if (pSource->e == 0x1f) // INF or NAN
    {
        Result[0] = 0x7f800000 | (pSource->xm << 14);
        Result[1] = 0x7f800000 | (pSource->ym << 14);
        Result[2] = 0x7f800000 | (pSource->zm << 14);
    }
    else if (pSource->e != 0) // The values are all normalized
    {
        Exponent = pSource->e;

        ExpBits = (Exponent + 112) << 23;

        Mantissa = pSource->xm;
        Result[0] = ExpBits | (Mantissa << 14);

        Mantissa = pSource->ym;
        Result[1] = ExpBits | (Mantissa << 14);

        Mantissa = pSource->zm;
        Result[2] = ExpBits | (Mantissa << 14);
    }
    else
    {
        // X Channel
        Mantissa = pSource->xm;

        if (Mantissa != 0) // The value is denormalized
        {
            // Normalize the value in the resulting float
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[0] = ((Exponent + 112) << 23) | (Mantissa << 14);

        // Y Channel
        Mantissa = pSource->ym;

        if (Mantissa != 0) // The value is denormalized
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[1] = ((Exponent + 112) << 23) | (Mantissa << 14);

        // Z Channel
        Mantissa = pSource->zm;

        if (Mantissa != 0) // The value is denormalized
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[2] = ((Exponent + 112) << 23) | (Mantissa << 14);
    }

    return XMLoadFloat3A(reinterpret_cast<const XMFLOAT3A*>(&Result));
}
}
}
}   // namespace ns_DirectX_PackedVector_XMLoadFloat3SE
