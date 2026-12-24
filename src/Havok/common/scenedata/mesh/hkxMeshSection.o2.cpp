// Functions of Havok/common/scenedata/mesh/hkxMeshSection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141a9a8e0
namespace ns_hkxMeshSection_getNumTriangles {
int hkxIndexBuffer_getNumTriangles(void* item);

struct ItemList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
    uint32_t unk20;
};

int hkxMeshSection_getNumTriangles(ItemList* list)
{
    int total = 0;
    for (int i = 0; i < (int)list->unk20; ++i) {
        void** items = list->items;
        void* item = items[i];
        total += hkxIndexBuffer_getNumTriangles(item);
    }
    return total;
}
}   // namespace ns_hkxMeshSection_getNumTriangles

// @f4 0x141a9a940
namespace ns_hkxMeshSection_getTriangleIndices {
// src: PC_PDB_2019 (class names from callee symbols)
class hkxIndexBuffer
{
public:
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut);
};

class hkxMeshSection
{
public:
    void getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const;

    void* vtable;                    // 00 hkReferencedObject
    uint32_t memSizeAndFlags;        // 08 // src: modding community
    uint32_t referenceCount;         // 0C // src: modding community
    void* vertexBuffer;              // 10 // src: modding community
    hkxIndexBuffer** indexBuffers;   // 18 // src: modding community
    int numIndexBuffers;             // 20 // src: modding community
    int indexBuffersCapacityAndFlags; // 24 // src: modding community
};

// src: PC_PDB_2019 0x141a9a940
void hkxMeshSection::getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const
{
    unsigned int curBase = 0;
    for (int i = 0; i < numIndexBuffers; i++)
    {
        hkxIndexBuffer* indexBuffer = indexBuffers[i];
        unsigned int numTriangles = indexBuffer->getNumTriangles();
        if (triIndex < curBase + numTriangles)
        {
            indexBuffer->getTriangleIndices(triIndex - curBase, indexAOut, indexBOut, indexCOut);
            return;
        }
        curBase += numTriangles;
    }
}
}   // namespace ns_hkxMeshSection_getTriangleIndices

// @f4 0x141a9a9f0
namespace ns_hkxMeshSection_collectVertexPositions {
// Havok scene-data types not supplied by the shared headers.
struct hkxVertexDescription
{
    struct ElementDecl
    {
        unsigned int m_byteOffset;
        unsigned short m_type;
        unsigned short m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        unsigned char m_reserved[3];
        void* m_channelID;
    };

    hkArrayBase<ElementDecl> m_decls;

    const ElementDecl* getElementDecl(unsigned short usage, int index) const
    {
        int numDecl = 0;
        for (int di = 0; di < m_decls.getSize(); ++di)
        {
            if (m_decls[di].m_usage == usage)
            {
                if (numDecl == index)
                    return &m_decls[di];
                ++numDecl;
            }
        }
        return 0;
    }
};

class hkxVertexBuffer
{
public:
    void* getVertexDataPtr(const hkxVertexDescription::ElementDecl& elem);
    const hkxVertexDescription& getVertexDesc() const { return m_desc; }
    int getNumVertices() const { return static_cast<int>(m_numVerts); }

    unsigned char m_padding[0x60];
    unsigned int m_numVerts;
    unsigned char m_padding2[0x14];
    hkxVertexDescription m_desc;
};

struct hkxMeshSection
{
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const;

    unsigned char m_padding[0x10];
    hkxVertexBuffer* m_vertexBuffer;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141a9a9f0
void hkxMeshSection::collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const
{
    hkxVertexBuffer* buffer = m_vertexBuffer;
    if (!buffer)
        return;

    const hkxVertexDescription::ElementDecl* positionDecl = buffer->getVertexDesc().getElementDecl(1, 0);
    int numVerts = buffer->getNumVertices();
    if (!positionDecl || numVerts <= 0)
        return;

    hkVector4f* vertexData = static_cast<hkVector4f*>(buffer->getVertexDataPtr(*positionDecl));
    int oldSize = verticesInOut.getSize();
    unsigned int byteStride = positionDecl->m_byteStride;
    int newSize = oldSize + numVerts;
    int capacity = verticesInOut.getCapacity();
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkResult result;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &verticesInOut, reserveSize, sizeof(hkVector4f));
        (void)result;
    }

    verticesInOut.setSizeUnchecked(newSize);
    for (int i = 0; i < numVerts; ++i)
    {
        verticesInOut[oldSize + i].load4(reinterpret_cast<const float*>(vertexData));
        vertexData = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(vertexData) + byteStride);
    }
}
}   // namespace ns_hkxMeshSection_collectVertexPositions

// @f4 0x141a9af70
namespace ns_hkRefPtr_hkxMaterial_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a9af70)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkxMaterial_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkxMaterial_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkxMaterial_operator_assign
