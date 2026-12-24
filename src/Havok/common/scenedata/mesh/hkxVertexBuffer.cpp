// Functions of Havok/common/scenedata/mesh/hkxVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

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
namespace ns_hkxVertexBuffer_getVertexDataPtr {
void hkxVertexBuffer_getVertexDataPtr_2();

void hkxVertexBuffer_getVertexDataPtr(void)
{
    hkxVertexBuffer_getVertexDataPtr_2();
    return;
}
}   // namespace ns_hkxVertexBuffer_getVertexDataPtr

// @f4 0x141ab4f70
namespace ns_hkxVertexBuffer_getVertexDataPtr_2 {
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
}   // namespace ns_hkxVertexBuffer_getVertexDataPtr_2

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

// @f4 0x141ab5110
namespace ns_hkxVertexBuffer_copyVertex {
// Havok scene-data vertex buffer. The shared headers do not define these classes, so the unit declares the
// layouts hkxVertexBuffer.obj uses.
struct hkxVertexDescription
{
    enum DataType
    {
        HKX_DT_NONE = 0,
        HKX_DT_UINT8,
        HKX_DT_INT16,
        HKX_DT_UINT32,
        HKX_DT_FLOAT,
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0,
        HKX_DU_POSITION = 1,
        HKX_DU_COLOR = 2,
        HKX_DU_NORMAL = 4,
        HKX_DU_TANGENT = 8,
        HKX_DU_BINORMAL = 16,
        HKX_DU_TEXCOORD = 32,
        HKX_DU_BLENDWEIGHTS = 64,
        HKX_DU_BLENDINDICES = 128,
        HKX_DU_USERDATA = 256,
    };

    struct ElementDecl
    {
        unsigned int m_byteOffset;      // 00
        unsigned short m_type;          // 04
        unsigned short m_usage;         // 06
        unsigned int m_byteStride;      // 08
        unsigned char m_numElements;    // 0c
        const char* m_channelID;        // 10
    };

    struct ElementArray
    {
        ElementDecl* m_data;            // 00
        int m_size;                     // 08
        int m_capacityAndFlags;         // 0c
    };

    unsigned int getByteSizeForType( int type, int numElements ) const
    {
        switch ( type )
        {
            case HKX_DT_UINT8:
                return numElements * sizeof(unsigned char);
            case HKX_DT_INT16:
                return numElements * sizeof(unsigned short);
            case HKX_DT_UINT32:
                return numElements * sizeof(unsigned int);
            case HKX_DT_FLOAT:
                if ( numElements == 3 || numElements == 4 )
                    return 4 * sizeof(float);
                else if ( numElements < 3 )
                    return numElements * sizeof(float);
                break;
            default:
                break;
        }
        return 0;
    }

    ElementArray m_decls;               // 00
};

template <typename T>
struct hkxDataArray
{
    T* m_data;                          // 00
    int m_size;                         // 08
    int m_capacityAndFlags;             // 0c
};

class hkxVertexBuffer : public hkReferencedObject
{
public:
    struct VertexData
    {
        hkxDataArray<float> m_vectorData;           // 00
        hkxDataArray<float> m_floatData;            // 10
        hkxDataArray<unsigned int> m_uint32Data;    // 20
        hkxDataArray<unsigned short> m_uint16Data;  // 30
        hkxDataArray<unsigned char> m_uint8Data;    // 40
        unsigned int m_numVerts;                    // 50
        unsigned int m_vectorStride;                // 54
        unsigned int m_floatStride;                 // 58
        unsigned int m_uint32Stride;                // 5c
        unsigned int m_uint16Stride;                // 60
        unsigned int m_uint8Stride;                 // 64
    };

    void copyVertex( const hkxVertexBuffer& other, int vertFrom, int vertTo );

