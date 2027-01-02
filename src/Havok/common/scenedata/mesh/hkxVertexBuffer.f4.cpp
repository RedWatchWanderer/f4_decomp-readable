// Functions of Havok/common/scenedata/mesh/hkxVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>

// @f4 0x141ab4ba0  Havok/common/scenedata/mesh/hkxVertexBuffer.cpp:55
namespace ns_hkxVertexBuffer_setNumVertices {
class hkxVertexDescription {
public:
  enum DataType { HistoryLine, HKX_DT_UINT8, HKX_DT_INT16, HKX_DT_UINT32, HKX_DT_FLOAT };
  struct ElementDecl {
    unsigned m_byteOffset;
    unsigned short m_type, m_usage;
    unsigned m_byteStride;
    unsigned char m_numElements;
    hkStringPtr m_channelID;
    ElementDecl()
        : m_byteOffset(0), m_type(HistoryLine), m_usage(0), m_byteStride(0),
          m_channelID("") {}
  };
  hkArray<ElementDecl> m_decls;
  bool operator==(const hkxVertexDescription &) const;
};
class hkxVertexBuffer : public hkReferencedObject {
public:
  struct VertexData {
    hkArray<float> m_vectorData, m_floatData;
    hkArray<unsigned> m_uint32Data;
    hkArray<unsigned short> m_uint16Data;
    hkArray<unsigned char> m_uint8Data;
    unsigned m_numVerts, m_vectorStride, m_floatStride, m_uint32Stride,
        m_uint16Stride, m_uint8Stride;
    void clear();
  } m_data;
  hkxVertexDescription m_desc;
  void setNumVertices(int, const hkxVertexDescription &);
};
// src: PC_PDB_2019 0x141ab4ba0
void hkxVertexBuffer::setNumVertices(int n,
                                     const hkxVertexDescription &format) {
  if (unsigned(n) == m_data.m_numVerts && format == m_desc)
    return;
  m_desc.m_decls.clear();
  m_data.clear();
  for (int i = 0; i < format.m_decls.getSize(); ++i) {
    const hkxVertexDescription::ElementDecl &from = format.m_decls[i];
    hkxVertexDescription::ElementDecl &to = m_desc.m_decls.expandOne();
    to.m_type = from.m_type;
    to.m_usage = from.m_usage;
    to.m_numElements = from.m_numElements;
    to.m_channelID = from.m_channelID;
    switch (from.m_type) {
    case hkxVertexDescription::HKX_DT_UINT8:
      to.m_byteOffset = m_data.m_uint8Stride;
      m_data.m_uint8Stride += from.m_numElements * 1;
      break;
    case hkxVertexDescription::HKX_DT_INT16:
      to.m_byteOffset = m_data.m_uint16Stride;
      m_data.m_uint16Stride += from.m_numElements * 2;
      break;
    case hkxVertexDescription::HKX_DT_UINT32:
      to.m_byteOffset = m_data.m_uint32Stride;
      m_data.m_uint32Stride += from.m_numElements * 4;
      break;
    case hkxVertexDescription::HKX_DT_FLOAT:
      if (from.m_numElements == 3 || from.m_numElements == 4) {
        to.m_byteOffset = m_data.m_vectorStride;
        m_data.m_vectorStride += 16;
      } else if (from.m_numElements < 3) {
        to.m_byteOffset = m_data.m_floatStride;
        m_data.m_floatStride += from.m_numElements * 4;
      }
      break;
    }
  }
  for (int i = 0; i < m_desc.m_decls.getSize(); ++i) {
    hkxVertexDescription::ElementDecl &to = m_desc.m_decls[i];
    const hkxVertexDescription::ElementDecl &from = format.m_decls[i];
    switch (to.m_type) {
    case hkxVertexDescription::HKX_DT_UINT8:
      to.m_byteStride = m_data.m_uint8Stride;
      break;
    case hkxVertexDescription::HKX_DT_INT16:
      to.m_byteStride = m_data.m_uint16Stride;
      break;
    case hkxVertexDescription::HKX_DT_UINT32:
      to.m_byteStride = m_data.m_uint32Stride;
      break;
    case hkxVertexDescription::HKX_DT_FLOAT:
      if (from.m_numElements == 3 || from.m_numElements == 4)
        to.m_byteStride = m_data.m_vectorStride;
      else if (from.m_numElements < 3)
        to.m_byteStride = m_data.m_floatStride;
      break;
    }
  }
  m_data.m_numVerts = n;
  m_data.m_uint8Data.setSize(m_data.m_uint8Stride * n / 1);
  m_data.m_uint16Data.setSize(m_data.m_uint16Stride * n / 2);
  m_data.m_uint32Data.setSize(m_data.m_uint32Stride * n / 4);
  m_data.m_floatData.setSize(m_data.m_floatStride * n / 4);
  m_data.m_vectorData.setSize(m_data.m_vectorStride * n / 4);
}
}   // namespace ns_hkxVertexBuffer_setNumVertices

