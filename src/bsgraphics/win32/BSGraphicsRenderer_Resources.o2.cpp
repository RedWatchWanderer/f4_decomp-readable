// Functions of bsgraphics/win32/BSGraphicsRenderer_Resources in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>

// @f4 0x141d370b0
namespace ns_BSGraphics_UnregisterD3DTexture {
struct ID3D11Texture2D;
struct D3D11_TEXTURE2D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    uint32_t SampleCount;
    uint32_t SampleQuality;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};
struct ID3D11Texture2D {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3();
    virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8();
    virtual void* v12();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* desc);
};

namespace BSGraphics {
void UnregisterD3DTexture(ID3D11Texture2D* apTexture);
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flagsLo;
    uint8_t flagsHi;
};
void GetMipSizes(uint32_t* sizes, const TextureHeader& header);
}

extern volatile long BSGraphics_uiTotalTextureCount;
extern uint64_t BSGraphics_uiTotalTextureMemory;

// src: PC_PDB_2019 0x141d370b0
void BSGraphics::UnregisterD3DTexture(ID3D11Texture2D* apTexture)
{
    _InterlockedDecrement(&BSGraphics_uiTotalTextureCount);
    D3D11_TEXTURE2D_DESC desc;
    apTexture->GetDesc(&desc);
    TextureHeader header;
    header.width = (uint16_t)desc.Width;
    header.height = (uint16_t)desc.Height;
    uint8_t mipCount = (uint8_t)desc.MipLevels;
    header.mipCount = mipCount;
    header.flagsLo = 0;
    header.flagsHi = 0;
    header.format = (uint8_t)desc.Format;
    uint32_t uimipSizes[20];
    GetMipSizes(uimipSizes, header);
    uint32_t total = 0;
    for (uint32_t i = 0; i < (uint32_t)mipCount; i++)
        total += uimipSizes[i];
    BSGraphics_uiTotalTextureMemory -= total * desc.ArraySize;
}
}   // namespace ns_BSGraphics_UnregisterD3DTexture