    VertexData m_data;                  // 10
    hkxVertexDescription m_desc;        // 78
};

extern "C" bool hkxVertexDescription_operator_eq(const hkxVertexDescription* pDesc, const hkxVertexDescription* pOther); // hkxVertexDescription::operator==
extern "C" void hkString_memCpy(void* pDest, const void* pSrc, int numBytes);                            // hkString::memCpy
extern "C" void hkString_memSet(void* pDest, int value, unsigned int numBytes);                          // hkString::memSet
extern "C" void* hkxVertexBuffer_getVertexDataPtr_2(hkxVertexBuffer* pBuffer, const hkxVertexDescription::ElementDecl* pElement);       // hkxVertexBuffer::getVertexDataPtr
extern "C" const void* hkxVertexBuffer_getVertexDataPtr(const hkxVertexBuffer* pBuffer, const hkxVertexDescription::ElementDecl* pElement); // hkxVertexBuffer::getVertexDataPtr

void hkxVertexBuffer::copyVertex( const hkxVertexBuffer& other, int vertFrom, int vertTo) // src: PC_PDB_2019 0x141ab5110
{
    const bool sameFormat = hkxVertexDescription_operator_eq(&m_desc, &other.m_desc);
    int dataUsageCount[hkxVertexDescription::HKX_DU_USERDATA + 1];
    hkString_memSet(dataUsageCount, 0, sizeof(dataUsageCount));

    if ( vertTo >= (int)m_data.m_numVerts || vertFrom >= (int)other.m_data.m_numVerts )
        return;

    if ( sameFormat )
    {
        unsigned int stride = m_data.m_uint8Stride;
        if ( stride )
            hkString_memCpy(m_data.m_uint8Data.m_data + vertTo * stride,
                          other.m_data.m_uint8Data.m_data + vertFrom * stride, stride);
        stride = m_data.m_uint16Stride;
        if ( stride )
            hkString_memCpy((char*)m_data.m_uint16Data.m_data + vertTo * stride,
                          (char*)other.m_data.m_uint16Data.m_data + vertFrom * stride, stride);
        stride = m_data.m_uint32Stride;
        if ( stride )
            hkString_memCpy((char*)m_data.m_uint32Data.m_data + vertTo * stride,
                          (char*)other.m_data.m_uint32Data.m_data + vertFrom * stride, stride);
        stride = m_data.m_floatStride;
        if ( stride )
            hkString_memCpy((char*)m_data.m_floatData.m_data + vertTo * stride,
                          (char*)other.m_data.m_floatData.m_data + vertFrom * stride, stride);
        stride = m_data.m_vectorStride;
        if ( stride )
            hkString_memCpy((char*)m_data.m_vectorData.m_data + vertTo * stride,
                          (char*)other.m_data.m_vectorData.m_data + vertFrom * stride, stride);
        return;
    }

    for ( int i = 0; i < m_desc.m_decls.m_size; i++ )
    {
        const hkxVertexDescription::ElementDecl* element = &m_desc.m_decls.m_data[i];
        const int numOther = other.m_desc.m_decls.m_size;
        const unsigned short usage = element->m_usage;
        const int usageIndex = dataUsageCount[usage];
        int numSeen = 0;
        const hkxVertexDescription::ElementDecl* otherElement = 0;

        for ( int j = 0; j < numOther; j++ )
        {
            if ( other.m_desc.m_decls.m_data[j].m_usage != usage )
                continue;
            if ( numSeen != usageIndex )
            {
                numSeen++;
                continue;
            }
            otherElement = &other.m_desc.m_decls.m_data[j];
            break;
        }
        if ( !otherElement )
            continue;
        if ( element->m_type != otherElement->m_type )
            continue;

        dataUsageCount[usage] = usageIndex + 1;
        unsigned char* pDestVertex = (unsigned char*)hkxVertexBuffer_getVertexDataPtr_2(this, element);
        const unsigned char* pSrcVertex = (const unsigned char*)hkxVertexBuffer_getVertexDataPtr(&other, otherElement);
        const int numBytes = m_desc.getByteSizeForType(element->m_type, otherElement->m_numElements);
        hkString_memCpy(pDestVertex + vertTo * element->m_byteStride,
                      pSrcVertex + vertFrom * otherElement->m_byteStride, numBytes);
    }
}
}   // namespace ns_hkxVertexBuffer_copyVertex

// @f4 0x141ab53a0
namespace ns_hkxVertexBuffer_VertexData_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0xc];
    int m38; // +0x38
    uint8_t pad3c[0xc];
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
};


int hkxVertexBuffer_VertexData_clear(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    apArg1->m28 = 0;
    apArg1->m38 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    return 0;
}
}   // namespace ns_hkxVertexBuffer_VertexData_clear