// @f4 0x141ab56f0  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkxVertexDescription_ElementDecl {

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void construct(Type* elements, int count, hkTrait::TraitBool<0>);
};


class hkxVertexDescription
{
public:
    enum DataType { HKX_DT_NONE = 0 };
    enum DataUsage { HKX_DU_NONE = 0 };

    struct ElementDecl
    {
        ElementDecl() : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE),
                        m_byteStride(0), m_channelID("") {}

        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        hkStringPtr m_channelID;
    };
};

// src: PC_PDB_2019 0x141ab56f0
template <>
void hkArrayUtil::construct<hkxVertexDescription::ElementDecl>(
    hkxVertexDescription::ElementDecl* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkxVertexDescription::ElementDecl;
}
}   // namespace ns_hkArrayUtil_construct_hkxVertexDescription_ElementDecl

// @f4 0x141ab5830
namespace ns_hkxVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);




// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// Describes the layout of the vertices in a vertex buffer.  src: PC_PDB_2019
class hkxVertexDescription {
public:
    hkxVertexDescription();
    ~hkxVertexDescription();

    char m_decls[16];
};

// A vertex buffer: the vertex data and the description of its layout.  src: PC_PDB_2019
class hkxVertexBuffer : public hkReferencedObject {
public:
    // The vertex data, one array per element type.
    class VertexData {
    public:
        VertexData();
        ~VertexData();

        char m_storage[0x68];
    };

    hkxVertexBuffer() {}

    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hkxVertexBuffer* object = static_cast<hkxVertexBuffer*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hkxVertexBuffer) : object->m_memSize);
    }

    VertexData m_data;
    hkxVertexDescription m_desc;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x141ab5830
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hkxVertexBuffer>(void*);
}   // namespace ns_hkxVertexBuffer_scalar_deleting_dtor

// @f4 0x141ab5910  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_expandOne {
typedef unsigned short hkUint16;
class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE = 0
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0
    };

    struct ElementDecl
    {
        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID("")
        {
        }

        unsigned int               m_byteOffset;
        hkEnum<DataType, hkUint16>  m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        unsigned int               m_byteStride;
        unsigned char              m_numElements;
        hkStringPtr                m_channelID;
    };
};
}   // namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_expandOne
template ns_hkArrayBase_hkxVertexDescription_ElementDecl_expandOne::hkxVertexDescription::ElementDecl& hkArrayBase<ns_hkArrayBase_hkxVertexDescription_ElementDecl_expandOne::hkxVertexDescription::ElementDecl>::_expandOne(hkMemoryAllocator&);

// @f4 0x141ab5a00  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkxVertexDescription {
typedef unsigned short hkUint16;
class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE = 0
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0
    };

    struct ElementDecl
    {
        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID("")
        {
        }

        unsigned int               m_byteOffset;
        hkEnum<DataType, hkUint16>  m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        unsigned int               m_byteStride;
        unsigned char              m_numElements;
        hkStringPtr                m_channelID;
    };
};
}   // namespace ns_hkArray_expandOne_hkxVertexDescription
template ns_hkArray_expandOne_hkxVertexDescription::hkxVertexDescription::ElementDecl& hkArray<ns_hkArray_expandOne_hkxVertexDescription::hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::expandOne();
