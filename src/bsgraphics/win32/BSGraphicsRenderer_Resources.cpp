// Functions of bsgraphics/win32/BSGraphicsRenderer_Resources in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>
#include <dxgiformat.h>

// @f4 0x141d35ac0
namespace ns_BSGraphics_Renderer_SetTextureLoadLevel {
extern __declspec(thread) unsigned int BSGraphics_uiLODLevel;

// src: reasoned; stores the thread-local value (the second argument). Name unknown.
void BSGraphics_Renderer_SetTextureLoadLevel(void* unused, unsigned int value)
{
    BSGraphics_uiLODLevel = value;
}
}   // namespace ns_BSGraphics_Renderer_SetTextureLoadLevel

// @f4 0x141d35af0
namespace ns_BSGraphics_Renderer_ReadStreamingTextureData {
// src: PC_PDB_2019 0x141d35af0

namespace BSTextureStreamer
{
    struct Stream
    {
        void* pStreamDetail;                       // 0x00
        const void* pChunkA;                       // 0x08
        const unsigned int* puiUncompressedSizesA; // 0x10
        void* pPreload;                            // 0x18
        void* pRead;                               // 0x20
        void* pEventFlag;                          // 0x28
        void* pShadowBuffer;                       // 0x30
        unsigned int uiShadowBufferSize;           // 0x38
        unsigned int uiShadowAvail;                // 0x3c
        unsigned int uiChunkCount;                 // 0x40
        unsigned int uiCurrentChunk;               // 0x44
        unsigned int uiCurrentMip;                 // 0x48
        unsigned int uiFirstAvailChunk;            // 0x4c
        unsigned int uiLastAvailChunk;             // 0x50
    };

    void GetAvailableMipsFromStream(const Stream& arStream, unsigned int& aruiFirstMip, unsigned int& aruiLastMip);
    void GetChunkUncompressedSizesFromStream(const Stream& arStream, const unsigned int*& arpSizes, unsigned int& aruiChunkCount);
    bool ReadMipsToTexture(Stream& arStream, void* apData);
}

namespace BSGraphics
{
    class Renderer;
    class Texture;
}

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abZeroFill);
    void Deallocate(void* apData, bool abUnknown);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);

    friend class BSGraphics::Renderer;
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;
extern unsigned int MemoryManager_Instance_uiinitFence_global;

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;                          // 0x00
        void* pTexture2D;                       // 0x08
        void* pUAView;                          // 0x10
        void* pStreamData;                      // 0x18
        void* pRequestEventToWait;              // 0x20
        void* pHeader;                          // 0x28
        volatile unsigned int PendingRequests;  // 0x30
        unsigned int uiRefCount;                // 0x34
        unsigned int uiCreationFrame;           // 0x38
        unsigned char uiMinLOD;                 // 0x3c
        unsigned char uiDegradeLevel;           // 0x3d
        unsigned char usDesiredDegradeLevel;    // 0x3e
        unsigned char usFlags;                  // 0x3f
    };

    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFirstMip);

    class Renderer
    {
    public:
        bool ReadStreamingTextureData(Texture* apTexture, BSTextureStreamer::Stream& arStream);
    };
}

bool BSGraphics::Renderer::ReadStreamingTextureData(BSGraphics::Texture* apTexture, BSTextureStreamer::Stream& arStream)
{
    unsigned int uifirstmip = 0;
    unsigned int uilastmip = 0;
    BSTextureStreamer::GetAvailableMipsFromStream(arStream, uifirstmip, uilastmip);

    if (uifirstmip < apTexture->uiDegradeLevel)
    {
        const unsigned int* puiSizes = 0;
        unsigned int uichunkcount = 0;
        BSTextureStreamer::GetChunkUncompressedSizesFromStream(arStream, puiSizes, uichunkcount);

        unsigned int uitotalsize = 0;
        if (uichunkcount != 0)
        {
            const unsigned int* puiChunk = puiSizes;
            size_t uichunksleft = uichunkcount;
            do
            {
                uitotalsize += *puiChunk;
                ++puiChunk;
            } while (--uichunksleft != 0);
        }

        if (MemoryManager_Instance_uiinitFence_global != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer_global, &MemoryManager_Instance_uiinitFence_global);

        unsigned char* pucA = (unsigned char*)MemoryManager_Instance_cbuffer_global.Allocate(uitotalsize, 0, false);

        BSTextureStreamer::ReadMipsToTexture(arStream, pucA);
        BSGraphics::LoadTextureData(apTexture, (const char*)pucA, uitotalsize, uifirstmip);

        if (MemoryManager_Instance_uiinitFence_global != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer_global, &MemoryManager_Instance_uiinitFence_global);

        MemoryManager_Instance_cbuffer_global.Deallocate(pucA, false);
        return true;
    }
    return false;
}
}   // namespace ns_BSGraphics_Renderer_ReadStreamingTextureData

