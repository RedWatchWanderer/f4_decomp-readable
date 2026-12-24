// Functions of Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f88550
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_hclObjectSpaceMeshMeshDeformOperatorCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
        void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    void timer(const char *name) {
        if (m_end.val() < m_capacityMinus16.val()) {
            TimerCommand *__restrict entry = reinterpret_cast<TimerCommand *>(m_end.val());
            entry->m_commandAndMonitor = name;
            entry->setTime();
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() { return *hkMonitorStream_m_instance.getData(); }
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
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};

class hclObjectSpaceDeformer {
  public:
    static void _buildCompositeMatricesCpu(const hkMatrix4f &, const hkMatrix4f *__restrict,
                                           const hkMatrix4f *__restrict, unsigned, hkMatrix4f *__restrict);
};

struct MethodIGNORE {};
struct MethodAPPLY {};
struct MethodINVERT {};

class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    enum ScaleNormalBehaviour { IGNORE, APPLY, INVERT };
    unsigned m_inputBufferIdx, m_outputBufferIdx;
    hkEnum<ScaleNormalBehaviour, unsigned> m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    hkArray<hkMatrix4f> m_triangleFromMeshTransforms;
    template <class Method> void _buildTriangleTransforms(const hclBuffer &, hkArray<hkMatrix4f> &) const;

  protected:
    void buildTriangleTransforms(const hclBuffer &, const hkMatrix4f &, hkArray<hkMatrix4f> &) const;
};

// src: PC_PDB_2019 0x141f88550
void hclObjectSpaceMeshMeshDeformOperator::buildTriangleTransforms(
    const hclBuffer &inputMesh, const hkMatrix4f &ouputMeshFromWorld,
    hkArray<hkMatrix4f> &triangleTransforms) const {
    switch (m_scaleNormalBehaviour) {
    case IGNORE:
        _buildTriangleTransforms<MethodIGNORE>(inputMesh, triangleTransforms);
        break;
    case INVERT:
        _buildTriangleTransforms<MethodINVERT>(inputMesh, triangleTransforms);
        break;
    default:
        _buildTriangleTransforms<MethodAPPLY>(inputMesh, triangleTransforms);
        break;
    }

    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtBuild Composite Matrices");
    hkVector4f x, y, z, position;
    inputMesh.m_worldFromMesh.getCols(x, y, z, position);
    hkMatrix4f inputTransform;
    inputTransform.setCols(x, y, z, position);
    hkMatrix4f outputMeshFromInputMesh;
    outputMeshFromInputMesh.setMulAffine(ouputMeshFromWorld, inputTransform);
    hclObjectSpaceDeformer::_buildCompositeMatricesCpu(
        outputMeshFromInputMesh, triangleTransforms.begin(), m_triangleFromMeshTransforms.begin(),
        triangleTransforms.getSize(), triangleTransforms.begin());
    monitor.timer(string_92);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_hclObjectSpaceMeshMeshDeformOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
