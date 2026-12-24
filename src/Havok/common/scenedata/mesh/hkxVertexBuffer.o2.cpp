// Functions of Havok/common/scenedata/mesh/hkxVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141ab4b70
namespace ns_hkxVertexBuffer_ctor {
extern void* hkxVertexBuffer_vftable;

void hkxVertexDescription_ctor(void* self);

void* hkxVertexBuffer_ctor(void* self)
{
    *(void**)self = &hkxVertexBuffer_vftable;
    hkxVertexDescription_ctor((char*)self + 0x78);
    return self;
}
}   // namespace ns_hkxVertexBuffer_ctor

// @f4 0x141ab4f60
namespace ns_hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer {
void hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer_2();

void hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer(void)
{
    hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer_2();
    return;
}
}   // namespace ns_hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer

// @f4 0x141ab4f70
namespace ns_hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer_2 {
// src: PC_PDB_2019 0x141ab4f70

template <typename ENUM, typename STORAGE>
struct hkEnum {
    STORAGE m_storage;
    inline operator ENUM() const { return static_cast<ENUM>(m_storage); }
};

struct hkStringPtr {
    const char* m_stringAndFlags;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    unsigned __int64 m_memSizeAndFlags;
};

class hkxVertexDescription {
public:
    enum DataType {
        HKX_DT_NONE = 0,
        HKX_DT_UINT8 = 1,
        HKX_DT_INT16 = 2,
        HKX_DT_UINT32 = 3,
        HKX_DT_FLOAT = 4
    };

    enum DataUsage {
        HKX_DU_NONE = 0,
        HKX_DU_POSITION = 1
    };

    struct ElementDecl {
        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        hkStringPtr m_channelID;
    };
};

class hkxVertexBuffer : public hkReferencedObject {
public:
    struct VertexData {
        hkArray<float> m_vectorData;
        hkArray<float> m_floatData;
        hkArray<unsigned int> m_uint32Data;
        hkArray<unsigned short> m_uint16Data;
        hkArray<unsigned char> m_uint8Data;
        int m_numVerts;
        int m_vectorStride;
        int m_floatStride;
        int m_uint32Stride;
        int m_uint16Stride;
        int m_uint8Stride;
    };

    VertexData m_data;
    char m_desc[16];

    void* getVertexDataPtr(hkxVertexDescription::ElementDecl const& elem);
};

void* hkxVertexBuffer::getVertexDataPtr(hkxVertexDescription::ElementDecl const& elem) {
    char* p;
    switch (elem.m_type) {
    case hkxVertexDescription::HKX_DT_UINT8:
        p = (char*)m_data.m_uint8Data.m_data;
        break;
    case hkxVertexDescription::HKX_DT_INT16:
        p = (char*)m_data.m_uint16Data.m_data;
        break;
    case hkxVertexDescription::HKX_DT_UINT32:
        p = (char*)m_data.m_uint32Data.m_data;
        break;
    case hkxVertexDescription::HKX_DT_FLOAT:
        if (elem.m_numElements == 3 || elem.m_numElements == 4)
            p = (char*)m_data.m_vectorData.m_data;
        else if (elem.m_numElements < 3)
            p = (char*)m_data.m_floatData.m_data;
        else
            return 0;
        break;
    default:
        return 0;
    }
    return p + elem.m_byteOffset;
}
}   // namespace ns_hkxVertexBuffer_getVertexDataPtr_hkxVertexBuffer_2

// @f4 0x141ab4fe0
namespace ns_hkxVertexBuffer_copy {
class hkxVertexBuffer;
class hkxVertexDescription;
class hkxVertexBuffer {
public:
    void setNumVertices(int, hkxVertexDescription const &);
    void copy(hkxVertexBuffer const & other, bool resize);
    void copyVertex(hkxVertexBuffer const &, int, int);
};

void hkString_memCpy(uint8_t *, uint8_t *, int);

bool hkxVertexDescription_operator_eq(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141ab4fe0
void hkxVertexBuffer::copy(hkxVertexBuffer const & other, bool resize)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&other;
    bool v1;
    uint32_t v2;

    v1 = hkxVertexDescription_operator_eq((uint8_t *)(self + 0x78),(uint8_t *)(a1 + 0x78)) ;
    if (resize) {
        ((hkxVertexBuffer *)(self))->setNumVertices(*(int *)(a1 + 0x60), *(hkxVertexDescription const *)((uint8_t *)(self + 0x78)));
    }
    if (v1) {
        v2 = *(uint32_t *)(self + 0x60);
        if (*(uint32_t *)(a1 + 0x60) < *(uint32_t *)(self + 0x60)) {
            v2 = *(uint32_t *)(a1 + 0x60);
        }
        if (*(int *)(self + 0x74) != 0) {
            hkString_memCpy(*(uint8_t **)(self + 0x50),*(uint8_t **)(a1 + 0x50), *(int *)(self + 0x74) * v2);
        }
        if (*(int *)(self + 0x70) != 0) {
            hkString_memCpy(*(uint8_t **)(self + 0x40),*(uint8_t **)(a1 + 0x40), *(int *)(self + 0x70) * v2);
        }
        if (*(int *)(self + 0x6c) != 0) {
            hkString_memCpy(*(uint8_t **)(self + 0x30),*(uint8_t **)(a1 + 0x30), *(int *)(self + 0x6c) * v2);
        }
        if (*(int *)(self + 0x68) != 0) {
            hkString_memCpy(*(uint8_t **)(self + 0x20),*(uint8_t **)(a1 + 0x20), *(int *)(self + 0x68) * v2);
        }
        if (*(int *)(self + 100) != 0) {
            hkString_memCpy(*(uint8_t **)(self + 0x10),*(uint8_t **)(a1 + 0x10), *(int *)(self + 100) * v2);
        }
    }
    else {
        for (v2 = 0; v2 < *(uint32_t *)(a1 + 0x60); v2 = v2 + 1) {
            ((hkxVertexBuffer *)(self))->copyVertex(*(hkxVertexBuffer const *)(a1), v2, v2);
        }
    }
    return;
}
}   // namespace ns_hkxVertexBuffer_copy