// @f4 0x141d35c00
namespace ns_BSGraphics_Renderer_Create3DTextureFrom2D_BSResourceNiBinaryStream {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSGraphics_pDevice;

// Callees.  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* a_buffer, unsigned* a_fence);
void* MemoryManager_Allocate(void* a_buffer, unsigned __int64 a_size, unsigned int a_align, bool a_clear);
void* MemoryManager_Instance();
void* MemoryManager_GetThreadScrapHeap(void* a_manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* a_heap, unsigned __int64 a_size, unsigned int a_align);
void ScrapHeap_Deallocate(void* a_heap, void* a_memory);
void MemoryManager_Deallocate(void* a_buffer, void* a_memory, bool a_clear);
void* BSGraphics_ResourceCache_BSGraphics_Texture_Get(void* a_cache);
void BSGraphics_GetSurfaceInfo(unsigned int a_width, unsigned int a_height, int a_format, unsigned int* a_slicePitch, unsigned int* a_pitch);

// Stream vtable order and buffer info.  // src: PDB 1.10.155
struct NiBinaryStream
{
    struct BufferInfo
    {
        void* pvBuffer;                     // 00
        unsigned __int64 uiTotalSize;       // 08
        unsigned __int64 uiBufferAllocSize; // 10
        unsigned __int64 uiBufferReadSize;  // 18
        unsigned __int64 uiBufferPos;       // 20
        unsigned __int64 uiStreamPos;       // 28
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 a_offset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& a_info);
    virtual unsigned __int64 DoRead(void* a_buffer, unsigned __int64 a_bytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;  // 08
};
struct BSResourceNiBinaryStream : NiBinaryStream
{
};

struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;         // 00
    unsigned int SysMemPitch;    // 08
    unsigned int SysMemSlicePitch; // 0c
};
struct D3D11_TEXTURE3D_DESC
{
    unsigned int Width;          // 00
    unsigned int Height;         // 04
    unsigned int Depth;          // 08
    unsigned int MipLevels;      // 0c
    int Format;                  // 10
    unsigned int Usage;          // 14
    unsigned int BindFlags;      // 18
    unsigned int CPUAccessFlags; // 1c
    unsigned int MiscFlags;      // 20
};
struct D3D11_SRV_Header
{
    int Format;                  // 00
    unsigned int ViewDimension;  // 04
};
union D3D11_SRV_Head
{
    D3D11_SRV_Header Fields;
    unsigned __int64 Qword;
};
union D3D11_SRV_Body
{
    unsigned int Texture3D[4];   // 00
    unsigned __int64 Qword[2];   // 00
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC
{
    D3D11_SRV_Head Head;         // 00
    D3D11_SRV_Body Body;         // 08
};

struct UnknownVtbl
{
    void* reserved[2];
    void (*Release)(void* a_self);  // 10
};
struct Unknown
{
    UnknownVtbl* vtbl;
};
struct DeviceVtbl
{
    void* reserved[6];
    void (*CreateTexture3D)(void* a_self, void* a_desc, void* a_data, void** a_out);       // 30
    void (*CreateShaderResourceView)(void* a_self, void* a_texture, void* a_desc, void** a_out); // 38
};
struct D3DDevice
{
    DeviceVtbl* vtbl;
};

namespace BSGraphics
{
class Texture;
}

struct BSD3DResourceCreator
{
    char reserved[0x50];
    void* TextureCache;  // 50
};

namespace BSGraphics
{
class Renderer
{
public:
    bool bSkipNextPresent;                 // 00
    char reserved0[7];
    void* ResetRenderTargets;              // 08
    struct RendererData
    {
        char reserved[8];
        BSD3DResourceCreator* D3DResourceCreator; // 08
    } Data;                                // 10

    Texture* Create3DTextureFrom2D(BSResourceNiBinaryStream& arStream);
};
} // namespace BSGraphics

namespace BSGraphics
{
class Texture
{
public:
    void* pSRView;                 // 00
    void* pTexture2D;              // 08
    char reserved[0x24];           // 10
    unsigned int uiRefCount;       // 34
    char reserved2[4];             // 38
    unsigned char uiMinLOD;        // 3c
};
} // namespace BSGraphics

// src: PC_PDB_2019 0x141d35c00
BSGraphics::Texture* BSGraphics::Renderer::Create3DTextureFrom2D(BSResourceNiBinaryStream& arStream)
{
    void* texture3D;
    NiBinaryStream::BufferInfo kfileinfo;
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    D3D11_TEXTURE3D_DESC desc;
    D3D11_SUBRESOURCE_DATA srd;
    unsigned __int64 nil = 0;
    kfileinfo.pvBuffer = (void*)nil;
    kfileinfo.uiTotalSize = nil;
    kfileinfo.uiBufferAllocSize = nil;
    kfileinfo.uiBufferReadSize = nil;
    kfileinfo.uiBufferPos = nil;
    kfileinfo.uiStreamPos = nil;
    arStream.GetBufferInfo(kfileinfo);

    unsigned int uiTotalSize = (unsigned int)kfileinfo.uiTotalSize;
    Texture* result = nullptr;
    if (uiTotalSize != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* data = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiTotalSize, 0, false);
        arStream.m_uiAbsoluteCurrentPos += arStream.DoRead(data, uiTotalSize);

        unsigned int flags = *(unsigned int*)((char*)data + 0x50);
        bool dxt = (flags & 4) != 0 && *(unsigned int*)((char*)data + 0x54) == 0x30315844;

        if ((flags & 0x40) != 0 &&
            *(unsigned int*)((char*)data + 0x58) == 24 &&
            *(unsigned int*)((char*)data + 0x10) == 256 &&
            *(unsigned int*)((char*)data + 0xc) == 16)
        {
            desc.Depth = 16;
            desc.Width = 16;
            desc.Height = 16;
            desc.MipLevels = 1;
            desc.Format = 28;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = (unsigned int)nil;

            void* instance = MemoryManager_Instance();
            void* heap = MemoryManager_GetThreadScrapHeap(instance);
            void* scratch = ScrapHeap_Allocate_u_int64_u_int64(heap, 0x4000, 8);

            unsigned int offset = 0x80 + (dxt ? 0x14 : 0);
            unsigned char* src = (unsigned char*)data + offset;
            unsigned char* dstBase = (unsigned char*)scratch;
            for (__int64 layer = 16; layer != 0; --layer)
            {
                unsigned char* dst = dstBase;
                for (__int64 row = 16; row != 0; --row)
                {
                    for (__int64 pixel = 4; pixel != 0; --pixel)
                    {
                        dst[2] = src[0];
                        dst[1] = src[1];
                        unsigned char red0 = src[2];
                        dst[3] = 0;
                        dst[0] = red0;
                        dst[6] = src[3];
                        dst[5] = src[4];
                        unsigned char red1 = src[5];
                        dst[7] = 0;
                        dst[4] = red1;
                        dst[10] = src[6];
                        dst[9] = src[7];
                        unsigned char red2 = src[8];
                        dst[11] = 0;
                        dst[8] = red2;
                        dst[14] = src[9];
                        dst[13] = src[10];
                        unsigned char red3 = src[11];
                        dst[15] = 0;
                        dst[12] = red3;
                        dst += 16;
                        src += 12;
                    }
                    dst += 960;
                }
                dstBase += 64;
            }

            srd.pSysMem = scratch;
            srd.SysMemPitch = (unsigned int)nil;
            srd.SysMemSlicePitch = (unsigned int)nil;
            BSGraphics_GetSurfaceInfo(desc.Width, desc.Height, desc.Format, &srd.SysMemSlicePitch, &srd.SysMemPitch);

            D3DDevice* device = (D3DDevice*)BSGraphics_pDevice;
            device->vtbl->CreateTexture3D(device, &desc, &srd, &texture3D);

            memset(&srvDesc, 0, sizeof(srvDesc));
            srvDesc.Head.Fields.Format = 28;
            srvDesc.Head.Fields.ViewDimension = 8;
            srvDesc.Body.Texture3D[1] = 1;

            BSD3DResourceCreator* creator = Data.D3DResourceCreator;
            result = (Texture*)BSGraphics_ResourceCache_BSGraphics_Texture_Get(&creator->TextureCache);
            result->uiRefCount = 1;
            result->pTexture2D = (void*)nil;
            result->uiMinLOD = (unsigned char)nil;
            device = (D3DDevice*)BSGraphics_pDevice;
            device->vtbl->CreateShaderResourceView(device, texture3D, &srvDesc, (void**)&result->pSRView);
            ((Unknown*)texture3D)->vtbl->Release(texture3D);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* heap2 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
            ScrapHeap_Deallocate(heap2, scratch);
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);
    }
    return result;
}
}   // namespace ns_BSGraphics_Renderer_Create3DTextureFrom2D_BSResourceNiBinaryStream

