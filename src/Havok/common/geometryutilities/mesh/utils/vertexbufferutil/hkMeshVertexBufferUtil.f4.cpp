// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142001d10
namespace ns_hkMeshVertexBufferUtil_convert_hkMeshVertexBufferUtil_2 {
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[12];

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4
    };

    enum ComponentUsage
    {
        USAGE_COLOR = 3
    };

    enum HintFlags
    {
        HINT_NONE = 0
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_hintFlags;

        int getSize() const
        {
            return m_dataType == TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[m_dataType] * m_numValues;
        }
    };
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil
{
public:
    typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int size, int numVertices);
    static void convert(const Buffer& src, const Buffer& dst, int numVertices);

private:
    static void copy(const Buffer& src, const Buffer& dst, int numVertices)
    {
        stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (src.m_element.getSize() + 3) & ~3,
                    numVertices);
    }
};

namespace
{
    typedef hkMeshVertexBuffer::LockedVertices::Buffer VertexBuffer;
}

void hkMeshVertexBufferUtil_convertUint8DwordToUint8(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to unsigned bytes.
void hkMeshVertexBufferUtil_convertUint8DwordToInt16_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to signed shorts.
void hkMeshVertexBufferUtil_convertInt16ToUint8Dword(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to packed bytes.
void hkMeshVertexBufferUtil_convertUint8DwordToArgb32_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to ARGB.
void hkMeshVertexBufferUtil_convertArgb32ToToFloat32_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // ARGB to floats.
void hkMeshVertexBufferUtil_convertUint8DwordToFloat32_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to floats.
void hkMeshVertexBufferUtil_convertUint8ToUint8Dword_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to packed bytes.
void hkMeshVertexBufferUtil_convertUint8ToFloat32_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to floats.
void hkMeshVertexBufferUtil_convertUint8ToInt16_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to signed shorts.
void hkMeshVertexBufferUtil_convertUint8ToUint16(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to unsigned shorts.
void hkMeshVertexBufferUtil_convertFloat32ToUint8_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Floats to unsigned bytes.
void hkMeshVertexBufferUtil_convertInt16ToUint8_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to unsigned bytes.
void hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(const VertexBuffer&, const VertexBuffer&, int); // Floats to a larger float element.
void hkMeshVertexBufferUtil_convertFloat32ToVector4_hkMeshVertexBufferUtil(const VertexBuffer&, const VertexBuffer&, int); // Floats to a vector.
void hkMeshVertexBufferUtil_convertVector4ToFloat32Floats(const VertexBuffer&, const VertexBuffer&, int, int); // Vector to floats.
void hkMeshVertexBufferUtil_convertFloat32ToArgb32(const VertexBuffer&, const VertexBuffer&, int);
int hkError_messageWarning(int id, const char* description, const char* file, int line); // hkError warning.

// src: registered symbol
void hkMeshVertexBufferUtil::convert(const Buffer& src, const Buffer& dst, int numVertices)
{
    const hkUint8 srcType = src.m_element.m_dataType.val();
    const hkUint8 dstType = dst.m_element.m_dataType.val();

    if (srcType == dstType)
    {
        const hkUint8 numValues = src.m_element.m_numValues;
        if (numValues == dst.m_element.m_numValues)
        {
            const int size = srcType == hkVertexFormat::TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[srcType] * numValues;
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if ((srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16) &&
        (dstType == hkVertexFormat::TYPE_INT16 || dstType == hkVertexFormat::TYPE_UINT16))
    {
        copy(src, dst, numVertices);
        return;
    }

    if (srcType == dstType)
    {
        const hkUint8 numValues = dst.m_element.m_numValues;
        if (src.m_element.m_numValues >= numValues)
        {
            const int size = dstType == hkVertexFormat::TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[dstType] * numValues;
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if (srcType == hkVertexFormat::TYPE_UINT8_DWORD)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return hkMeshVertexBufferUtil_convertUint8DwordToUint8(src, dst, numVertices);
        case hkVertexFormat::TYPE_INT16:
            return hkMeshVertexBufferUtil_convertUint8DwordToInt16_hkMeshVertexBufferUtil(src, dst, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertUint8DwordToArgb32_hkMeshVertexBufferUtil(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertUint8DwordToFloat32_hkMeshVertexBufferUtil(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_UINT8)
    {
        switch (dst.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_INT16:
            return hkMeshVertexBufferUtil_convertUint8ToInt16_hkMeshVertexBufferUtil(src, dst, numVertices);
        case hkVertexFormat::TYPE_UINT16:
            return hkMeshVertexBufferUtil_convertUint8ToUint16(src, dst, numVertices);
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertUint8ToUint8Dword_hkMeshVertexBufferUtil(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertUint8ToFloat32_hkMeshVertexBufferUtil(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16)
    {
        switch (dst.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_UINT8:
            hkMeshVertexBufferUtil_convertInt16ToUint8_hkMeshVertexBufferUtil(src, dst, numVertices);
            break;
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertInt16ToUint8Dword(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_FLOAT32)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return hkMeshVertexBufferUtil_convertFloat32ToUint8_hkMeshVertexBufferUtil(src, dst, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertFloat32ToArgb32(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(src, dst, numVertices);
        case hkVertexFormat::TYPE_VECTOR4:
            return hkMeshVertexBufferUtil_convertFloat32ToVector4_hkMeshVertexBufferUtil(src, dst, numVertices);
        }
    }
    else if (src.m_element.m_dataType == hkVertexFormat::TYPE_VECTOR4 &&
             dst.m_element.m_dataType == hkVertexFormat::TYPE_FLOAT32 && src.m_element.m_numValues == 1)
    {
        return hkMeshVertexBufferUtil_convertVector4ToFloat32Floats(src, dst, dst.m_element.m_numValues, numVertices);
    }
    else
    {
        if (src.m_element.m_dataType == hkVertexFormat::TYPE_UINT32)
        {
            if (src.m_element.m_numValues == 1 && dstType == hkVertexFormat::TYPE_ARGB32)
            {
                return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, 4, numVertices);
            }
            if (src.m_element.m_numValues == 1 && src.m_element.m_usage == hkVertexFormat::USAGE_COLOR &&
                dstType == hkVertexFormat::TYPE_FLOAT32)
            {
                Buffer color = src;
                color.m_element.m_dataType = hkVertexFormat::TYPE_ARGB32;
                return hkMeshVertexBufferUtil_convertArgb32ToToFloat32_hkMeshVertexBufferUtil(color, dst, numVertices);
            }
        }

        if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 1 &&
            dstType == hkVertexFormat::TYPE_UINT32)
        {
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, 4, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 1 &&
                 dstType == hkVertexFormat::TYPE_FLOAT32)
        {
            return hkMeshVertexBufferUtil_convertArgb32ToToFloat32_hkMeshVertexBufferUtil(src, dst, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 4 &&
                 dstType == hkVertexFormat::TYPE_UINT8)
        {
            return hkMeshVertexBufferUtil_convertUint8DwordToUint8(src, dst, numVertices);
        }
        else
        {
            char message[512];
            hkErrStream stream(message, sizeof(message));
            stream << "Cannot convert vertex format from " << int(src.m_element.m_dataType) << " to "
                   << int(dst.m_element.m_dataType);
            hkError_messageWarning(0xabba4523, message, "Mesh\\Utils\\VertexBufferUtil\\hkMeshVertexBufferUtil.cpp", 1794);
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convert_hkMeshVertexBufferUtil_2
