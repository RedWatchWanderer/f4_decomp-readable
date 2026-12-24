// Functions of Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f891f0
#pragma push_macro("g_vectorfConstants")
namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_hclObjectSpaceMeshMeshDeformOperatorCpu_3 {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
};
class hclOperator : public hkReferencedObject {
  public:
    const char *m_name;
    unsigned m_type;
};
struct MethodINVERT {};
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    unsigned m_inputBufferIdx, m_outputBufferIdx, m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f891f0
template <>
void hclObjectSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodINVERT>(
    const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const {
    hkMonitorStream::getInstance().timer("TtBuild Triangle Transforms");
    const unsigned short *indices = static_cast<const unsigned short *>(inputMesh.m_triangles.m_bufferStart);
    const hkVector4f *positions = static_cast<const hkVector4f *>(inputMesh.m_positions.m_bufferStart);
    auto buildTransform = [](hkMatrix4f &frame, const hkVector4f &a, const hkVector4f &b,
                             const hkVector4f &c) {
        hkVector4f center;
        center.setAdd(a, b);
        center.add(c);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f first, second;
        first.setSub(a, center);
        second.setSub(b, center);
        hkVector4f normal;
        normal.setCross(first, second);
        hkSimdFloat32 inverse;
        inverse.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(inverse);
        frame.setCols(first, second, normal, center);
        frame.resetFourthRow();
    };
    const hkArray<unsigned short> &subset = m_inputTrianglesSubset;
    const unsigned count = subset.getSize();
    if (count) {
        const unsigned short *triangle = indices + 3 * subset[0];
        for (unsigned i = 0; i < count; ++i) {
            const hkVector4f &a = positions[triangle[0]];
            const hkVector4f &c = positions[triangle[2]];
            buildTransform(triangleTransforms[i], a, positions[triangle[1]], c);
            triangle = i < count - 1 ? indices + 3 * subset[i + 1] : 0;
        }
    } else {
        const unsigned numTriangles = inputMesh.m_triangles.m_numElements;
        const unsigned short *triangle = indices;
        for (unsigned i = 0; i < numTriangles; ++i) {
            const hkVector4f &a = positions[*triangle++];
            const hkVector4f &b = positions[*triangle++];
            const hkVector4f &c = positions[*triangle++];
            buildTransform(triangleTransforms[i], a, b, c);
        }
    }
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_hclObjectSpaceMeshMeshDeformOperatorCpu_3
#pragma pop_macro("g_vectorfConstants")