// @f4 0x141d35f40
namespace ns_BSGraphics_Renderer_LoadUpgradeTextureDataFromStream {
struct NiBinaryStream
{
    struct BufferInfo
    {
        void* pBuffer;
        unsigned __int64 uiSize;
        unsigned __int64 uiPos;
        unsigned __int64 uiUnk18;
        unsigned __int64 uiUnk20;
        unsigned __int64 uiUnk28;

        BufferInfo()
            : pBuffer(0), uiSize(0), uiPos(0), uiUnk18(0), uiUnk20(0), uiUnk28(0)
        {
        }
    };

    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual unsigned __int64 DoRead(void* apvBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apvBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apvBuffer, auiBytes);
        uiCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 uiCurrentPos;
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;
    void* pBuffer;
    unsigned __int64 uiStreamPos;
    unsigned int eLastError;
};

struct DdsPixelFormat
{
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwFourCC;
    unsigned int dwRGBBitCount;
    unsigned int dwRBitMask;
    unsigned int dwGBitMask;
    unsigned int dwBBitMask;
    unsigned int dwABitMask;
};

struct DdsHeader
{
    unsigned int dwMagic;
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int dwPitchOrLinearSize;
    unsigned int dwDepth;
    unsigned int dwMipMapCount;
    unsigned int dwReserved1[11];
    DdsPixelFormat ddspf;
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
    unsigned int dwReserved2;
};

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;
        void* pTexture2D;
        void* pUAView;
        void* pStreamData;
        void* pRequestEventToWait;
        unsigned char Header[8];
        unsigned int PendingRequests;
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD;
        unsigned char uiDegradeLevel;
        unsigned char usDesiredDegradeLevel;
        unsigned char usFlags;
    };

    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiDataSize, unsigned int auiDesiredDegradeLevel);

    class Renderer
    {
    public:
        void LoadUpgradeTextureDataFromStream(Texture* apTexture, BSResourceNiBinaryStream* apStream);
    };
}

extern "C" unsigned __int64 BSGraphics_uiTextureMemoryUpgradeLimit;
extern "C" unsigned __int64 BSGraphics_uiTotalTextureMemory;

// src: PC_PDB_2019 0x141d35f40
void BSGraphics::Renderer::LoadUpgradeTextureDataFromStream(BSGraphics::Texture* apTexture, BSResourceNiBinaryStream* apStream)
{
    if (!apStream)
        return;

    if ((apTexture->usFlags & 1) == 0)
        return;

    if ((apTexture->usFlags & 2) != 0)
        return;

    if (apTexture->uiDegradeLevel <= apTexture->usDesiredDegradeLevel)
        return;

    if (BSGraphics_uiTotalTextureMemory >= BSGraphics_uiTextureMemoryUpgradeLimit)
        return;

    NiBinaryStream::BufferInfo kfileinfo;
    apStream->GetBufferInfo(kfileinfo);

    unsigned int uiSize = static_cast<unsigned int>(kfileinfo.uiSize);
    char* pBuffer = new char[uiSize];
    apStream->Read(pBuffer, uiSize);

    const DdsHeader* pHeader = reinterpret_cast<const DdsHeader*>(pBuffer);
    unsigned int uiPixelFormatFlags = pHeader->ddspf.dwFlags;
    bool bIsDX10 = ((uiPixelFormatFlags & 4) != 0 && pHeader->ddspf.dwFourCC == 0x30315844);
    if ((uiPixelFormatFlags & 4) != 0 && pHeader->ddspf.dwFourCC == 0x30315844)
        bIsDX10 = true;

    unsigned int uiHeaderOffset = 0x80 + (bIsDX10 ? 0x14 : 0);
    BSGraphics::LoadTextureData(
        apTexture,
        pBuffer + uiHeaderOffset,
        uiSize - uiHeaderOffset,
        static_cast<unsigned int>(apTexture->usDesiredDegradeLevel));

    delete[] pBuffer;
}
}   // namespace ns_BSGraphics_Renderer_LoadUpgradeTextureDataFromStream

// @f4 0x141d36060
namespace ns_BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Source;

void BSTextureStreamer_GetAvailableMipsFromStream(Source* source, uint32_t* first, uint32_t* last);
void BSTextureStreamer_GetChunkUncompressedSizesFromStream(Source* source, uint32_t** sizes, uint32_t* count);
void BSTextureStreamer_ReadMipsToTexture(Source* source, void* buffer);

struct Target
{
    char pad00[0x2c];
    uint8_t levelCount;         // 0x2c
};

void BSGraphics_LoadTextureDataToArraySlice(Target* target, void* data, uint32_t size, uint32_t flags);