// @f4 0x141d37190
namespace ns_BSGraphics_LoadTextureData {
struct IUnknown {
  virtual long QueryInterface(const void *iid, void **object) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Texture2D : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN };
enum D3D11_USAGE { D3D11_USAGE_DEFAULT };
enum {
  D3D11_BIND_SHADER_RESOURCE = 8,
  D3D11_RESOURCE_MISC_TEXTURECUBE = 4,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4,
  D3D11_SRV_DIMENSION_TEXTURECUBE = 9
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  unsigned ViewDimension;
  unsigned MostDetailedMip, MipLevels;
  unsigned FirstArraySlice, ArraySize;
};
struct ID3D11Device {
  struct Methods {
    void *earlierMethods[5];
    long (*CreateTexture2D)(ID3D11Device *, const D3D11_TEXTURE2D_DESC *,
                            const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    void *CreateTexture3D;
    long (*CreateShaderResourceView)(ID3D11Device *, ID3D11Texture2D *,
                                     const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                     ID3D11ShaderResourceView **);
  } *methods;
};
struct DeviceContext {
  struct Methods {
    void *earlierMethods[46];
    void (*CopySubresourceRegion)(DeviceContext *, ID3D11Texture2D *, unsigned,
                                  unsigned, unsigned, unsigned,
                                  ID3D11Texture2D *, unsigned, const void *);
  } *methods;
};

struct BSD3DResourceCreator;
namespace BSGraphics {
class Texture {
public:
  struct TextureHeader {
    unsigned short height, width;
    unsigned char levels, format, flags, tilemode;
  };
  ID3D11ShaderResourceView *view;
  ID3D11Texture2D *texture;
  ID3D11Texture2D *unorderedView;
  void *data;
  void *stream;
  TextureHeader header;
  unsigned flags, refCount;
  unsigned frame;
  unsigned char state, firstMip, extraState1, extraState2;
};
struct Renderer {
  void Lock();
  void Unlock();
};
} // namespace BSGraphics
struct BSD3DResourceCreator {};
struct RendererData {
  void *pShadowState;
  BSD3DResourceCreator *D3DResourceCreator;
};
struct TextureCreationRequest {
  BSGraphics::Texture *apTexture;
  const D3D11_SUBRESOURCE_DATA *apInitData;
  const D3D11_TEXTURE2D_DESC *apDesc;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern ID3D11Device *BSGraphics_pDevice;
extern RendererData *BSGraphics_pData;
extern unsigned char BSGraphics_gState_ImmediateTextureLoads;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;

extern void BSGraphics_GetMipSizes(unsigned int *apOutSizes,
                          const BSGraphics::Texture::TextureHeader &aHeader);
extern void BSGraphics_FillInitData(const BSGraphics::Texture::TextureHeader &aHeader,
                          unsigned int auiSkippedMips, char const *apBuffer,
                          unsigned int auiBufferSize,
                          D3D11_SUBRESOURCE_DATA *apInitData);
extern void BSGraphics_RegisterD3DTexture(ID3D11Texture2D *apTexture);
extern void BSGraphics_UnregisterD3DTexture(ID3D11Texture2D *apTexture);
extern void BSD3DResourceCreator_AddDeferredTextureCopy(BSD3DResourceCreator *self,
                          BSGraphics::Texture *apTexture,
                          unsigned int aDegradeLevel,
                          D3D11_SUBRESOURCE_DATA *apSubResourceData);
extern void BSD3DResourceCreator_AddTextureToCreate(BSD3DResourceCreator *self,
                          const TextureCreationRequest &arRequest);
extern void BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Texture(BSD3DResourceCreator *self,
                          BSGraphics::Texture *__restrict apTexture);
extern void BSGraphics_WaitTextureUntilReady(const BSGraphics::Texture *apTexture);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d37190
void LoadTextureData(Texture *apTexture, const char *apData,
                     unsigned int auiDataSize, unsigned int auiFirstMip) {
  unsigned int uimipsize[100];
  D3D11_SUBRESOURCE_DATA srd[100];
  D3D11_TEXTURE2D_DESC desc;
  BSGraphics_GetMipSizes(uimipsize, apTexture->header);
  unsigned int offset = 0;
  for (unsigned int i = 0; i < auiFirstMip; ++i)
    offset += uimipsize[i];
  BSGraphics_FillInitData(apTexture->header, auiFirstMip, apData + offset,
                auiDataSize - offset, srd);
  if (BSGraphics_gState_ImmediateTextureLoads) {
    ID3D11Texture2D *pnewtex;
    ID3D11ShaderResourceView *pnewsrv;
    desc.Width = apTexture->header.width >> auiFirstMip;
    desc.Height = apTexture->header.height >> auiFirstMip;
    desc.MipLevels = apTexture->header.levels - auiFirstMip;
    desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
    desc.Format = (DXGI_FORMAT)apTexture->header.format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    pnewtex = 0;
    BSGraphics_pDevice->methods->CreateTexture2D(BSGraphics_pDevice, &desc, srd, &pnewtex);
    if (pnewtex) {
      BSGraphics_RegisterD3DTexture(pnewtex);
      D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
      SRVDesc.Format = desc.Format;
      SRVDesc.ViewDimension = desc.MiscFlags ? D3D11_SRV_DIMENSION_TEXTURECUBE
                                             : D3D11_SRV_DIMENSION_TEXTURE2D;
      SRVDesc.MipLevels = desc.MipLevels;
      BSGraphics_pDevice->methods->CreateShaderResourceView(BSGraphics_pDevice, pnewtex,
                                                       &SRVDesc, &pnewsrv);
      if (apTexture->firstMip < apTexture->header.levels) {
        BSGraphics_gRenderer.Lock();
        unsigned int oldMip = apTexture->firstMip;
        for (unsigned int i = oldMip; i < apTexture->header.levels; ++i)
          BSGraphics_pContext->methods->CopySubresourceRegion(
              BSGraphics_pContext, pnewtex, i - auiFirstMip, 0, 0, 0,
              apTexture->texture, i - oldMip, 0);
        BSGraphics_gRenderer.Unlock();
      }
      if (apTexture->texture) {
        BSGraphics_UnregisterD3DTexture(apTexture->texture);
        apTexture->texture->Release();
      }
      if (apTexture->view) {
        apTexture->view->Release();
        apTexture->view = 0;
      }
      apTexture->texture = pnewtex;
      apTexture->firstMip = auiFirstMip;
      apTexture->view = pnewsrv;
    }
  } else {
    if (apTexture->texture) {
      BSD3DResourceCreator_AddDeferredTextureCopy(BSGraphics_pData->D3DResourceCreator, apTexture, auiFirstMip,
                    srd);
      apTexture->extraState2 &= 2;
    } else {
      apTexture->firstMip = auiFirstMip;
      desc.Width = apTexture->header.width >> auiFirstMip;
      desc.Height = apTexture->header.height >> auiFirstMip;
      desc.MipLevels = apTexture->header.levels - auiFirstMip;
      desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
      desc.Format = (DXGI_FORMAT)apTexture->header.format;
      desc.SampleDesc.Count = 1;
      desc.SampleDesc.Quality = 0;
      desc.Usage = D3D11_USAGE_DEFAULT;
      desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
      desc.CPUAccessFlags = 0;
      desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
      TextureCreationRequest request = {apTexture, srd, &desc};
      BSD3DResourceCreator_AddTextureToCreate(BSGraphics_pData->D3DResourceCreator, request);
      BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Texture(BSGraphics_pData->D3DResourceCreator, apTexture);
    }
    BSGraphics_WaitTextureUntilReady(apTexture);
  }
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_LoadTextureData

// @f4 0x141d37520
namespace ns_BSGraphics_LoadTextureDataToArraySlice {
enum TextureFormat {
  format_R8G8_B8G8_UNORM = 68,
  format_G8R8_G8B8_UNORM,
  format_BC1_TYPELESS,
  format_BC1_UNORM,
  format_BC1_UNORM_SRGB,
  format_BC2_TYPELESS,
  format_BC2_UNORM,
  format_BC2_UNORM_SRGB,
  format_BC3_TYPELESS,
  format_BC3_UNORM,
  format_BC3_UNORM_SRGB,
  format_BC4_TYPELESS,
  format_BC4_UNORM,
  format_BC4_SNORM,
  format_BC5_TYPELESS,
  format_BC5_UNORM,
  format_BC5_SNORM,
  format_BC6H_TYPELESS = 94,
  format_BC6H_UF16,
  format_BC6H_SF16,
  format_BC7_TYPELESS,
  format_BC7_UNORM,
  format_BC7_UNORM_SRGB
};

struct TextureDesc {
  unsigned width, height, mips, layers;
  TextureFormat format;
  unsigned samples, quality;
  unsigned usage, bindings, cpuAccess, misc;
};
struct Texture;
struct TextureMethods {
  void *resourceMethods[10];
  void (*getDesc)(Texture *, TextureDesc *);
};
struct Texture {
  TextureMethods *methods;
};
struct RenderTexture {
  void *owner;
  Texture *resource;
};
struct DeviceContext;
struct ContextMethods {
  void *beforeUpdate[48];
  void (*update)(DeviceContext *, Texture *, unsigned, const void *,
                 const void *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
struct Renderer {
  void Lock();
  void Unlock();
};
extern Renderer BSGraphics_gRenderer;
extern unsigned BSGraphics_BitsPerPixel(unsigned);
static inline unsigned blockCount(unsigned extent) {
  unsigned n = (extent + 3) / 4;
  return n < 1 ? 1 : n;
}
static inline void surfaceSize(unsigned width, unsigned height,
                               TextureFormat format, unsigned &pitch,
                               unsigned &bytes) {
  bool bc = false, packed = false;
  unsigned block = 0;
  switch (format) {
  case format_BC1_TYPELESS:
  case format_BC1_UNORM:
  case format_BC1_UNORM_SRGB:
  case format_BC4_TYPELESS:
  case format_BC4_UNORM:
  case format_BC4_SNORM:
    bc = true;
    block = 8;
    break;
  case format_BC2_TYPELESS:
  case format_BC2_UNORM:
  case format_BC2_UNORM_SRGB:
  case format_BC3_TYPELESS:
  case format_BC3_UNORM:
  case format_BC3_UNORM_SRGB:
  case format_BC5_TYPELESS:
  case format_BC5_UNORM:
  case format_BC5_SNORM:
  case format_BC6H_TYPELESS:
  case format_BC6H_UF16:
  case format_BC6H_SF16:
  case format_BC7_TYPELESS:
  case format_BC7_UNORM:
  case format_BC7_UNORM_SRGB:
    bc = true;
    block = 16;
    break;
  case format_R8G8_B8G8_UNORM:
  case format_G8R8_G8B8_UNORM:
    packed = true;
    break;
  }
  unsigned rowBytes = 0, rows = 0;
  if (bc) {
    unsigned blocksWide = 0;
    if (width > 0)
      blocksWide = blockCount(width);
    unsigned blocksHigh = 0;
    if (height > 0)
      blocksHigh = blockCount(height);
    rowBytes = blocksWide * block;
    rows = blocksHigh;
  } else if (packed) {
    rowBytes = ((width + 1) >> 1) * 4;
    rows = height;
  } else {
    rowBytes = (width * BSGraphics_BitsPerPixel(format) + 7) / 8;
    rows = height;
  }
  bytes = rowBytes * rows;
  pitch = rowBytes;
}
bool BSGraphics_LoadTextureDataToArraySlice(RenderTexture *source, const unsigned char *data,
                   unsigned length, unsigned arrayIndex) {
  Texture *texture = source->resource;
  TextureDesc desc;
  texture->methods->getDesc(texture, &desc);
  unsigned subresource = desc.mips * arrayIndex;
  unsigned faces = (desc.misc & 4) ? 6 : 1;
  unsigned consumed = 0;
  const unsigned char *cursor = data;
  BSGraphics_gRenderer.Lock();
  for (unsigned face = 0; face < faces; ++face) {
    unsigned width = desc.width, height = desc.height;
    for (unsigned mip = 0; mip < desc.mips; ++mip, ++subresource) {
      unsigned pitch, bytes;
      surfaceSize(width == 0 ? 1u : width, height == 0 ? 1u : height,
                  desc.format, pitch, bytes);
      BSGraphics_pContext->methods->update(BSGraphics_pContext, texture, subresource, 0,
                                     cursor, pitch, 0);
      consumed += bytes;
      if (consumed >= length) {
        cursor = data;
        consumed = 0;
      }
      cursor += bytes;

      width >>= 1;
      height >>= 1;
    }
  }
  BSGraphics_gRenderer.Unlock();
  return true;
}
}   // namespace ns_BSGraphics_LoadTextureDataToArraySlice

// @f4 0x141d377a0
namespace ns_BSGraphics_CreateLooseDDSTexture {
// The resource system's binary stream, as far as this function needs it (PC_PDB_2019: BSResourceNiBinaryStream is
// 48 bytes, NiBinaryStream at 0, then spStream (16), pBuffer (24), uiStreamPos (32) and eLastError (40)).
class NiBinaryStream
{
public:
    // What GetBufferInfo reports about a stream (48 bytes).
    struct BufferInfo
    {
        void* pExternalBuffer;    // 0: null unless the whole stream sits in one external buffer
        uint64_t uiTotalSize;     // 8: size of the stream
        void* pBuffer;            // 0x10: the locked read buffer
        uint64_t uiBufferSize;    // 0x18: its size
        uint64_t uiStreamPos;     // 0x20: stream position the buffer starts at
        uint64_t unk28;           // 0x28: meaning unknown
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual uint64_t Read(void* apBuffer, uint64_t auiSize);

    uint64_t m_uiAbsoluteCurrentPos;    // 8: running total of the bytes Read() handed out
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;        // 16: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    void* pBuffer;         // 24: BSResourceNiBinaryStream::BufferType*
    uint64_t uiStreamPos;  // 32
    int32_t eLastError;    // 40: BSResource::ErrorCode
};

// The serialized DDS file: the four-byte magic, then the header.
struct DdsPixelFormat
{
    uint32_t dwSize;          // 0x4c
    uint32_t dwFlags;         // 0x50
    uint32_t dwFourCC;        // 0x54
    uint32_t dwRGBBitCount;   // 0x58
    uint32_t dwRBitMask;      // 0x5c
    uint32_t dwGBitMask;      // 0x60
    uint32_t dwBBitMask;      // 0x64
    uint32_t dwABitMask;      // 0x68
};

struct DdsHeader
{
    uint32_t dwSize;               // 0x04
    uint32_t dwFlags;              // 0x08
    uint32_t dwHeight;             // 0x0c
    uint32_t dwWidth;              // 0x10
    uint32_t dwPitchOrLinearSize;  // 0x14
    uint32_t dwDepth;              // 0x18
    uint32_t dwMipMapCount;        // 0x1c
    uint32_t dwReserved1[11];      // 0x20
    DdsPixelFormat ddspf;          // 0x4c
    uint32_t dwCaps;               // 0x6c
    uint32_t dwCaps2;              // 0x70
    uint32_t dwCaps3;              // 0x74
    uint32_t dwCaps4;              // 0x78
    uint32_t dwReserved2;          // 0x7c
};

// Follows the header when the pixel format's fourCC is 'DX10'.
struct DdsHeaderDx10
{
    DXGI_FORMAT dxgiFormat;      // 0x80
    uint32_t resourceDimension;  // 0x84
    uint32_t miscFlag;           // 0x88
    uint32_t arraySize;          // 0x8c
    uint32_t miscFlags2;         // 0x90
};

struct DdsFile
{
    uint32_t magic;      // 0
    DdsHeader header;    // 4
};

const uint32_t DDPF_FOURCC = 0x4;
const uint32_t DDSCAPS2_CUBEMAP = 0x200;
const uint32_t DDS_FOURCC_DX10 = 0x30315844;

struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

template <class T>
class BSTAtomicValue
{
    volatile T unk00;    // layout from the PDB (one T); the member's name is not known
};

namespace BSGraphics
{
    struct TextureHeader
    {
        uint16_t usHeight;      // 0
        uint16_t usWidth;       // 2
        uint8_t uiMipLevels;    // 4
        uint8_t eFormat;        // 5: DXGI_FORMAT
        uint8_t bCube;          // 6
        uint8_t unk07;          // 7: meaning unknown
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;           // 0
        ID3D11Texture2D* pTexture2D;                 // 8
        ID3D11UnorderedAccessView* pUAView;          // 16
        class TextureStreamData* pStreamData;        // 24
        class BSEventFlag* pRequestEventToWait;      // 32
        TextureHeader Header;                        // 40
        BSTAtomicValue<unsigned int> PendingRequests;// 48
        uint32_t uiRefCount;                         // 52
        uint32_t uiCreationFrame;                    // 56
        uint8_t uiMinLOD;                            // 60
        uint8_t uiDegradeLevel;                      // 61
        uint8_t usDesiredDegradeLevel;               // 62
        uint8_t usFlags;                             // 63
    };

    Texture* CreateTexture(const TextureHeader& arHeader, bool abForceSRGB);
    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFlags);
    Texture* CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade);
}

DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& arFormat);

// Reads a whole DDS file from the stream, makes a texture from its header and queues the texel data for upload.
// A texture of at least 256x256 may be degraded when aAllowDegrade is set.
// src: PC_PDB_2019 0x141d377a0
BSGraphics::Texture* BSGraphics::CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade)
{
    NiBinaryStream::BufferInfo kfileinfo;
    kfileinfo.pExternalBuffer = nullptr;
    kfileinfo.uiTotalSize = 0;
    kfileinfo.pBuffer = nullptr;
    kfileinfo.uiBufferSize = 0;
    kfileinfo.uiStreamPos = 0;
    kfileinfo.unk28 = 0;
    apStream->GetBufferInfo(kfileinfo);

    uint32_t uiTotalSize = static_cast<uint32_t>(kfileinfo.uiTotalSize);
    Texture* pResult = nullptr;    // Q14: shares the zero of the buffer info.
    if (uiTotalSize)
    {
        // Q14: the file buffer never overlaps the local texture header, and __restrict says so; with it the
        // mip-count load is hoisted up to the width load.
        DdsFile* __restrict pFile = static_cast<DdsFile*>(MemoryManager::Instance().Allocate(uiTotalSize, 0, false));
        apStream->m_uiAbsoluteCurrentPos += apStream->Read(pFile, uiTotalSize);

        const DdsPixelFormat& pixelFormat = pFile->header.ddspf;
        const bool bDX10 = (pixelFormat.dwFlags & DDPF_FOURCC) != 0 && pixelFormat.dwFourCC == DDS_FOURCC_DX10;
        const char* pFileBytes = reinterpret_cast<const char*>(pFile);
        const DdsHeaderDx10* pDx10Header = bDX10 ? reinterpret_cast<const DdsHeaderDx10*>(pFileBytes + sizeof(DdsFile)) : nullptr;
        const uint32_t uiDataOffset = sizeof(DdsFile) + (bDX10 ? sizeof(DdsHeaderDx10) : 0);
        const char* pTextureData = pFileBytes + uiDataOffset;
        const DXGI_FORMAT eFormat = pDx10Header ? pDx10Header->dxgiFormat : GetDdsDxgiFormat(pixelFormat);

        uint32_t uiDegrade = 1;
        TextureHeader header;
        header.usWidth = static_cast<uint16_t>(pFile->header.dwWidth);
        uint32_t uiMipCount = pFile->header.dwMipMapCount;
        header.usHeight = static_cast<uint16_t>(pFile->header.dwHeight);
        header.eFormat = static_cast<uint8_t>(eFormat);
        header.uiMipLevels = uiMipCount < 1 ? 1 : static_cast<uint8_t>(uiMipCount);
        header.bCube = (pFile->header.dwCaps2 & DDSCAPS2_CUBEMAP) != 0;
        header.unk07 = 0;

        Texture* pTexture = CreateTexture(header, abForceSRGB);
        if (pFile->header.dwWidth < 0x100 || pFile->header.dwHeight < 0x100 || !aAllowDegrade)
            uiDegrade = 0;
        pTexture->usFlags |= static_cast<uint8_t>(uiDegrade);

        LoadTextureData(pTexture, pTextureData, uiTotalSize - uiDataOffset, 0);
        MemoryManager::Instance().Deallocate(pFile, false);
        pResult = pTexture;
    }
    return pResult;
}
}   // namespace ns_BSGraphics_CreateLooseDDSTexture

// @f4 0x141d37990
namespace ns_BSGraphics_InitImagespaceLUT {
namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    AutoScrapBuffer(size_t aSize, size_t aAlignment);
    ~AutoScrapBuffer();

