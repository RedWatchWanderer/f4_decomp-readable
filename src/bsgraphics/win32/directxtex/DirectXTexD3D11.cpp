// Functions of bsgraphics/win32/directxtex/DirectXTexD3D11 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <windows.h>

// @f4 0x141d48380
namespace ns_DirectX_Capture {
// Layout of the texture description passed to the capture routine.  // src: PDB 1.10.155
struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    unsigned int miscFlags;
    int format;
    int dimension;
};

enum TexDimension
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};

// One image of a scratch image.  // src: PDB 1.10.155
struct CaptureImage
{
    size_t width;
    size_t height;
    int format;
    int reservedFormatPad;
    size_t rowPitch;
    size_t slicePitch;
    unsigned char* pixels;
};

// The image collection; the leading bytes are its other members.  // src: PDB 1.10.155
struct ScratchImage
{
    char reserved0[0x50];
    void* memory;

    CaptureImage* GetImage(size_t level, size_t item, size_t slice) const;  // DirectX::ScratchImage::GetImage  // src: PDB 1.10.155
};

struct MappedSubresource
{
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

struct DeviceContext
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0;
    virtual void SetPrivateData() = 0;
    virtual void SetPrivateDataInterface() = 0;
    virtual void SetName() = 0;
    virtual void VSSetConstantBuffers() = 0;
    virtual void PSSetShaderResources() = 0;
    virtual void PSSetShader() = 0;
    virtual void PSSetSamplers() = 0;
    virtual void VSSetShader() = 0;
    virtual void DrawIndexed() = 0;
    virtual long Map(void* source, unsigned int subresource, int mapType, unsigned int flags, MappedSubresource* mapped) = 0;
    virtual void Unmap(void* source, unsigned int subresource) = 0;
};

extern "C" size_t DirectX_ComputeScanlines(int format, size_t height);  // DirectX::ComputeScanlines  // src: PDB 1.10.155

// Number of scanlines to copy for a given image height.  // src: PDB 1.10.155
static size_t ScanlineCount(int format, size_t height)
{
    switch (format)
    {
    case 0x46: case 0x47: case 0x48:
    case 0x49: case 0x4a: case 0x4b:
    case 0x4c: case 0x4d: case 0x4e:
    case 0x4f: case 0x50: case 0x51:
    case 0x52: case 0x53: case 0x54:
    case 0x5e: case 0x5f: case 0x60:
    case 0x61: case 0x62: case 0x63:
        return std::max<size_t>(1, (height + 3) / 4);
    default:
        return height;
    }
}

// DirectX::_Capture  // src: PDB 1.10.155
extern "C" long DirectX_Capture(DeviceContext* pContext, void* pSource, const TexMetadata& metadata, const ScratchImage& result)
{
    if (!pContext || !pSource || !result.memory)
        return (long)0x80004003;

    if (metadata.dimension == TEX_DIMENSION_TEXTURE3D)
    {
        size_t height = metadata.height;
        size_t depth = metadata.depth;

        for (size_t level = 0; level < metadata.mipLevels; ++level)
        {
            unsigned int dindex = (unsigned int)level + 0u * (unsigned int)metadata.mipLevels;

            MappedSubresource mapped;
            long hr = pContext->Map(pSource, dindex, 1, 0, &mapped);
            if (hr < 0)
                return hr;

            const unsigned char* pslice = (const unsigned char*)mapped.pData;
            if (!pslice)
            {
                pContext->Unmap(pSource, dindex);
                return (long)0x80004003;
            }

            size_t lines = DirectX_ComputeScanlines(metadata.format, height);

            for (size_t slice = 0; slice < depth; ++slice)
            {
                CaptureImage* img = result.GetImage(level, 0, slice);
                if (!img)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004005;
                }

                if (!img->pixels)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004003;
                }

                const unsigned char* sptr = pslice;
                unsigned char* dptr = img->pixels;
                for (size_t h = 0; h < lines; ++h)
                {
                    size_t msize = std::min<size_t>(img->rowPitch, mapped.RowPitch);
                    memcpy_s(dptr, img->rowPitch, sptr, msize);
                    sptr += mapped.RowPitch;
                    dptr += img->rowPitch;
                }

                pslice += mapped.DepthPitch;
            }

            pContext->Unmap(pSource, dindex);

            if (height > 1)
                height >>= 1;
            if (depth > 1)
                depth >>= 1;
        }
    }
    else
    {
        for (size_t item = 0; item < metadata.arraySize; ++item)
        {
            size_t height = metadata.height;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                unsigned int dindex = (unsigned int)level + (unsigned int)item * (unsigned int)metadata.mipLevels;

                MappedSubresource mapped;
                long hr = pContext->Map(pSource, dindex, 1, 0, &mapped);
                if (hr < 0)
                    return hr;

                CaptureImage* img = result.GetImage(level, item, 0);
                if (!img)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004005;
                }

                if (!img->pixels)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004003;
                }

                size_t lines = ScanlineCount(metadata.format, height);

                const unsigned char* sptr = (const unsigned char*)mapped.pData;
                unsigned char* dptr = img->pixels;
                for (size_t h = 0; h < lines; ++h)
                {
                    size_t msize = std::min<size_t>(img->rowPitch, mapped.RowPitch);
                    memcpy_s(dptr, img->rowPitch, sptr, msize);
                    sptr += mapped.RowPitch;
                    dptr += img->rowPitch;
                }

                pContext->Unmap(pSource, dindex);

                if (height > 1)
                    height >>= 1;
            }
        }
    }

    return 0;
}
}   // namespace ns_DirectX_Capture

