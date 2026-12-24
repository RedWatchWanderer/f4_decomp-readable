// Functions of Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ebc3e0
namespace ns_hclMeshBoneDeformOperator_buildTriangleTransforms {
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    __forceinline static hkMonitorStream& getInstance();
    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

struct hclVectorBuffer
{
    hkVector4f* m_bufferStart;
    unsigned int m_stride;
    unsigned char m_type;
    unsigned int m_numElements;
};

struct hclTriangleBuffer
{
    const unsigned short* m_indices;
    unsigned int m_numTriangles;
    unsigned short m_format;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclMeshBoneDeformOperator
{
private:
    void _buildTriangleTransforms(
        const hclBuffer& inputMesh,
        hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const;
};

// src: PC_PDB_2019 0x141ebc3e0
void hclMeshBoneDeformOperator::_buildTriangleTransforms(
    const hclBuffer& inputMesh,
    hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBuild Triangle Transforms";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclVectorBuffer& posBuf = inputMesh.m_positions;
    const hclTriangleBuffer& triBuf = inputMesh.m_triangles;
    const unsigned int numTriangles = triBuf.m_numTriangles;
    const hkVector4f* positions = posBuf.m_bufferStart;
    const unsigned short* indices = triBuf.m_indices;
    for (unsigned int i = 0; i < numTriangles; ++i)
    {
        const hkVector4f& v0 = positions[*indices++];
        const hkVector4f& v1 = positions[*indices++];
        const hkVector4f& v2 = positions[*indices++];
        hkMatrix4f& transform = triangleTransforms[i];
        hkVector4f center;
        center.setAdd(v0, v1);
        center.add(v2);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(v0, center);
        hkVector4f edge1;
        edge1.setSub(v1, center);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        transform.setCols(edge0, edge1, normal, center);
        transform.resetFourthRow();
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace ns_hclMeshBoneDeformOperator_buildTriangleTransforms