struct Loader
{
    bool BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(Target* target, Source* source, uint32_t flags);
};

bool Loader::BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(Target* target, Source* source, uint32_t flags)
{
    uint32_t first = 0;
    uint32_t last = 0;
    BSTextureStreamer_GetAvailableMipsFromStream(source, &first, &last);
    if (first != 0 || last != target->levelCount - 1)
        return false;
    uint32_t* sizes = 0;
    uint32_t count = 0;
    BSTextureStreamer_GetChunkUncompressedSizesFromStream(source, &sizes, &count);
    uint32_t total = 0;
    for (uint32_t i = 0; i < count; ++i)
        total += sizes[i];
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* buffer = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(total, 0, false);
    BSTextureStreamer_ReadMipsToTexture(source, buffer);
    BSGraphics_LoadTextureDataToArraySlice(target, buffer, total, flags);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(buffer, false);
    return true;
}
}   // namespace ns_BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice

// @f4 0x141d36190
namespace ns_BSGraphics_Renderer_ReadTextureDataToAraySlice {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// What a stream reports about itself; only the size is used here.
struct StreamInfo
{
    uint64_t unk00;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    StreamInfo() : unk00(0), size(0), unk10(0), unk18(0), unk20(0), unk28(0)
    {
    }
};

struct Stream
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetInfo(StreamInfo* info);
    virtual uint64_t ReadBytes(void* buffer, uint64_t size);

    uint64_t position;
};

// DDS pixel format block.
struct DDSPixelFormat
{
    uint32_t size;
    uint32_t flags;
    uint32_t fourCC;
    uint32_t bitCount;
    uint32_t redMask;
    uint32_t greenMask;
    uint32_t blueMask;
    uint32_t alphaMask;
};

// A DDS file as it sits in memory: the magic number followed by the header.
struct DDSFile
{
    uint32_t magic;
    uint32_t headerSize;
    uint32_t headerFlags;
    uint32_t height;
    uint32_t width;
    uint32_t pitch;
    uint32_t depth;
    uint32_t mipMapCount;
    uint32_t reserved1[11];
    DDSPixelFormat pixelFormat;
    uint32_t caps;
    uint32_t caps2;
};

// Compact texture description.
struct TextureDesc
{
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t isCubemap;
    uint8_t unk07;
};

struct TextureTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    TextureDesc desc;
};

uint8_t BSGraphics_GetDXGIFormat(const DDSPixelFormat* pixelFormat);
uint8_t DirectX_IsSRGB(uint8_t format);
void BSGraphics_Renderer_SetSRGB(TextureDesc* desc, uint8_t format);
bool BSGraphics_LoadTextureDataToArraySlice(TextureTarget* target, const uint8_t* data, uint32_t size, uint32_t flags);

// Reads a whole DDS stream, checks it against the target's description and loads its pixel data.
bool BSGraphics_Renderer_ReadTextureDataToAraySlice(void* context, Stream* stream, TextureTarget* target, uint32_t flags, TextureDesc* fileDesc)
{
    StreamInfo info;
    stream->GetInfo(&info);
    const uint32_t size = (uint32_t)info.size;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint8_t* buffer = (uint8_t*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    stream->position += stream->ReadBytes(buffer, size);

    const DDSFile* file = (const DDSFile*)buffer;
    const bool isDX10 = (file->pixelFormat.flags & 4) && file->pixelFormat.fourCC == 0x30315844;
    const uint32_t dataOffset = 0x80 + (isDX10 ? 0x14 : 0);
    const uint8_t* data = buffer + dataOffset;
    const uint32_t isCubemap = (file->caps2 >> 9) & 1;
    const uint32_t mipMapCount = file->mipMapCount;
    const uint8_t format = BSGraphics_GetDXGIFormat(&file->pixelFormat);

    const uint32_t height = file->height;
    TextureDesc desc;
    desc.width = (uint16_t)file->width;
    desc.format = format;
    desc.height = (uint16_t)height;
    desc.mipCount = mipMapCount < 1 ? 1 : (uint8_t)mipMapCount;
    desc.isCubemap = (uint8_t)isCubemap;
    desc.unk07 = 0;
    BSGraphics_Renderer_SetSRGB(&desc, DirectX_IsSRGB(target->desc.format));

    bool result = desc.height == target->desc.height
        && desc.width == target->desc.width
        && desc.format == target->desc.format
        && desc.isCubemap == target->desc.isCubemap
        && desc.mipCount >= target->desc.mipCount;
    if (fileDesc)
    {
        *fileDesc = desc;
        fileDesc->unk07 = 0;
    }
    if (result)
        result = BSGraphics_LoadTextureDataToArraySlice(target, data, size - dataOffset, flags);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    return result;
}
}   // namespace ns_BSGraphics_Renderer_ReadTextureDataToAraySlice

// @f4 0x141d363a0
namespace ns_BSGraphics_Renderer_CanTextureDegrade {
extern uint8_t BSGraphics_bEnableDegrades;

bool BSGraphics_Renderer_CanTextureDegrade(const void *unused, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint32_t enabled = *reinterpret_cast<const uint8_t *>(bytes + 0x3f) & 1;
  if (enabled <= 0 || !BSGraphics_bEnableDegrades) {
    return false;
  }
  uint16_t first = *reinterpret_cast<const uint16_t *>(bytes + 0x28);
  uint16_t second = *reinterpret_cast<const uint16_t *>(bytes + 0x2a);
  if (first < 0x200 && second < 0x200) {
    return false;
  }
  if (*reinterpret_cast<const uint8_t *>(bytes + 0x2c) == 1 ||
      (*reinterpret_cast<const uint8_t *>(bytes + 0x2e) & 1)) {
    return false;
  }
  return true;
}
}   // namespace ns_BSGraphics_Renderer_CanTextureDegrade

// @f4 0x141d363e0
namespace ns_BSGraphics_Renderer_SetDegradesEnabled {
extern uint8_t BSGraphics_bEnableDegrades;

struct Object
{
    void BSGraphics_Renderer_SetDegradesEnabled(uint8_t value);
};

// Sets the global value.
void Object::BSGraphics_Renderer_SetDegradesEnabled(uint8_t value)
{
    BSGraphics_bEnableDegrades = value;
}
}   // namespace ns_BSGraphics_Renderer_SetDegradesEnabled

