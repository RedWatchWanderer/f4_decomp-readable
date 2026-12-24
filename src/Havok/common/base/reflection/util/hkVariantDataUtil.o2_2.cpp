// Functions of Havok/common/base/reflection/util/hkVariantDataUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141934310
namespace ns_hkVariantDataUtil_stridedCopy {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef size_t hk_size_t;

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void memCpy(void* dst, const void* src, int n);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVariantDataUtil
{
public:
    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int eleSize, int size);
};

template<typename T>
static inline void _stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int size)
{
    const hkUint8* src = static_cast<const hkUint8*>(srcIn);
    hkUint8* dst = static_cast<hkUint8*>(dstIn);
    for (int i = 0; i < size; i++)
    {
        *reinterpret_cast<T*>(dst) = *reinterpret_cast<const T*>(src);
        src += srcStride;
        dst += dstStride;
    }
}

// Copies size elements of eleSize bytes between strided buffers: one block copy when both are packed, typed copies
// for aligned 1/2/4/8/16-byte elements, otherwise element by element.
// src: PC_PDB_2019 0x141934310
void hkVariantDataUtil::stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int eleSize, int size)
{
    if (eleSize == srcStride && eleSize == dstStride)
    {
        hkString::memCpy(dst, src, eleSize * size);
        return;
    }

    switch (eleSize)
    {
    case 1:
        _stridedCopy<hkUint8>(src, srcStride, dst, dstStride, size);
        return;
    case 2:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 1)
            break;
        _stridedCopy<hkUint16>(src, srcStride, dst, dstStride, size);
        return;
    case 4:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 3)
            break;
        _stridedCopy<hkUint32>(src, srcStride, dst, dstStride, size);
        return;
    case 8:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 7)
            break;
        _stridedCopy<hkUint64>(src, srcStride, dst, dstStride, size);
        return;
    case 16:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 15)
            break;
        _stridedCopy<hkVector4f>(src, srcStride, dst, dstStride, size);
        return;
    default:
        break;
    }

    const hkUint8* srcCur = static_cast<const hkUint8*>(src);
    hkUint8* dstCur = static_cast<hkUint8*>(dst);
    for (int i = 0; i < size; i++)
    {
        hkString::memCpy(dstCur, srcCur, eleSize);
        srcCur += srcStride;
        dstCur += dstStride;
    }
}
}   // namespace ns_hkVariantDataUtil_stridedCopy

// @f4 0x141934500
namespace ns_hkVariantDataUtil_convertArray {
// src: PC_PDB_2019 0x141934500

struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT,
        TYPE_FLOAT,
        TYPE_STRUCT,
        TYPE_ARRAY,
        TYPE_CLASS
    };

    struct TypeProperties
    {
        char m_padding[0x10];
        short m_size;
    };

    static TypeProperties const& getClassMemberTypeProperties(Type type);
};

struct hkStridedBasicArray
{
    hkClassMember::Type m_type;
    int m_tupleSize;
    void* m_data;
    int m_size;
    int m_stride;
};

struct hkResult
{
    int m_enum;
    int m_pad;
    hkResult() : m_enum(0), m_pad(0) {}
    hkResult(hkResult const& other) : m_enum(other.m_enum), m_pad(other.m_pad) {}
};

class hkMemoryAllocator
{
};

extern "C" char hkContainerTempAllocator_s_alloc[];

struct AllocVTable
{
    void* m_entries[4];
    void (*m_deallocate)(void* self, void* block, int size);
};

struct AllocHeader
{
    AllocVTable* m_vtable;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* buffer, int count, int elemSize);
};

struct TempBuffer
{
    void* m_data;
    int m_size;
    int m_capacity;
};

struct hkVariantDataUtil
{
    static void convertArray(hkStridedBasicArray const& src, hkStridedBasicArray const& dst);
    static void convertTypeToTypeArray(hkClassMember::Type srcType, void const* srcData,
                                       hkClassMember::Type dstType, void* dstData, int count);
    static void stridedCopy(void const* src, int srcStride, void* dst, int dstStride, int elemSize, int count);
};

void hkVariantDataUtil::convertArray(hkStridedBasicArray const& src, hkStridedBasicArray const& dst)
{
    if (src.m_size <= 0)
        return;

    if (src.m_type == dst.m_type && src.m_tupleSize == dst.m_tupleSize)
    {
        hkClassMember::TypeProperties const& props = hkClassMember::getClassMemberTypeProperties(src.m_type);
        stridedCopy(src.m_data, src.m_stride, dst.m_data, dst.m_stride,
                    props.m_size * src.m_tupleSize, src.m_size);
        return;
    }

    hkClassMember::TypeProperties const& srcProps = hkClassMember::getClassMemberTypeProperties(src.m_type);
    hkClassMember::TypeProperties const& dstProps = hkClassMember::getClassMemberTypeProperties(dst.m_type);
    int srcElemSize = srcProps.m_size * src.m_tupleSize;
    int dstElemSize = dstProps.m_size * dst.m_tupleSize;

    if (srcElemSize == src.m_stride && dstElemSize == dst.m_stride)
    {
        convertTypeToTypeArray(src.m_type, src.m_data, dst.m_type, dst.m_data,
                               src.m_tupleSize * src.m_size);
        return;
    }

    TempBuffer buffer;
    uintptr_t zero = 0;
    buffer.m_data = reinterpret_cast<void*>(zero);
    buffer.m_size = static_cast<int>(zero);
    buffer.m_capacity = -2147483647 - 1;

    if (srcElemSize == src.m_stride)
    {
        int n = dstElemSize * src.m_size;
        int reserveCount = n < 0 ? static_cast<int>(zero) : n;
        if (0 < n)
            hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc), &buffer, reserveCount, 1);
        buffer.m_size = n;
        convertTypeToTypeArray(src.m_type, src.m_data, dst.m_type, buffer.m_data,
                               src.m_tupleSize * src.m_size);
        stridedCopy(buffer.m_data, dstElemSize, dst.m_data, dst.m_stride, dstElemSize, src.m_size);
    }
    else
    {
        int n = srcElemSize * src.m_size;
        int reserveCount = n < 0 ? static_cast<int>(zero) : n;
        if (0 < n)
            hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc), &buffer, reserveCount, 1);
        buffer.m_size = n;
        stridedCopy(src.m_data, src.m_stride, buffer.m_data, srcElemSize, srcElemSize, src.m_size);
        convertTypeToTypeArray(src.m_type, buffer.m_data, dst.m_type, dst.m_data,
                               src.m_tupleSize * src.m_size);
    }

    int capacity = buffer.m_capacity;
    buffer.m_size = static_cast<int>(zero);
    if (capacity >= 0)
    {
        AllocHeader* alloc = reinterpret_cast<AllocHeader*>(hkContainerTempAllocator_s_alloc);
        alloc->m_vtable->m_deallocate(alloc, buffer.m_data, capacity & 0x3fffffff);
    }
}
}   // namespace ns_hkVariantDataUtil_convertArray
