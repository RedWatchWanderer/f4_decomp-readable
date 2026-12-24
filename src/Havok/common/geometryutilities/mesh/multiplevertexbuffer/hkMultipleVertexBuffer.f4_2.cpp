// Functions of Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f60db0
namespace ns_hkMultipleVertexBuffer_dtor {
// src: PC_PDB_2019 0x141f60db0

// The vertex declaration occupies 0x108 bytes; only its size matters here,
// since it places m_lockedElements at 0x118.
struct hkVertexFormat
{
    unsigned char m_data[0x108];
};

// One lock record in m_lockedElements. The array frees 7 bytes per element.
struct LockedElement
{
    unsigned char m_stream;
    unsigned char m_element;
    unsigned char m_vertex0;
    unsigned char m_vertex1;
    unsigned char m_vertex2;
    unsigned char m_vertex3;
    unsigned char m_flags;
};

// Element of m_elementInfos: 2 bytes each, no destructor.
struct ElementInfo
{
    unsigned short m_offset;
};

// Element of m_vertexBufferInfos: 24 bytes, led by a reference-counted buffer.
struct VertexBufferInfo
{
    hkRefPtr<hkReferencedObject> m_buffer;   // 0x00
    unsigned int m_vertexCount;              // 0x08
    unsigned int m_firstVertex;              // 0x0c
    unsigned int m_unk10;                    // 0x10
    unsigned int m_unk14;                    // 0x14
};

class __declspec(novtable) hkMultipleVertexBuffer : public hkReferencedObject
{
public:
    virtual ~hkMultipleVertexBuffer();

private:
    hkVertexFormat m_vertexFormat;                                            // 0x10
    hkArray<LockedElement, hkContainerHeapAllocator> m_lockedElements;        // 0x118
    hkRefPtr<hkReferencedObject> m_lockedBuffer;                              // 0x128
    hkArray<ElementInfo, hkContainerHeapAllocator> m_elementInfos;            // 0x130
    hkArray<VertexBufferInfo, hkContainerHeapAllocator> m_vertexBufferInfos;  // 0x140
    int m_numVertices;                                                        // 0x150
    hkBool m_isLocked;                                                        // 0x154
    unsigned int m_updateCount;                                               // 0x158
    hkBool m_writeLock;                                                       // 0x15c
    hkBool m_isSharable;                                                      // 0x15d
    hkBool m_constructionComplete;                                            // 0x15e
};

hkMultipleVertexBuffer::~hkMultipleVertexBuffer()
{
}
}   // namespace ns_hkMultipleVertexBuffer_dtor