// @f4 0x141d363f0
namespace ns_BSGraphics_Renderer_TextureUpgrade {
// An object with a byte flag at +0x3e.
struct FlaggedObject
{
	void* m_unk00;           // 00
	void* m_unk08;           // 08
	void* m_unk10;           // 10
	void* m_unk18;           // 18
	void* m_unk20;           // 20
	void* m_unk28;           // 28
	void* m_unk30;           // 30
	unsigned int m_unk38;    // 38
	unsigned short m_unk3C;  // 3c
	bool m_flag;             // 3e
};

// Callback: hands the object back through the fifth argument, sets its flag from the third, and reports success.
bool BSGraphics_Renderer_TextureUpgrade(void* a_context, FlaggedObject* a_object, bool a_flag, void* a_unused,
	FlaggedObject** a_result)
{
	*a_result = a_object;
	a_object->m_flag = a_flag;
	return true;
}
}   // namespace ns_BSGraphics_Renderer_TextureUpgrade

// @f4 0x141d36410
namespace ns_BSGraphics_Renderer_StreamingTextureUpgrade {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
struct StreamingDesc {
  unsigned pad00;
  unsigned char dataFileIndex, chunkCount;
  unsigned short pad06;
  ChunkDesc chunks[1];
};
} // namespace BSTextureStreamer
namespace BSGraphics {
class Texture {
public:
  char pad00[0x18];
  BSTextureStreamer::StreamingDesc *pStreamDesc;
  char pad20[0x3d - 0x20];
  unsigned char mipCount;
  char pad3e;
  unsigned char flags;
};
class Renderer {
public:
  bool StreamingTextureUpgrade(Texture *apTexture, unsigned auiDegradeLevel, bool abForce, Texture *&apNewTexture,
                               BSTextureStreamer::ChunkDesc *apChunkOutA,
                               BSTextureStreamer::ChunkReadDesc &arOutDesc);
};
} // namespace BSGraphics
extern unsigned __int64 BSGraphics_uiTotalTextureMemory;
extern unsigned __int64 BSGraphics_uiTextureMemoryUpgradeLimit;

// src: PC_PDB_2019 0x141d36410
bool BSGraphics::Renderer::StreamingTextureUpgrade(Texture *apTexture, unsigned auiDegradeLevel, bool abForce,
                                                   Texture *&apNewTexture, BSTextureStreamer::ChunkDesc *apChunkOutA,
                                                   BSTextureStreamer::ChunkReadDesc &arOutDesc) {
  bool bUpgraded = false;
  BSTextureStreamer::StreamingDesc *pDesc = apTexture->pStreamDesc;
  if (pDesc && (apTexture->flags & 1) && !(apTexture->flags & 2) && apTexture->mipCount > auiDegradeLevel &&
      BSGraphics_uiTotalTextureMemory < BSGraphics_uiTextureMemoryUpgradeLimit) {
    const BSTextureStreamer::ChunkDesc *pChunks = pDesc->chunks;
    unsigned *pSizes = reinterpret_cast<unsigned *>(&apTexture->pStreamDesc->chunks[apTexture->pStreamDesc->chunkCount]);
    unsigned chunkCount = pDesc->chunkCount;
    unsigned first = 0;
    while (pChunks[first].last < auiDegradeLevel && first < chunkCount)
      ++first;
    if (first < chunkCount) {
      unsigned last = chunkCount - 1;
      bUpgraded = true;
      while (pChunks[last].first >= static_cast<unsigned>(apTexture->mipCount) && last > first)
        --last;
      memcpy_s(apChunkOutA, chunkCount * sizeof(BSTextureStreamer::ChunkDesc), pChunks,
               chunkCount * sizeof(BSTextureStreamer::ChunkDesc));
      memcpy_s(arOutDesc.pSizes, chunkCount * sizeof(unsigned), pSizes, chunkCount * sizeof(unsigned));
      arOutDesc.pBuffer = 0;
      arOutDesc.chunkCount = chunkCount;
      arOutDesc.dataFileIndex = apTexture->pStreamDesc->dataFileIndex;
      arOutDesc.firstChunk = first;
      arOutDesc.lastChunk = last;
    }
  }
  apNewTexture = apTexture;
  return bUpgraded;
}
}   // namespace ns_BSGraphics_Renderer_StreamingTextureUpgrade

// @f4 0x141d36580
namespace ns_BSGraphics_Renderer_FinishStreamingTextureUpgrade {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_FinishStreamingTextureUpgrade()
{
}
}   // namespace ns_BSGraphics_Renderer_FinishStreamingTextureUpgrade

// @f4 0x141d36590
namespace ns_BSGraphics_Renderer_TextureDegrade {
extern "C" void* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_AddDeferredTextureCopy(void* self, void* a, uint32_t b, uint32_t c);

struct Obj {
    uint8_t unk00[0x3D];
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
};

extern "C" Obj* BSGraphics_Renderer_TextureDegrade(Obj* self, Obj* obj, uint32_t value)
{
    if (obj->unk3D < value && (obj->unk3F & 1) && !(obj->unk3F & 2)) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSGraphics_pData) + 8);
        BSD3DResourceCreator_AddDeferredTextureCopy(p, obj, value, 0);
        obj->unk3F &= 2;
    }
    return obj;
}
}   // namespace ns_BSGraphics_Renderer_TextureDegrade

// @f4 0x141d365e0
namespace ns_BSGraphics_BitsPerPixel {
// Returns the number of bits per pixel of a DXGI format, or 0 for an unknown one.
size_t BSGraphics_BitsPerPixel(int format)
{
    switch (format) {
    case 1:
    case 2:
    case 3:
    case 4:
        return 128;

    case 5:
    case 6:
    case 7:
    case 8:
        return 96;

    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        return 64;

    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 67:
    case 68:
    case 69:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
        return 32;

    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 85:
    case 86:
        return 16;

    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 82:
    case 83:
    case 84:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
        return 8;

    case 66:
        return 1;

    case 70:
    case 71:
    case 72:
    case 79:
    case 80:
    case 81:
        return 4;
    default:
        return 0;
    }
}
}   // namespace ns_BSGraphics_BitsPerPixel