    void* m_pBuffer;
};
}

extern "C" void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_5(void* aPool);

struct Texture
{
    void* spSRV;            // 0x00
    void* spResource;       // 0x08
    uint64_t a10;           // 0x10
    uint64_t a18;           // 0x18
    uint64_t a20;           // 0x20
    uint64_t a28;           // 0x28
    union
    {
        uint64_t a30;       // 0x30
        struct
        {
            uint32_t pad30; // 0x30
            uint32_t refCount;  // 0x34
        };
    };
    uint32_t format;        // 0x38
    union
    {
        uint32_t flags3c;   // 0x3c
        uint8_t byte3c;     // 0x3c
    };
};

extern "C"
{
    extern ID3D11Device* BSGraphics_pDevice;
    extern uint8_t* BSGraphics_pData;
    extern unsigned int BSGraphics_gState_uiFrameCount;
    extern Texture* BSGraphics_gState_pDefaultImagespaceLUT;
}

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d37990
void InitImagespaceLUT()
{
    MemoryManager::AutoScrapBuffer buffer(0x4000, 8);

    uint8_t* pixels = (uint8_t*)buffer.m_pBuffer;
    uint32_t blue = 0;
    do
    {
        uint32_t green = 0;
        do
        {
            uint32_t red = 0;
            do
            {
                *pixels++ = (uint8_t)red;
                *pixels++ = (uint8_t)green;
                *pixels++ = (uint8_t)blue;
                *pixels++ = 0xff;
                red += 0x11;
            } while (red <= 0xff);
            green += 0x11;
        } while (green <= 0xff);
        blue += 0x11;
    } while (blue <= 0xff);

    D3D11_SUBRESOURCE_DATA srd;
    srd.pSysMem = buffer.m_pBuffer;
    srd.SysMemSlicePitch = 0x400;
    srd.SysMemPitch = 0x40;

    D3D11_TEXTURE3D_DESC desc;
    desc.Depth = 0x10;
    desc.Width = 0x10;
    desc.Height = 0x10;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;

    ID3D11Texture3D* pD3DTex3D;
    BSGraphics_pDevice->CreateTexture3D(&desc, &srd, &pD3DTex3D);

    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
    SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
    SRVDesc.Texture3D.MipLevels = 1;

    void* pPool = *(void**)(*(uint8_t**)(BSGraphics_pData + 8) + 0x90);
    Texture* pTexture = (Texture*)BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_5(pPool);
    if (pTexture)
    {
        pTexture->spSRV = 0;
        pTexture->spResource = 0;
        pTexture->a10 = 0;
        pTexture->a18 = 0;
        pTexture->a20 = 0;
        pTexture->a28 = 0;
        pTexture->a30 = 0;
        pTexture->format = BSGraphics_gState_uiFrameCount;
        pTexture->flags3c = 0;
    }
    else
    {
        pTexture = 0;
    }
    BSGraphics_gState_pDefaultImagespaceLUT = pTexture;
    BSGraphics_gState_pDefaultImagespaceLUT->refCount = 1;
    BSGraphics_gState_pDefaultImagespaceLUT->spResource = 0;
    BSGraphics_gState_pDefaultImagespaceLUT->byte3c = 0;

    BSGraphics_pDevice->CreateShaderResourceView(pD3DTex3D, &SRVDesc, (ID3D11ShaderResourceView**)BSGraphics_gState_pDefaultImagespaceLUT);
    pD3DTex3D->Release();
}
}
}   // namespace ns_BSGraphics_InitImagespaceLUT

