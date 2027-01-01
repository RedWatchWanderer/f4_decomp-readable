// Functions of Havok/common/scenedata/mesh/hkxVertexDescription in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac3260  Havok/common/scenedata/mesh/hkxVertexDescription.cpp:13
// src: PC_PDB_2019 0x141ac3260  hkxVertexDescription::hkxVertexDescription(hkFinishLoadedObjectFlag f)
struct hkxVertexDescription_ctor
{
    hkxVertexDescription_ctor();
};

hkxVertexDescription_ctor::hkxVertexDescription_ctor()
{
}

// @f4 0x141ac3270  Havok/common/scenedata/mesh/hkxVertexDescription.cpp:16
// src: PC_PDB_2019 0x141ac3270
struct hkxVertexDescription {
  struct ElementDecl {
    unsigned int m_byteOffset;
    unsigned short m_type;
    unsigned short m_usage;
    unsigned int m_byteStride;
    unsigned char m_numElements;
    char pad[11];
    bool operator==(const ElementDecl& o) const {
      return m_type == o.m_type && m_usage == o.m_usage && m_byteOffset == o.m_byteOffset
          && m_byteStride == o.m_byteStride && m_numElements == o.m_numElements;
    }
  };
  ElementDecl* m_data;
  int m_size;
  int m_decls_m_capacityAndFlags;
  bool operator==(const hkxVertexDescription& other) const;
};
bool hkxVertexDescription::operator==(const hkxVertexDescription& other) const
{
  if (m_size == other.m_size) {
    for (int i = 0; i < m_size; i++) {
      if (!(m_data[i] == other.m_data[i])) return false;
    }
    return true;
  }
  return false;
}

// @f4 0x141ac32e0  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141ac32e0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor
{
    hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor();
};

hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor::hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor()
{
}

// @f4 0x141ac32f0  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141ac32f0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkxVertexDescription_ElementDecl_ctor
{
    hkArrayBase_hkxVertexDescription_ElementDecl_ctor();
};

hkArrayBase_hkxVertexDescription_ElementDecl_ctor::hkArrayBase_hkxVertexDescription_ElementDecl_ctor()
{
}

// @f4 0x141ac3300  Havok/common/base/types/hkBaseTypes.h:771
namespace ns_hkEnum_hkxVertexDescription_DataType_unsigned_short_operator_ne {
struct hkEnum_hkxVertexDescription_DataType_unsigned_short;
struct hkBool;

struct hkEnum_hkxVertexDescription_DataType_unsigned_short
{
    unsigned short m_storage; // +0x0
};

struct hkBool
{
    unsigned char m_bool; // +0x0
};


hkBool* hkEnum_hkxVertexDescription_DataType_unsigned_short_operator_ne(hkEnum_hkxVertexDescription_DataType_unsigned_short* apArg1, hkBool* apArg2, unsigned short e)
{
    apArg2->m_bool = (apArg1->m_storage != e);
    return apArg2;
}
}   // namespace ns_hkEnum_hkxVertexDescription_DataType_unsigned_short_operator_ne

// @f4 0x141ac3310  Havok/common/base/types/hkBaseTypes.h:771
namespace ns_hkEnum_hkxVertexDescription_DataUsage_unsigned_short_operator_ne {
struct hkEnum_hkxVertexDescription_DataUsage_unsigned_short;
struct hkBool;

struct hkEnum_hkxVertexDescription_DataUsage_unsigned_short
{
    unsigned short m_storage; // +0x0
};

struct hkBool
{
    unsigned char m_bool; // +0x0
};


hkBool* hkEnum_hkxVertexDescription_DataUsage_unsigned_short_operator_ne(hkEnum_hkxVertexDescription_DataUsage_unsigned_short* apArg1, hkBool* apArg2, unsigned short e)
{
    apArg2->m_bool = (apArg1->m_storage != e);
    return apArg2;
}
}   // namespace ns_hkEnum_hkxVertexDescription_DataUsage_unsigned_short_operator_ne