// @f4 0x141d366d0
namespace ns_BSGraphics_GetMipSizes {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace BSGraphics {
struct TextureHeader {
    unsigned short uiHeight;
    unsigned short uiWidth;
    unsigned char uiMipCount;
    unsigned char uiFormat;
    unsigned char uiFlags;
    unsigned char uiTilemode;
};
unsigned int BitsPerPixel(DXGI_FORMAT);

// src: PC_PDB_2019 0x141d366d0
void GetMipSizes(unsigned int* apOutSizes, TextureHeader const& aHeader)
{
    unsigned char compressed = 0;
    unsigned int blockSize = 0;
    switch (aHeader.uiFormat) {
    case 0x46: case 0x47: case 0x48:
    case 0x4f: case 0x50: case 0x51:
        blockSize = 8; compressed = 1; break;
    case 0x49: case 0x4a: case 0x4b:
    case 0x4c: case 0x4d: case 0x4e:
    case 0x52: case 0x53: case 0x54:
    case 0x5e: case 0x5f: case 0x60: case 0x61: case 0x62: case 0x63:
        blockSize = 16; compressed = 1; break;
    case 0x55: case 0x56: case 0x57:
    case 0x58: case 0x59: case 0x5a:
    case 0x5b: case 0x5c: case 0x5d:
        break;
    }
    unsigned int width = aHeader.uiWidth;
    unsigned int height = aHeader.uiHeight;
    unsigned int i = 0;
    unsigned int minimum = i + 1;
    while (i < aHeader.uiMipCount) {
        unsigned int rowSize, numRows;
        if (compressed) {
            unsigned int w = 0;
            if (width) { w = (width + 3) >> 2; if (w < minimum) w = minimum; }
            unsigned int h = 0;
            if (height) { h = (height + 3) >> 2; if (h < minimum) h = minimum; }
            rowSize = w * blockSize;
            numRows = h;
        } else {
            rowSize = (BitsPerPixel((DXGI_FORMAT)aHeader.uiFormat) * width + 7) >> 3;
            numRows = height;
        }
        unsigned int size = numRows * rowSize;
        width >>= 1; if (width < minimum) width = minimum;
        height >>= 1;
        apOutSizes[i] = size;
        if (height < minimum) height = minimum;
        ++i;
    }
}
}
}   // namespace ns_BSGraphics_GetMipSizes

// @f4 0x141d36800
namespace ns_BSGraphics_GetChunkSizes {
struct BSGraphics_GetChunkSizes_Entry
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
    uint8_t  unk10[8];
};

// Reasoned: gathers the value of each entry.
void BSGraphics_GetChunkSizes(uint32_t* out, const BSGraphics_GetChunkSizes_Entry* entries, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        out[i] = entries[i].value;
}
}   // namespace ns_BSGraphics_GetChunkSizes

// @f4 0x141d36830
namespace ns_BSGraphics_CanDegrade {
extern bool BSGraphics_bEnableDegrades;

bool BSGraphics_CanDegrade(uint32_t width, uint32_t height, uint32_t mode, uint32_t format)
{
    if (!BSGraphics_bEnableDegrades)
        return false;
    if (height < 0x200 && width < 0x200)
        return false;
    if (mode == 1)
        return false;
    if (format != 6)
        return true;
    return false;
}
}   // namespace ns_BSGraphics_CanDegrade

// @f4 0x141d36860
namespace ns_BSGraphics_MakeSRGB {
namespace BSGraphics
{
    // src: PC_PDB_2019 0x141d36860
    DXGI_FORMAT MakeSRGB(DXGI_FORMAT aeFormat)
    {
        switch (aeFormat)
        {
        case 0x57:
            return static_cast<DXGI_FORMAT>(91);
        case 0x1B:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1C:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1E:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1F:
            return static_cast<DXGI_FORMAT>(29);
        case 0x20:
            return static_cast<DXGI_FORMAT>(29);
        case 0x58:
            return static_cast<DXGI_FORMAT>(93);
        case 0x46:
            return static_cast<DXGI_FORMAT>(72);
        case 0x47:
            return static_cast<DXGI_FORMAT>(72);
        case 0x49:
            return static_cast<DXGI_FORMAT>(75);
        case 0x4A:
            return static_cast<DXGI_FORMAT>(75);
        case 0x4C:
            return static_cast<DXGI_FORMAT>(78);
        case 0x4D:
            return static_cast<DXGI_FORMAT>(78);
        case 0x61:
            return static_cast<DXGI_FORMAT>(99);
        case 0x62:
            return static_cast<DXGI_FORMAT>(99);
        default:
            return aeFormat;
        }
    }
}
}   // namespace ns_BSGraphics_MakeSRGB

// @f4 0x141d36930
#pragma push_macro("FOUR_CC")
namespace ns_BSGraphics_GetDXGIFormat {
enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R32G32_FLOAT = 16,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R16G16_UNORM = 35,
    DXGI_FORMAT_R32_FLOAT = 41,
    DXGI_FORMAT_R16_FLOAT = 54,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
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
};

struct DdsPixelFormat {
    unsigned size, flags, fourCC, rgbBitCount;
    unsigned redMask, greenMask, blueMask, alphaMask;

    bool masks(unsigned red, unsigned green, unsigned blue, unsigned alpha) const {
        return redMask == red && greenMask == green && blueMask == blue && alphaMask == alpha;
    }
};

#define FOUR_CC(a,b,c,d) (unsigned(a) | (unsigned(b) << 8) | (unsigned(c) << 16) | (unsigned(d) << 24))