// @f4 0x141d37b50
namespace ns_BSGraphics_CreateStreamingDDSTexture {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSGraphics {
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tiling;
};
class Texture {
public:
  char pad00[0x3f];
  unsigned char flags;
};
Texture *CreateTexture(const TextureHeader &arHeader, bool abForceSRGB);
} // namespace BSGraphics
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct TextureDescHeader {
  BSResource::ID id;
  unsigned char dataFileIndex, chunkCount;
  unsigned short chunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader {
  T header;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
} // namespace BSTextureStreamer
extern BSTextureStreamer::ChunkDesc *BSTextureStreamer_TextureDescHeader_QChunkA_BSTextureStreamer(const BSTextureStreamer::TextureDescHeader *self);
extern bool BSGraphics_bEnableDegrades;
extern __declspec(thread) unsigned BSGraphics_uiLODLevel;

namespace BSGraphics {
bool CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc, Texture **ppTexture,
                               bool abForceSRGB, BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141d37b50
bool BSGraphics::CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc,
                                           Texture **ppTexture, bool abForceSRGB,
                                           BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade) {
  TextureHeader desc = arInDesc.header;
  unsigned faces = (desc.flags & 1) ? 6 : 1;
  unsigned mipCount = desc.mipCount;
  Texture *pTexture = CreateTexture(arInDesc.header, abForceSRGB);
  unsigned count = arInDesc.chunkCount;
  const BSTextureStreamer::ChunkDesc *pChunks = BSTextureStreamer_TextureDescHeader_QChunkA_BSTextureStreamer(&arInDesc);
  unsigned *pSizes = arOutDesc.pSizes;
  for (unsigned i = 0; i < count; ++i)
    pSizes[i] = pChunks[i].size;
  arOutDesc.pBuffer = 0;
  arOutDesc.chunkCount = arInDesc.chunkCount;
  arOutDesc.dataFileIndex = arInDesc.dataFileIndex;
  if (arInDesc.chunkCount != 1 && BSGraphics_bEnableDegrades && (desc.height >= 0x200 || desc.width >= 0x200) &&
      mipCount != 1 && faces != 6 && aAllowDegrade) {
    unsigned last = arInDesc.chunkCount - 1;
    unsigned first = (last == 3) + 1;
    unsigned mip = BSTextureStreamer_TextureDescHeader_QChunkA_BSTextureStreamer(&arInDesc)[first].first;
    unsigned limit = BSGraphics_uiLODLevel;
    if (limit > mip && limit <= mipCount - 1)
      mip = limit;
    while (mip > BSTextureStreamer_TextureDescHeader_QChunkA_BSTextureStreamer(&arInDesc)[first].last && first <= last)
      ++first;
    if (first <= last)
      BSTextureStreamer_TextureDescHeader_QChunkA_BSTextureStreamer(&arInDesc);
    pTexture->flags |= 1;
    arOutDesc.firstChunk = first;
    arOutDesc.lastChunk = last;
  } else {
    arOutDesc.firstChunk = 0;
    arOutDesc.lastChunk = arInDesc.chunkCount - 1;
  }
  *ppTexture = pTexture;
  return true;
}
}   // namespace ns_BSGraphics_CreateStreamingDDSTexture

