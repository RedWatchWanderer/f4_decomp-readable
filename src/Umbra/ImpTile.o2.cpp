// Functions of Umbra/ImpTile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x142904540
namespace ns_Umbra_ImpTile_getClusterIndex {
struct Record {
    int values[9];
};

struct Table {
    char pad34[0x34];
    uint32_t flags;
    uint32_t recordOffset;

    int Umbra_ImpTile_getClusterIndex(int index);
};

// src: PC_PDB_2019 0x142904540
int Table::Umbra_ImpTile_getClusterIndex(int index)
{
    if ((flags & 0xffff0000) == 0)
        return -1;

    Record* records = (Record*)((uint8_t*)this + recordOffset);
    Record record = records[index];
    return record.values[4];
}
}   // namespace ns_Umbra_ImpTile_getClusterIndex

// @f4 0x142904a40
namespace ns_Umbra_ImpTile_getTreeData {
namespace Umbra
{
int Umbra_KDTree_getLUTSize(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_data, 4, getTreeDataDwords());
    }

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(numNodes) >> 2);
    }

    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

class ImpTile
{
 public:
    DataArray getTreeData() const;

 private:
    unsigned char m_header[0x18];
    SerializedTreeData m_viewTree;
};

// src: PDB 1.10.155 0x142904a40 (Umbra::ImpTile::getTreeData)
DataArray ImpTile::getTreeData() const
{
    return m_viewTree.getTreeData(this);
}
}
}   // namespace ns_Umbra_ImpTile_getTreeData