// @f4 0x141ab53d0
namespace ns_hkxVertexBuffer_VertexData_setSize {
// src: PC_PDB_2019 0x141ab53d0
class hkMemoryAllocator { public: virtual void Slot0(); };
struct hkResult { int res; hkResult() : res(0) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayRaw {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

static inline void setSizeRaw(hkArrayRaw* a, int newSize, int elemSize)
{
    int cap = a->m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int dbl = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, a, newSize < dbl ? dbl : newSize, elemSize);
    }
    a->m_size = newSize;
}

struct VertexData {
    hkArrayRaw m_vectorData;
    hkArrayRaw m_floatData;
    hkArrayRaw m_uint32Data;
    hkArrayRaw m_uint16Data;
    hkArrayRaw m_uint8Data;
    unsigned int m_numVerts;
    unsigned int m_vectorStride;
    unsigned int m_floatStride;
    unsigned int m_uint32Stride;
    unsigned int m_uint16Stride;
    unsigned int m_uint8Stride;

};

void hkxVertexBuffer_VertexData_setSize(VertexData* self, int n)
{
    self->m_numVerts = n;
    setSizeRaw(&self->m_uint8Data, self->m_uint8Stride * n, 1);
    setSizeRaw(&self->m_uint16Data, (self->m_uint16Stride * n) >> 1, 2);
    setSizeRaw(&self->m_uint32Data, (self->m_uint32Stride * n) >> 2, 4);
    setSizeRaw(&self->m_floatData, (self->m_floatStride * n) >> 2, 4);
    setSizeRaw(&self->m_vectorData, (self->m_vectorStride * n) >> 2, 4);
}
}   // namespace ns_hkxVertexBuffer_VertexData_setSize

// @f4 0x141ab5550
namespace ns_hkxVertexBuffer_VertexData_expandBy {
// src: PC_PDB_2019 0x141ab5550
struct VertexData
{
    hkArray<float> m_vectorData;            // 0x00
    hkArray<float> m_floatData;             // 0x10
    hkArray<unsigned int> m_uint32Data;     // 0x20
    hkArray<unsigned short> m_uint16Data;   // 0x30
    hkArray<unsigned char> m_uint8Data;     // 0x40
    unsigned int m_numVerts;                // 0x50
    unsigned int m_vectorStride;            // 0x54
    unsigned int m_floatStride;             // 0x58
    unsigned int m_uint32Stride;            // 0x5c
    unsigned int m_uint16Stride;            // 0x60
    unsigned int m_uint8Stride;             // 0x64
};

void hkxVertexBuffer_VertexData_expandBy(VertexData* self, int n)
{
    self->m_numVerts += n;
    self->m_uint8Data.expandBy(self->m_uint8Stride * n);
    self->m_uint16Data.expandBy(self->m_uint16Stride * n / 2);
    self->m_uint32Data.expandBy(self->m_uint32Stride * n / 4);
    self->m_floatData.expandBy(self->m_floatStride * n / 4);
    self->m_vectorData.expandBy(self->m_vectorStride * n / 4);
}
}   // namespace ns_hkxVertexBuffer_VertexData_expandBy

// @f4 0x141ab5770
namespace ns_hkxVertexDescription_ElementDecl_ctor_hkxVertexBuffer {
extern uint8_t str_empty[];
extern void hkStringPtr_ctor_char(uint64_t, uint64_t);

uint32_t * hkxVertexDescription_ElementDecl_ctor_hkxVertexBuffer(uint32_t *argument1)
{
  *argument1 = 0;
  *(uint64_t *)(argument1 + 1) = 0;
  hkStringPtr_ctor_char((uint64_t)(argument1 + 4), (uint64_t)(str_empty));
  return argument1;
}
}   // namespace ns_hkxVertexDescription_ElementDecl_ctor_hkxVertexBuffer

// @f4 0x141ab57a0
namespace ns_hkxVertexBuffer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkxVertexBuffer : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ab57a0 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkxVertexBuffer::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkxVertexBuffer_operator_delete

// @f4 0x141ab58a0
namespace ns_hkArrayBase_unsigned_short_expandBy {
struct LocalHashSlot;
struct HashTable;

struct HashSlot
{
    uint32_t value;
};

struct Table
{
    uint16_t* data;
    int size;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,HashTable*,int,int);

uint16_t* hkArrayBase_unsigned_short_expandBy(Table* table, void* key, int delta)
{
    const int index = table->size;
    const int count = table->count & 0x3FFFFFFF;
    int needed = index + delta;

    if (count < needed)
    {
        const int doubled = count * 2;
        HashSlot slot;
        if (needed < doubled)
            needed = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)&slot, key, (HashTable*)table, needed, 2);
    }

    uint16_t* data = table->data;
    table->size += delta;
    return data + index;
}
}   // namespace ns_hkArrayBase_unsigned_short_expandBy

// @f4 0x141ab5990
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_unsigned_short_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[2]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_unsigned_short_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_unsigned_short_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 2);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_expandBy
