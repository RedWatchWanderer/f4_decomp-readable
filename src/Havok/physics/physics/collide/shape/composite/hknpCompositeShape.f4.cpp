// Functions of Havok/physics/physics/collide/shape/composite/hknpCompositeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414e2da0
namespace ns_hknpCompositeShape_buildEdgeWeldingMap {
class hknpShape : public hkReferencedObject
{
protected:
    __declspec(align(16)) hkUint16 usUnknown10;
    hkUint8 shapeKeyBitCount;
    hkUint8 ucUnknown13;
    hkReal fUnknown14;
    hkUint64 uiUnknown18;
    void* pUnknown20;
};

namespace hknpSparseCompactMapUtil
{
    struct Entry
    {
        hkUint32 key;
        hkUint32 value;
    };
}

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 uiUnknown00;
    hkUint32 uiUnknown04;
    hkArray<hkUint16> unknownArray08;
    hkArray<T> unknownArray18;

    void buildMap(int, int, int, hknpSparseCompactMapUtil::Entry*, int);
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
public:
    struct EdgeWeld
    {
        hkUint32 m_shapeKey;
        hkUint8 m_edges;
    };

    void buildEdgeWeldingMap(const EdgeWeld* entries, int numEntries);
};

// src: PC_PDB_2019 0x1414e2da0
void hknpCompositeShape::buildEdgeWeldingMap(const EdgeWeld* entries, int numEntries)
{
    if (numEntries == 0)
        return;

    hkArray<hknpSparseCompactMapUtil::Entry> remapedEntries;
    remapedEntries.reserve(numEntries);
    for (int i = 0; i < numEntries; ++i)
    {
        hknpSparseCompactMapUtil::Entry& entry = remapedEntries.expandOne();
        entry.key = entries[i].m_shapeKey >> (sizeof(entries[i].m_shapeKey) * 8 - shapeKeyBitCount);
        entry.value = entries[i].m_edges;
    }

    int secondaryKeyBits = hkMath::max2(shapeKeyBitCount - 5, 2);
    m_edgeWeldingMap.buildMap(shapeKeyBitCount, secondaryKeyBits, 4, remapedEntries.begin(), numEntries);
}
}   // namespace ns_hknpCompositeShape_buildEdgeWeldingMap