// @f4 0x141d487d0
namespace ns_ScopedObject_ID3D11Resource_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_ID3D11Resource_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_ID3D11Resource_dtor

// @f4 0x141d48800
namespace ns_ScopedObject_ID3D11Texture1D_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_ID3D11Texture1D_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_ID3D11Texture1D_dtor

// @f4 0x141d48830
namespace ns_ScopedObject_ID3D11Texture2D_dtor {
// Releases the held object through its virtual 0x10 and clears the pointer.

class Releasable
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Release();  // 10
};

struct Holder
{
	void ScopedObject_ID3D11Texture2D_dtor();

	Releasable* object;  // 00
};

void Holder::ScopedObject_ID3D11Texture2D_dtor()
{
	if (object) {
		object->Release();
		object = 0;
	}
}
}   // namespace ns_ScopedObject_ID3D11Texture2D_dtor

// @f4 0x141d48860
namespace ns_ScopedObject_ID3D11Texture3D_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_ID3D11Texture3D_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_ID3D11Texture3D_dtor

// @f4 0x141d48890
namespace ns_std_unique_ptr_dtor_DirectXTexD3D11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_dtor_DirectXTexD3D11(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_dtor_DirectXTexD3D11

// @f4 0x141d48960
namespace ns_std_default_delete_D3D11_SUBRESOURCE_DATA_0_operator_call {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_D3D11_SUBRESOURCE_DATA_0_operator_call(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_default_delete_D3D11_SUBRESOURCE_DATA_0_operator_call

// @f4 0x141d489a0
namespace ns_DirectX_ComputeScanlines {
uint64_t DirectX_ComputeScanlines(int32_t value, uint64_t fallback)
{
    if (value >= 0x46)
    {
        if (value <= 0x54 || static_cast<uint32_t>(value - 0x5e) <= 5)
        {
            uint64_t count = (fallback + 3) >> 2;
            uint64_t one = 1;
            uint64_t* selected = count > 1 ? &count : &one;
            return *selected;
        }
    }
    return fallback;
}
}   // namespace ns_DirectX_ComputeScanlines

// @f4 0x141d489f0
namespace ns_ScopedObject_ID3D11Resource_Get {
__int64 ScopedObject_ID3D11Resource_Get(const __int64* value)
{
    return *value;
}
}   // namespace ns_ScopedObject_ID3D11Resource_Get

// @f4 0x141d48a00
namespace ns_ScopedObject_ID3D11Texture1D_Get {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t ScopedObject_ID3D11Texture1D_Get(const Object* object)
{
    return object->value;
}
}   // namespace ns_ScopedObject_ID3D11Texture1D_Get

// @f4 0x141d48a10
namespace ns_ScopedObject_ID3D11Texture2D_Get {
__int64 ScopedObject_ID3D11Texture2D_Get(const __int64* value)
{
    return *value;
}
}   // namespace ns_ScopedObject_ID3D11Texture2D_Get

// @f4 0x141d48a20
namespace ns_ScopedObject_ID3D11Texture3D_Get {
__int64 ScopedObject_ID3D11Texture3D_Get(const __int64* value)
{
    return *value;
}
}   // namespace ns_ScopedObject_ID3D11Texture3D_Get

// @f4 0x141d48a30
namespace ns_std_unique_ptr_Delete_DirectXTexD3D11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_Delete_DirectXTexD3D11(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_Delete_DirectXTexD3D11