// @f4 0x141d37d40
namespace ns_lambda_bc2b3904_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_bc2b3904_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_bc2b3904_operator_call

// @f4 0x141d37dd0
namespace ns_lambda_1191c119_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1191c119_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_23);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_1191c119_operator_call

// @f4 0x141d37e20
namespace ns_lambda_1191c119_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1191c119_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_23);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_1191c119_helper_func_cdecl

// @f4 0x141d37ee0
namespace ns_DirectX_IsSRGB {
// True for the value kinds 29, 72, 75, 78, 91, 93 and 99. Real name and enum unknown.

bool DirectX_IsSRGB(int32_t kind)
{
    switch (kind) {
    case 29:
    case 72:
    case 75:
    case 78:
    case 91:
    case 93:
    case 99:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_DirectX_IsSRGB

// @f4 0x141d37f60
namespace ns_BSGraphics_State_QImmediateTextureLoads {
// movzx eax, byte ptr [rcx + 0x3b1]. // src: reasoned name

unsigned char BSGraphics_State_QImmediateTextureLoads(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x3b1);
}
}   // namespace ns_BSGraphics_State_QImmediateTextureLoads

// @f4 0x141d37f70
namespace ns_BSD3DResourceCreator_TextureCreationRequest_Setup {
void BSD3DResourceCreator_TextureCreationRequest_Setup(uint64_t *destination, uint64_t first, uint64_t second,
                   uint64_t third) {
  destination[0] = first;
  destination[1] = second;
  destination[2] = third;
}
}   // namespace ns_BSD3DResourceCreator_TextureCreationRequest_Setup
