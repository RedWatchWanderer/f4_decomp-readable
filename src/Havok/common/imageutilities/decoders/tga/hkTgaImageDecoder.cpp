// Functions of Havok/common/imageutilities/decoders/tga/hkTgaImageDecoder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x142038260
namespace ns_hkTgaDecoderImpl_flipY {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkImage
{
    struct Descriptor
    {
        unsigned int m_imageWidth;
        unsigned int m_imageHeight;
        unsigned char m_channelInfos[16];
        int __cdecl getNumBitsPerPixel() const;
    };
}

namespace hkString
{
    void __cdecl memCpy(void* dst, const void* c, int nBytes);
}

typedef void (__cdecl *CopyRowFn)(void* dst, unsigned __int64 src, int nBytes);

template <typename T>
__forceinline T* bufAllocFor(hkMemoryAllocator& a, int& reqNumInOut)
{
    int nbytes = reqNumInOut;
    void* p = a.bufAlloc(nbytes);
    reqNumInOut = nbytes;
    return static_cast<T*>(p);
}

struct hkTgaDecoderImpl
{
    static void __cdecl flipY(unsigned char*& data, hkImage::Descriptor& textureInfo);
};

// src: PC_PDB_2019 0x142038260
void hkTgaDecoderImpl::flipY(unsigned char*& data, hkImage::Descriptor& textureInfo)
{
    if (data)
    {
        const int bytesPerLine = (textureInfo.getNumBitsPerPixel() / 8) * static_cast<int>(textureInfo.m_imageWidth);
        hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;

        int n = bytesPerLine;
        unsigned char* temp = n ? bufAllocFor<unsigned char>(alloc, n) : 0;
        const int allocSize = n ? n : 0x80000000;

        unsigned char* src = data;
        const unsigned int height = textureInfo.m_imageHeight;
        const int iterations = static_cast<int>(height >> 1);
        unsigned char* dst = src + (height - 2) * static_cast<unsigned int>(bytesPerLine);

        CopyRowFn copyRow = (CopyRowFn)&hkString::memCpy;
        for (int i = 0; i < iterations; ++i)
        {
            copyRow(temp, (unsigned __int64)dst, bytesPerLine);
            copyRow(dst, (unsigned __int64)src, bytesPerLine);
            copyRow(src, (unsigned __int64)temp, bytesPerLine);
            dst -= bytesPerLine;
            src += bytesPerLine;
        }

        if (allocSize >= 0)
        {
            alloc.bufFree(temp, allocSize & 0x3fffffff);
        }
    }
}
}   // namespace ns_hkTgaDecoderImpl_flipY

// @f4 0x1420383d0
namespace ns_hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1420383d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_dtor

// @f4 0x142038440
namespace ns_hkImage_Descriptor_dtor {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hkImage_Descriptor_dtor(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 12;
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkImage_Descriptor_dtor

// @f4 0x1420384d0
namespace ns_hkArrayBase_hkImage_ChannelInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x1420384d0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkImage_ChannelInfo_clearAndDeallocate

// @f4 0x142038520
namespace ns_hkArrayBase_hkImage_ChannelInfo_expandOne {
// src: PC_PDB_2019 0x142038520
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Quad
{
	char m_pad[12];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Quad>;
}   // namespace ns_hkArrayBase_hkImage_ChannelInfo_expandOne

// @f4 0x142038580
namespace ns_hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142038580)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1420385e0
namespace ns_hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_expandOne {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12
{
    float v[3];
};

struct Array
{
    Elem12* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

Elem12* hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_expandOne(Array* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Elem12));
    return &array->m_data[array->m_size++];
}
}   // namespace ns_hkArray_hkImage_ChannelInfo_hkContainerHeapAllocator_expandOne