// src: REASONED from the DDS pixel masks and the returned DXGI formats
DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& pixel) {
    if (pixel.flags & 0x40) {
        switch (pixel.rgbBitCount) {
        case 32:
            if (pixel.masks(0xff, 0xff00, 0xff0000, 0xff000000))
                return DXGI_FORMAT_R8G8B8A8_UNORM;
            if (pixel.masks(0xff0000, 0xff00, 0xff, 0xff000000))
                return DXGI_FORMAT_B8G8R8A8_UNORM;
            if (pixel.masks(0xff0000, 0xff00, 0xff, 0))
                return DXGI_FORMAT_B8G8R8X8_UNORM;
            if (pixel.masks(0x3ff00000, 0xffc00, 0x3ff, 0xc0000000))
                return DXGI_FORMAT_R10G10B10A2_UNORM;
            if (pixel.masks(0xffff, 0xffff0000, 0, 0))
                return DXGI_FORMAT_R16G16_UNORM;
            if (pixel.masks(0xffffffff, 0, 0, 0))
                return DXGI_FORMAT_R32_FLOAT;
            break;
        case 16:
            if (pixel.masks(0x7c00, 0x3e0, 0x1f, 0x8000))
                return DXGI_FORMAT_B5G5R5A1_UNORM;
            if (pixel.masks(0xf800, 0x7e0, 0x1f, 0))
                return DXGI_FORMAT_B5G6R5_UNORM;
            break;
        }
    } else if (pixel.flags & 4) {
        if (pixel.fourCC == FOUR_CC('D','X','T','1')) return DXGI_FORMAT_BC1_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','3')) return DXGI_FORMAT_BC2_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','5')) return DXGI_FORMAT_BC3_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','2')) return DXGI_FORMAT_BC2_UNORM;
        if (pixel.fourCC == FOUR_CC('D','X','T','4')) return DXGI_FORMAT_BC3_UNORM;
        if (pixel.fourCC == FOUR_CC('A','T','I','1')) return DXGI_FORMAT_BC4_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','4','U')) return DXGI_FORMAT_BC4_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','4','S')) return DXGI_FORMAT_BC4_SNORM;
        if (pixel.fourCC == FOUR_CC('A','T','I','2')) return DXGI_FORMAT_BC5_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','5','U')) return DXGI_FORMAT_BC5_UNORM;
        if (pixel.fourCC == FOUR_CC('B','C','5','S')) return DXGI_FORMAT_BC5_SNORM;
        if (pixel.fourCC == FOUR_CC('R','G','B','G')) return DXGI_FORMAT_R8G8_B8G8_UNORM;
        if (pixel.fourCC == FOUR_CC('G','R','G','B')) return DXGI_FORMAT_G8R8_G8B8_UNORM;
        switch (pixel.fourCC) {
        case 36: return DXGI_FORMAT_R16G16B16A16_UNORM;
        case 110: return DXGI_FORMAT_R16G16B16A16_SNORM;
        case 111: return DXGI_FORMAT_R16_FLOAT;
        case 112: return DXGI_FORMAT_R16G16_FLOAT;
        case 113: return DXGI_FORMAT_R16G16B16A16_FLOAT;
        case 114: return DXGI_FORMAT_R32_FLOAT;
        case 115: return DXGI_FORMAT_R32G32_FLOAT;
        case 116: return DXGI_FORMAT_R32G32B32A32_FLOAT;
        }
    } else if (pixel.flags & 0x20000) {
        return DXGI_FORMAT_R8_UNORM;
    }
    return DXGI_FORMAT_UNKNOWN;
}
}   // namespace ns_BSGraphics_GetDXGIFormat
#pragma pop_macro("FOUR_CC")

// @f4 0x141d36c10
namespace ns_BSGraphics_GetSurfaceInfo {
namespace BSGraphics
{
unsigned int BitsPerPixel(DXGI_FORMAT aeFormat);

// src: PC_PDB_2019 0x141d36c10
void GetSurfaceInfo(unsigned int auiWidth, unsigned int auiHeight, DXGI_FORMAT aeFormat, unsigned int* apNumBytesOut, unsigned int* apRowBytesOut)
{
    unsigned int numBytes = 0;
    unsigned int rowBytes = 0;
    unsigned int numRows = 0;

    bool bc = false;
    bool packed = false;
    unsigned int bcnumBytesPerBlock;
    switch (aeFormat)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
        bc = true;
        bcnumBytesPerBlock = 8;
        break;
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        bc = true;
        bcnumBytesPerBlock = 16;
        break;
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
        packed = true;
        break;
    }

    if (bc)
    {
        unsigned int numBlocksWide = 0;
        if (auiWidth > 0)
        {
            numBlocksWide = (auiWidth + 3) / 4;
            if (numBlocksWide < 1)
                numBlocksWide = 1;
        }
        unsigned int numBlocksHigh = 0;
        if (auiHeight > 0)
        {
            numBlocksHigh = (auiHeight + 3) / 4;
            if (numBlocksHigh < 1)
                numBlocksHigh = 1;
        }
        rowBytes = numBlocksWide * bcnumBytesPerBlock;
        numRows = numBlocksHigh;
    }
    else if (packed)
    {
        rowBytes = ((auiWidth + 1) >> 1) * 4;
        numRows = auiHeight;
    }
    else
    {
        unsigned int bpp = BitsPerPixel(aeFormat);
        rowBytes = (auiWidth * bpp + 7) / 8;
        numRows = auiHeight;
    }

    numBytes = rowBytes * numRows;
    *apNumBytesOut = numBytes;
    *apRowBytesOut = rowBytes;
}
}
}   // namespace ns_BSGraphics_GetSurfaceInfo

// @f4 0x141d36d00
namespace ns_BSGraphics_FillInitData {
// stand-in: the texture description stored with a texture archive record
struct BSTextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;     // DXGI_FORMAT
    uint8_t flags;      // bit 0: cube map
};

// stand-in: same layout as D3D11_SUBRESOURCE_DATA
struct BSTextureSubresource {
    const void* sysMem;
    uint32_t sysMemPitch;
    uint32_t sysMemSlicePitch;
};

uint32_t BSGraphics_BitsPerPixel(uint32_t format);

