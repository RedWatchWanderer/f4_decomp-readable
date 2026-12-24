// Functions of Havok/cloth/cloth/buffer/shadow/hclShadowBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141fadfa0
namespace ns_hclShadowBuffer_ctor {

class hclShadowBufferDefinition {
public:
    void* vftable;
    mutable union RefAndFlags {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    } m_ref;
    uint32_t pad0c;
    char pad10[0x10];
    uint32_t m_numVertices;
    uint32_t m_numTriangles;
    char pad28[0x20];
    uint16_t* m_triangleIndices;
    uint32_t m_triangleIndicesSize;
    uint32_t m_triangleIndicesCap;
    bool m_shadowPositions;
    bool m_shadowNormals;
    bool m_shadowTangents;
    bool m_shadowBiTangents;
    char pad5c[4];
};

struct hclShadowChannel {
    void* m_data;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint8_t pad0d[3];
    uint32_t m_slot;
    uint32_t pad14;
};

struct hclShadowTriangles {
    uint16_t* m_data;
    uint32_t m_numElements;
    volatile uint8_t m_stride;
    volatile uint8_t m_format;
    uint8_t pad0e[2];
};

class hclBuffer {
public:
    hclBuffer();
    virtual ~hclBuffer();

    uint64_t pad08;
    void* m_positionsData;
    uint32_t m_positionsCount;
    uint8_t m_positionsStride;
    uint8_t pad1d[3];
    uint32_t m_positionsSlot;
    uint32_t pad24;
    hclShadowTriangles m_triangles;
    hclShadowChannel m_normals;
    hclShadowChannel m_tangents;
    hclShadowChannel m_biTangents;
    char pad80[0x90];
};

class hclShadowBuffer : public hclBuffer {
public:
    const hclShadowBufferDefinition* m_definition;
    uint64_t pad118;

    hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition);
};

// src: PC_PDB_2019 0x141fadfa0
hclShadowBuffer::hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition)
    : hclBuffer(), m_definition(bufferDefinition) {
    if (bufferDefinition->m_ref.m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = bufferDefinition->m_ref.m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&bufferDefinition->m_ref.m_memSizeAndRefCount, newVal, oldVal) != oldVal);
    }

    uint32_t numVertices = bufferDefinition->m_numVertices;

    if (bufferDefinition->m_shadowPositions) {
        m_positionsData = 0;
        m_positionsCount = numVertices;
        m_positionsStride = 16;
        m_positionsSlot = 1;
    } else {
        m_positionsData = 0;
        m_positionsCount = 0;
    }

    if (bufferDefinition->m_shadowNormals) {
        m_normals.m_data = 0;
        m_normals.m_numElements = numVertices;
        m_normals.m_stride = 16;
        m_normals.m_slot = 1;
    } else {
        m_normals.m_data = 0;
        m_normals.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowTangents) {
        m_tangents.m_data = 0;
        m_tangents.m_numElements = numVertices;
        m_tangents.m_stride = 16;
        m_tangents.m_slot = 1;
    } else {
        m_tangents.m_data = 0;
        m_tangents.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowBiTangents) {
        m_biTangents.m_data = 0;
        m_biTangents.m_numElements = numVertices;
        m_biTangents.m_stride = 16;
        m_biTangents.m_slot = 1;
    } else {
        m_biTangents.m_data = 0;
        m_biTangents.m_numElements = 0;
    }

    if (bufferDefinition->m_numTriangles > 0) {
        uint16_t* triangleIndices = bufferDefinition->m_triangleIndices;
        m_triangles.m_stride = 6;
        m_triangles.m_data = triangleIndices;
        m_triangles.m_numElements = bufferDefinition->m_numTriangles;
        m_triangles.m_format = 1;
    } else {
        m_triangles.m_numElements = 0;
        m_triangles.m_data = 0;
    }
}
}   // namespace ns_hclShadowBuffer_ctor
