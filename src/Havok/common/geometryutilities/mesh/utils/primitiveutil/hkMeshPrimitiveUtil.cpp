// Functions of Havok/common/geometryutilities/mesh/utils/primitiveutil/hkMeshPrimitiveUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ffe7c0
namespace ns_hkMeshPrimitiveUtil_calculateNumIndices {
int hkMeshPrimitiveUtil_calculateNumIndices(int kind, int value)
{
    switch (kind)
    {
    case 1:
        return value;
    case 2:
        return value + value;
    case 3:
        return value + value * 2;
    case 4:
        return value + 2;
    default:
        return 0;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_calculateNumIndices

// @f4 0x141ffe7f0
namespace ns_hkMeshPrimitiveUtil_calculateNumPrimitives {
int32_t hkMeshPrimitiveUtil_calculateNumPrimitives(uint32_t op, int32_t value)
{
    switch (op)
    {
    case 1:
        return value;
    case 2:
        return value / 2;
    case 3:
        return value / 3;
    case 4:
        return value - 2;
    default:
        return 0;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_calculateNumPrimitives

// @f4 0x141ffe830
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshPrimitiveUtil {
// src: PC_PDB_2019 0x141ffe830
// Havok/Common/GeometryUtilities/Mesh/Utils/PrimitiveUtil/hkMeshPrimitiveUtil.cpp

class hkMeshVertexBuffer;
class hkMeshMaterial;
struct hkMeshBoneIndexMapping;

struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshPrimitiveUtil
{
public:
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint32>& indicesOut);
};

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc)
{
    switch (type)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint16* dst = indicesOut._expandBy(alloc, numIndices);
            for (int i = 0; i < numIndices; i++)
            {
                *dst++ = hkUint16(i + indexBase);
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            const int numTriangles = numIndices - 2;
            hkUint16* dst = indicesOut._expandBy(alloc, numTriangles * 3);
            for (int i = 2; i < numIndices; i++)
            {
                *dst++ = hkUint16(indexBase + i - 2);
                if ((i & 1) == 0)
                {
                    *dst++ = hkUint16(indexBase + i - 1);
                    *dst++ = hkUint16(indexBase + i);
                }
                else
                {
                    *dst++ = hkUint16(indexBase + i);
                    *dst++ = hkUint16(indexBase + i - 1);
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshPrimitiveUtil

// @f4 0x141ffe970
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshPrimitiveUtil_2 {
// src: PC_PDB_2019 0x141ffe970
// Havok/Common/GeometryUtilities/Mesh/Utils/PrimitiveUtil/hkMeshPrimitiveUtil.cpp

class hkMeshVertexBuffer;
class hkMeshMaterial;
struct hkMeshBoneIndexMapping;

struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshPrimitiveUtil
{
public:
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint32>& indicesOut);
};

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut)
{
    switch (type)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint32* dst = indicesOut.expandBy(numIndices);
            for (int i = 0; i < numIndices; i++)
            {
                *dst++ = hkUint16(i + indexBase);
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            const int numTriangles = numIndices - 2;
            hkUint32* dst = indicesOut.expandBy(numTriangles * 3);
            for (int i = 2; i < numIndices; i++)
            {
                *dst++ = hkUint32(indexBase + i - 2);
                if ((i & 1) == 0)
                {
                    *dst++ = hkUint32(indexBase + i - 1);
                    *dst++ = hkUint32(indexBase + i);
                }
                else
                {
                    *dst++ = hkUint32(indexBase + i);
                    *dst++ = hkUint32(indexBase + i - 1);
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices_hkMeshPrimitiveUtil_2

// @f4 0x141ffeac0
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices16 {
// src: PC_PDB_2019 0x141ffeac0
// Havok/Common/GeometryUtilities/Mesh/Utils/PrimitiveUtil/hkMeshPrimitiveUtil.cpp

class hkMeshVertexBuffer;
class hkMeshMaterial;
struct hkMeshBoneIndexMapping;

struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshPrimitiveUtil
{
public:
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint32>& indicesOut);
};

// hkString::memCpy; the symbol map files this address under hkString::memSet (identical code was folded).
void hkString_memCpy(void* dst, const void* src, int numBytes);

void hkMeshPrimitiveUtil::appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut)
{
    switch (type)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint16* dst = indicesOut.expandBy(numIndices);
            if (indexBase == 0)
            {
                hkString_memCpy(dst, srcIndices, numIndices * int(sizeof(hkUint16)));
            }
            else
            {
                for (int i = 0; i < numIndices; i++)
                {
                    dst[i] = hkUint16(srcIndices[i] + indexBase);
                }
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            // Each strip triangle becomes a list triangle; odd triangles swap two indices to keep the winding.
            const int numTriangles = numIndices - 2;
            hkUint16* dst = indicesOut.expandBy(numTriangles * 3);
            for (int i = 2; i < numIndices; i++)
            {
                *dst++ = hkUint16(srcIndices[i - 2] + indexBase);
                if ((i & 1) == 0)
                {
                    *dst++ = hkUint16(srcIndices[i - 1] + indexBase);
                    *dst++ = hkUint16(srcIndices[i] + indexBase);
                }
                else
                {
                    *dst++ = hkUint16(srcIndices[i] + indexBase);
                    *dst++ = hkUint16(srcIndices[i - 1] + indexBase);
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices16

// @f4 0x141ffec70
namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices32 {
// src: PC_PDB_2019 0x141ffec70
// Havok/Common/GeometryUtilities/Mesh/Utils/PrimitiveUtil/hkMeshPrimitiveUtil.cpp

class hkMeshVertexBuffer;
class hkMeshMaterial;
struct hkMeshBoneIndexMapping;

struct hkMeshSection
{
    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    hkEnum<PrimitiveType, hkUint8> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, hkUint8> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    const hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshPrimitiveUtil
{
public:
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArrayBase<hkUint16>& indicesOut, hkMemoryAllocator& alloc);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, const hkUint16* srcIndices, int numIndices, int indexBase, hkArray<hkUint16>& indicesOut);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut);
    static void appendTriangleIndices(const hkMeshSection& section, hkArray<hkUint32>& indicesOut);
};

void hkMeshPrimitiveUtil::appendTriangleIndices32(hkMeshSection::PrimitiveType type, const hkUint32* srcIndices, int numIndices, int indexBase, hkArray<hkUint32>& indicesOut)
{
    switch (type)
    {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        {
            hkUint32* dst = indicesOut.expandBy(numIndices);
            if (indexBase == 0)
            {
                hkString::memCpy4(dst, srcIndices, numIndices);
            }
            else
            {
                for (int i = 0; i < numIndices; i++)
                {
                    dst[i] = srcIndices[i] + indexBase;
                }
            }
            break;
        }
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            // Each strip triangle becomes a list triangle; odd triangles swap two indices to keep the winding.
            const int numTriangles = numIndices - 2;
            hkUint32* dst = indicesOut.expandBy(numTriangles * 3);
            for (int i = 2; i < numIndices; i++)
            {
                *dst++ = srcIndices[i - 2] + indexBase;
                if ((i & 1) == 0)
                {
                    *dst++ = srcIndices[i - 1] + indexBase;
                    *dst++ = srcIndices[i] + indexBase;
                }
                else
                {
                    *dst++ = srcIndices[i] + indexBase;
                    *dst++ = srcIndices[i - 1] + indexBase;
                }
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkMeshPrimitiveUtil_appendTriangleIndices32