// fills one subresource record per face and mip level, starting at the given mip level
void BSGraphics_FillInitData(const BSTextureHeader* header, uint32_t firstMip, const uint8_t* data, uint32_t size, BSTextureSubresource* initData)
{
    uint32_t width = header->width >> firstMip;
    uint32_t height = header->height >> firstMip;
    uint32_t arraySize = (header->flags & 1) ? 6 : 1;
    uint32_t mipCount = header->mipCount - firstMip;
    const uint8_t* end = data + size;
    const uint8_t* srcBits = data;
    uint32_t index = 0;
    for (uint32_t j = 0; j < arraySize; j++) {
        uint32_t w = width;
        uint32_t h = height;
        for (uint32_t i = 0; i < mipCount; i++) {
            uint32_t bytesPerBlock = 0;
            bool packed = false;
            switch (header->format) {
            case 70: case 71: case 72:  // BC1
            case 79: case 80: case 81:  // BC4
                bytesPerBlock = 8;
                break;
            case 73: case 74: case 75:  // BC2
            case 76: case 77: case 78:  // BC3
            case 82: case 83: case 84:  // BC5
            case 94: case 95: case 96:  // BC6H
            case 97: case 98: case 99:  // BC7
                bytesPerBlock = 16;
                break;
            case 68: case 69:           // R8G8_B8G8, G8R8_G8B8
                packed = true;
                break;
            }
            uint32_t rowBytes;
            uint32_t numRows;
            if (bytesPerBlock) {
                uint32_t blocksWide = 0;
                if (w > 0)
                    blocksWide = (w + 3) / 4 < 1 ? 1 : (w + 3) / 4;
                uint32_t blocksHigh = 0;
                if (h > 0)
                    blocksHigh = (h + 3) / 4 < 1 ? 1 : (h + 3) / 4;
                rowBytes = blocksWide * bytesPerBlock;
                numRows = blocksHigh;
            } else if (packed) {
                rowBytes = ((w + 1) >> 1) * 4;
                numRows = h;
            } else {
                rowBytes = (w * BSGraphics_BitsPerPixel(header->format) + 7) / 8;
                numRows = h;
            }
            uint32_t numBytes = rowBytes * numRows;
            initData[index].sysMem = srcBits;
            initData[index].sysMemPitch = rowBytes;
            initData[index].sysMemSlicePitch = numBytes;
            index++;
            srcBits = srcBits + numBytes <= end ? srcBits + numBytes : data;
            w >>= 1;
            if (w == 0)
                w = 1;
            h >>= 1;
            if (h == 0)
                h = 1;
        }
    }
}
}   // namespace ns_BSGraphics_FillInitData

// @f4 0x141d36f10
namespace ns_BSGraphics_CreateTexture {
struct NodePool;

// Owner of the node pool.
struct PoolOwner
{
    uint8_t pad00[0x90];
    NodePool* pool;  // 0x90
};

// Global system state; the pool owner sits at 0x08.
struct SystemState
{
    void* unk00;
    PoolOwner* owner;  // 0x08
};

extern SystemState* BSGraphics_pData;
extern uint32_t BSGraphics_gState_uiFrameCount;

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_5(NodePool* pool);
uint8_t BSGraphics_MakeSRGB(uint8_t flags);

// Key a node is created for.
struct NodeKey
{
    uint32_t id;
    uint8_t type;      // 0x04
    uint8_t flags;     // 0x05
    uint8_t extra;     // 0x06
    uint8_t pending;   // 0x07

    NodeKey() : id(0), type(0), flags(0), extra(0), pending(0) {}
};

// Pooled node.
struct Node
{
    Node* next;
    Node* previous;   // 0x08
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    NodeKey key;      // 0x28
    uint32_t count30;
    uint32_t state;   // 0x34
    uint32_t serial;  // 0x38
    union
    {
        uint32_t status;  // 0x3c
        struct
        {
            uint8_t active;  // 0x3c
            uint8_t type;    // 0x3d
        };
    };

    Node()
        : next(0), previous(0), data10(0), data18(0), data20(0), key(), count30(0), state(0), serial(BSGraphics_gState_uiFrameCount), status(0)
    {
    }
};

// Creates a node from the pool for the key, optionally adjusting its flags.
Node* BSGraphics_CreateTexture(const NodeKey* key, bool adjustFlags)
{
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_5(BSGraphics_pData->owner->pool);
    Node* node = memory ? new (memory) Node() : 0;
    node->state = 1;
    node->active = 0;
    node->type = key->type;
    node->key = *key;
    node->key.pending = 0;
    if (adjustFlags)
        node->key.flags = BSGraphics_MakeSRGB(node->key.flags);
    node->previous = 0;
    node->next = 0;
    return node;
}
}   // namespace ns_BSGraphics_CreateTexture

// @f4 0x141d36fd0
namespace ns_BSGraphics_RegisterD3DTexture {
extern long BSGraphics_uiTotalTextureCount;
extern uint64_t BSGraphics_uiTotalTextureMemory;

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
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc);
};

namespace BSGraphics {

struct TextureHeader {
    uint16_t usHeight;
    uint16_t usWidth;
    uint8_t ucMipLevels;
    uint8_t ucFormat;
    bool bCubeMap;
    uint8_t ucTileMode;
};

void GetMipSizes(unsigned int* apMipSizes, const TextureHeader& aHeader);

// src: PDB signature
void RegisterD3DTexture(ID3D11Texture2D* apTexture) {
    D3D11_TEXTURE2D_DESC desc;
    TextureHeader header;
    unsigned int uiMipSizes[20];

    _InterlockedIncrement(&BSGraphics_uiTotalTextureCount);

    apTexture->GetDesc(&desc);

    header.usWidth = static_cast<uint16_t>(desc.Width);
    uint8_t ucMipLevels = static_cast<uint8_t>(desc.MipLevels);
    header.usHeight = static_cast<uint16_t>(desc.Height);
    header.ucMipLevels = ucMipLevels;
    header.bCubeMap = false;
    header.ucTileMode = 0;
    header.ucFormat = static_cast<uint8_t>(desc.Format);

    GetMipSizes(uiMipSizes, header);

    uint32_t uiTotalSize = 0;
    for (uint32_t i = 0; i < ucMipLevels; ++i) {
        uiTotalSize += uiMipSizes[i];
    }

    BSGraphics_uiTotalTextureMemory += desc.ArraySize * uiTotalSize;
}

}
}   // namespace ns_BSGraphics_RegisterD3DTexture
