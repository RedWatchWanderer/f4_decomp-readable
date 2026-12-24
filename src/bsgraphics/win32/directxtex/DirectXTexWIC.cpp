// Functions of bsgraphics/win32/directxtex/DirectXTexWIC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <dxgiformat.h>

// @f4 0x141d3e150
namespace ns_DirectX_EncodeImage {
// src: PC_PDB_2019 0x141d3e150 DirectX::_EncodeImage (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)
// src: DirectXTex apr2014 DirectXTexWIC.cpp, _EncodeImage (MIT, Copyright (c) Microsoft Corporation); starting point: earlier contributor attempt in packet best_attempts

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

struct IPropertyBag2 { virtual long QueryInterface(const GUID& riid, void** ppv) = 0; };
struct IWICBitmapFrameEncode {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long Initialize(IPropertyBag2* options) = 0;
  virtual long SetSize(unsigned int width, unsigned int height) = 0;
  virtual long SetResolution(double dpiX, double dpiY) = 0;
  virtual long SetPixelFormat(GUID* pixelFormat) = 0;
  virtual long SetColorContexts() = 0;
  virtual long SetPalette() = 0;
  virtual long SetThumbnail() = 0;
  virtual long WritePixels(unsigned int lineCount, unsigned int stride, unsigned int bufferSize, uint8_t* pixels) = 0;
  virtual long WriteSource() = 0;
  virtual long Commit() = 0;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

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
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
size_t _WICBitsPerPixel(const GUID& targetGuid);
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

class ScopedByteArray {  // src: reasoned
public:
  explicit ScopedByteArray(uint8_t* p) : _pointer(p) {}
  ~ScopedByteArray() { MemoryManager::GetSingleton().Deallocate(_pointer, false); }
  uint8_t* get() const { return _pointer; }
  bool operator!() const { return _pointer == 0; }
private:
  uint8_t* _pointer;
};

void* operator_new_array(size_t size);  // game operator new[]
long DirectX_EncodeImage(const DirectX::Image& image, unsigned long flags, IWICBitmapFrameEncode* frame,
                   IPropertyBag2* props)
{
  if (!frame) return (long)0x80070057;
  if (!image.pixels) return (long)0x80004003;

  GUID pfGuid;
  if (!DirectX::_DXGIToWIC(image.format, pfGuid)) return (long)0x80070032;

  long hr = frame->Initialize(props);
  if (hr < 0) return hr;

  if (image.width > 0xFFFFFFFF || image.height > 0xFFFFFFFF) return (long)0x80070057;

  hr = frame->SetSize((unsigned int)image.width, (unsigned int)image.height);
  if (hr < 0) return hr;

  hr = frame->SetResolution(72, 72);
  if (hr < 0) return hr;

  GUID targetGuid = pfGuid;
  hr = frame->SetPixelFormat(&targetGuid);
  if (hr < 0) return hr;

  if (memcmp(&targetGuid, &pfGuid, sizeof(GUID)) != 0) {
    IWICImagingFactory* pWIC = DirectX::_GetWIC();
    if (!pWIC) return (long)0x80004002;

    ScopedObject<IWICBitmap> source;
    hr = pWIC->CreateBitmapFromMemory((unsigned int)image.width, (unsigned int)image.height, pfGuid,
                                      (unsigned int)image.rowPitch, (unsigned int)image.slicePitch,
                                      image.pixels, &source);
    if (hr < 0) return hr;

    ScopedObject<IWICFormatConverter> FC;
    hr = pWIC->CreateFormatConverter(&FC);
    if (hr < 0) return hr;

    hr = FC->Initialize(source.Get(), targetGuid, GetWICDither(flags), 0, 0, 0);
    if (hr < 0) return hr;

    size_t bpp = DirectX::_WICBitsPerPixel(targetGuid);
    if (!bpp) return (long)0x80004005;

    size_t rowPitch = (image.width * bpp + 7) / 8;
    size_t slicePitch = rowPitch * image.height;

    ScopedByteArray temp((uint8_t*)operator_new_array(slicePitch));
    if (!temp) return (long)0x8007000E;

    hr = FC->CopyPixels(0, (unsigned int)rowPitch, (unsigned int)slicePitch, temp.get());
    if (hr < 0) return hr;

    hr = frame->WritePixels((unsigned int)image.height, (unsigned int)rowPitch, (unsigned int)slicePitch, temp.get());
    if (hr < 0) return hr;
  } else {
    hr = frame->WritePixels((unsigned int)image.height, (unsigned int)image.rowPitch, (unsigned int)image.slicePitch,
                            image.pixels);
    if (hr < 0) return hr;
  }

  hr = frame->Commit();
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_EncodeImage

// @f4 0x141d3e4c0
namespace ns_DirectX_EncodeSingleFrame {
extern uint64_t GUID_ContainerFormatBmp_2;
extern uint8_t string_1969;

struct WicObject
{
    virtual int32_t unk00() = 0;
    virtual int32_t unk08() = 0;
    virtual void Release() = 0;
    virtual int32_t unk18(void* stream, uint32_t mode) = 0;
    virtual int32_t unk20(uint32_t index, void* properties, void* values) = 0;
    virtual int32_t unk28() = 0;
    virtual int32_t unk30() = 0;
    virtual int32_t unk38() = 0;
    virtual int32_t unk40(const uint64_t* guid, void* stream, WicObject** out) = 0;
    virtual int32_t unk48() = 0;
    virtual int32_t unk50(WicObject** first, WicObject** second) = 0;
    virtual int32_t unk58() = 0;
};

WicObject* DirectX_GetWIC();
int32_t DirectX_EncodeImage(void* context, uint32_t flags, WicObject* first, WicObject* second);

static inline bool failed(int32_t result) { return result < 0; }

struct EncoderPtr
{
    WicObject* object;
    EncoderPtr() : object(0) {}
    ~EncoderPtr() { if (object) object->Release(); }
};

template <int kPart>
struct ClearingPtr
{
    WicObject* object;
    ClearingPtr() : object(0) {}
    ~ClearingPtr() { if (object) { object->Release(); object = 0; } }
};

static inline void clear(WicObject*& object)
{
    if (object)
        object->Release();
    object = 0;
}

struct PropertyBlock
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ValueBlock
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    int16_t unk08;
    uint16_t unk0a;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t unk16;
};

int32_t DirectX_EncodeSingleFrame(void* context, uint32_t flags, const uint64_t* guid, void* stream)
{
    if (!stream)
        return 0x80070057;

    WicObject* factory = DirectX_GetWIC();
    if (!factory)
        return 0x80004002;

    int32_t result;
    EncoderPtr encoder;
    result = factory->unk40(guid, 0, &encoder.object);
    if (failed(result))
        return result;

    result = encoder.object->unk18(stream, 2);
    if (failed(result))
        return result;

    ClearingPtr<0> frame;
    ClearingPtr<1> writer;
    result = encoder.object->unk50(&frame.object, &writer.object);
    if (failed(result))
        return result;

    if (memcmp(guid, &GUID_ContainerFormatBmp_2, 16) == 0)
    {
        PropertyBlock properties;
        properties.unk00 = 0;
        memset((char*)&properties + 8, 0, 32);
        ValueBlock values;
        properties.unk10 = (uint64_t)&string_1969;
        values.unk00 = 11;
        values.unk08 = -1;
        result = writer.object->unk20(1, &properties, &values);
        if (failed(result))
            clear(writer.object);
    }

    int32_t zero = 0;
    result = DirectX_EncodeImage(context, flags, frame.object, writer.object);
    if (failed(result))
        return result;
    result = encoder.object->unk58();
    if (failed(result))
        return result;
    result = zero;
    return result;
}
}   // namespace ns_DirectX_EncodeSingleFrame

// @f4 0x141d3e680
namespace ns_DirectX_EncodeMultiframe {
// src: PC_PDB_2019 0x141d3e680 DirectX::_EncodeMultiframe (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknownStandIn {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IStream : public IUnknownStandIn {};
struct IPropertyBag2 : public IUnknownStandIn {};
struct IWICBitmapFrameEncode : public IUnknownStandIn {};
struct IWICBitmapEncoderInfo : public IUnknownStandIn {
  virtual long Slot3() = 0;
  virtual long Slot4() = 0;
  virtual long Slot5() = 0;
  virtual long Slot6() = 0;
  virtual long Slot7() = 0;
  virtual long Slot8() = 0;
  virtual long Slot9() = 0;
  virtual long Slot10() = 0;
  virtual long Slot11() = 0;
  virtual long Slot12() = 0;
  virtual long Slot13() = 0;
  virtual long Slot14() = 0;
  virtual long Slot15() = 0;
  virtual long Slot16() = 0;
  virtual long Slot17() = 0;
  virtual long Slot18() = 0;
  virtual long Slot19() = 0;
  virtual long Slot20() = 0;
  virtual long DoesSupportMultiframe(int* supportsMultiframe) = 0;
};
struct IWICBitmapEncoder : public IUnknownStandIn {
  virtual long Initialize(IStream* stream, int cacheOption) = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetEncoderInfo(IWICBitmapEncoderInfo** info) = 0;
  virtual long SetColorContexts() = 0;
  virtual long SetPalette() = 0;
  virtual long SetThumbnail() = 0;
  virtual long SetPreview() = 0;
  virtual long CreateNewFrame(IWICBitmapFrameEncode** frame, IPropertyBag2** options) = 0;
  virtual long Commit() = 0;
};
struct IWICImagingFactory : public IUnknownStandIn {
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder(const GUID& containerFormat, const GUID* vendor, IWICBitmapEncoder** encoder) = 0;
};

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};
IWICImagingFactory* _GetWIC();
}

// _EncodeImage (file-static)
long DirectX_EncodeImage(const DirectX::Image& image, unsigned long flags, IWICBitmapFrameEncode* frame,
                   IPropertyBag2* props);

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

long DirectX_EncodeMultiframe(const DirectX::Image* images, size_t nimages, unsigned long flags, const GUID& guidContainerFormat,
                   IStream* stream)
{
  if (!stream || nimages < 2) return (long)0x80070057;
  if (!images) return (long)0x80004003;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICBitmapEncoder> encoder;
  long hr = pWIC->CreateEncoder(guidContainerFormat, 0, &encoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapEncoderInfo> einfo;
  hr = encoder->GetEncoderInfo(&einfo);
  if (hr < 0) return hr;

  int mframe = 0;
  hr = einfo->DoesSupportMultiframe(&mframe);
  if (hr < 0) return hr;
  if (!mframe) return (long)0x80070032;

  hr = encoder->Initialize(stream, 2);
  if (hr < 0) return hr;

  for (size_t index = 0; index < nimages; ++index) {
    ScopedObject<IWICBitmapFrameEncode> frame;
    hr = encoder->CreateNewFrame(&frame, 0);
    if (hr < 0) return hr;

    hr = DirectX_EncodeImage(images[index], flags, frame.Get(), 0);
    if (hr < 0) return hr;
  }

  hr = encoder->Commit();
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_EncodeMultiframe

// @f4 0x141d3e920
namespace ns_ScopedObject_IPropertyBag2_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IPropertyBag2_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IPropertyBag2_dtor

// @f4 0x141d3e950
namespace ns_ScopedObject_IStream_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IStream_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IStream_dtor

// @f4 0x141d3e980
namespace ns_ScopedObject_IWICBitmap_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICBitmap_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmap_dtor

// @f4 0x141d3e9b0
namespace ns_ScopedObject_IWICBitmapDecoder_dtor {
class Resource
{
public:
    virtual ~Resource();
    virtual void Reset();
    virtual void Release();
};

struct ResourceOwner
{
    Resource* resource;
};

void ScopedObject_IWICBitmapDecoder_dtor(ResourceOwner* owner)
{
    if (Resource* resource = owner->resource) {
        resource->Release();
        owner->resource = 0;
    }
}
}   // namespace ns_ScopedObject_IWICBitmapDecoder_dtor

// @f4 0x141d3e9e0
namespace ns_ScopedObject_IWICBitmapEncoder_dtor {
// A reference-counted object whose third virtual slot drops a reference.
struct RefCounted {
    virtual void AddRef() = 0;
    virtual void DecRef() = 0;
    virtual void Release() = 0;
};

// Owner of a single strong reference at offset zero.
struct RefOwner {
    RefCounted* ref;

    void ScopedObject_IWICBitmapEncoder_dtor();
};

void RefOwner::ScopedObject_IWICBitmapEncoder_dtor() {
    if (ref) {
        ref->Release();
        ref = 0;
    }
}
}   // namespace ns_ScopedObject_IWICBitmapEncoder_dtor

// @f4 0x141d3ea10
namespace ns_ScopedObject_IWICBitmapEncoderInfo_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICBitmapEncoderInfo_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapEncoderInfo_dtor

// @f4 0x141d3ea40
namespace ns_ScopedObject_IWICBitmapFrameDecode_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICBitmapFrameDecode_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapFrameDecode_dtor

// @f4 0x141d3ea70
namespace ns_ScopedObject_IWICBitmapFrameEncode_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICBitmapFrameEncode_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapFrameEncode_dtor

// @f4 0x141d3eaa0
namespace ns_ScopedObject_IWICBitmapScaler_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICBitmapScaler_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapScaler_dtor

// @f4 0x141d3ead0
namespace ns_ScopedObject_IWICFormatConverter_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICFormatConverter_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICFormatConverter_dtor

// @f4 0x141d3eb00
namespace ns_ScopedObject_IWICStream_dtor {
// COM-style interface released through its third virtual.
class ComInterface
{
public:
    virtual long QueryInterface(const void* id, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

// Owning pointer to a COM-style interface.
struct ComPointer
{
    ComInterface* object;

    void ScopedObject_IWICStream_dtor();
};

// Releases the interface and clears the pointer.
void ComPointer::ScopedObject_IWICStream_dtor()
{
    if (object)
    {
        object->Release();
        object = 0;
    }
}
}   // namespace ns_ScopedObject_IWICStream_dtor

// @f4 0x141d3ecf0
namespace ns_ScopedObject_IPropertyBag2_Reset {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), ScopedObject reset in
// scoped.h: releases the held COM object and takes the new pointer.

struct IUnknownLike
{
    virtual long QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ScopedObject
{
    IUnknownLike* _pointer;
};

void ScopedObject_IPropertyBag2_Reset(ScopedObject* self, IUnknownLike* p)
{
    if (self->_pointer)
        self->_pointer->Release();
    self->_pointer = p;
}
}   // namespace ns_ScopedObject_IPropertyBag2_Reset

// @f4 0x141d3ed30
namespace ns_DirectX_GetWICDither {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetWICDither
// in DirectXTexP.h: maps the dither filter flags to a WIC dither type.

enum WICBitmapDitherType
{
    WICBitmapDitherTypeNone           = 0,
    WICBitmapDitherTypeOrdered4x4     = 1,
    WICBitmapDitherTypeErrorDiffusion = 8,
};

WICBitmapDitherType DirectX_GetWICDither(uint32_t flags)
{
    switch (flags & 0xF0000)
    {
    case 0x10000: // TEX_FILTER_DITHER
        return WICBitmapDitherTypeOrdered4x4;

    case 0x20000: // TEX_FILTER_DITHER_DIFFUSION
        return WICBitmapDitherTypeErrorDiffusion;

    default:
        return WICBitmapDitherTypeNone;
    }
}
}   // namespace ns_DirectX_GetWICDither

// @f4 0x141d3ed60
namespace ns_DirectX_GetWICInterp {
uint32_t DirectX_GetWICInterp(uint32_t value)
{
    if ((value & 0xf00000) != 0x100000) {
        if ((value & 0xf00000) != 0x200000) {
            return ((value & 0xf00000) != 0x300000) + 2;
        }
        return 1;
    }
    return 0;
}
}   // namespace ns_DirectX_GetWICInterp
