// Functions of Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e36a60
namespace ns_hclSkinOperator_ctor_void {
// src: PC_PDB_2019 0x141e36a60 (declaration types; members are read and written at byte offsets)

extern uint8_t hclOperator_vftable[];
extern uint8_t hclSkinOperator_vftable[];
extern uint8_t string_2311[];
uint8_t* hkStringPtr_ctor_char(uint8_t*, uint8_t*);
uint8_t* hkStringPtr_operator_assign_char(uint8_t*, uint8_t*);

uint64_t hclSkinOperator_ctor(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)hclOperator_vftable;
    hkStringPtr_ctor_char((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 8;
    *(uint64_t*)(a0) = (uint64_t)hclSkinOperator_vftable;
    ((uint16_t*)((uint8_t*)(a0 + 0x2c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x2c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x28) = 0;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x38) = 0;
    ((uint16_t*)((uint8_t*)(a0 + 0x3c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x3c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x4c) = 0x80000000u;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint16_t*)(a0 + 0x5c))[0] = (uint16_t)0x0; ((uint16_t*)((uint8_t*)(a0 + 0x5c) + 2))[0] = (uint16_t)0x8000;
    *(uint64_t*)(a0 + 0x64) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x6c) = 0;
    hkStringPtr_operator_assign_char((a0 + 0x10), string_2311);
    *(uint32_t*)(a0 + 0x60) = 0x1010101;
    return (uint64_t)a0;
}
}   // namespace ns_hclSkinOperator_ctor_void

// @f4 0x141e36c30
namespace ns_hclSkinOperator_spuElfsSupported {
class hclSkinOperator;

unsigned int hclSkinOperator_spuElfsSupported(const hclSkinOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclSkinOperator_spuElfsSupported

// @f4 0x141e36c40
namespace ns_hclSkinOperator_spuSupported {
unsigned char* hclSkinOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclSkinOperator_spuSupported

// @f4 0x141e36c50
namespace ns_hclSkinOperator_getBufferUsage {
struct hclBufferUsage {
    enum Component : int { POSITION, NORMAL, TANGENT, BITANGENT };
};

class hclBufferUsageTracker {
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
    void flagVertexWritten(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

class hclOperator : public hkReferencedObject {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const = 0;

private:
    hkStringPtr m_name;
    unsigned int m_type;
    unsigned int m_operatorID;
};

class hclSkinOperator : public hclOperator {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const;

private:
    struct BoneInfluence {
        hkUint16 m_boneIndex;
        hkUint16 m_weight;
    };

    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<hkUint16> m_boneInfluenceStartPerVertex;
    hkArray<hkUint16> m_transformSubset;
    hkArray<hkMatrix4f> m_inverseBindPose;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBitangents;
    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_transformSetIndex;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
};

// src: PC_PDB_2019 0x141e36c50
void hclSkinOperator::getBufferUsage(hclBufferUsageTracker& tracker) const
{
    for (hkUint16 vertex = m_startVertex; vertex < m_endVertex + 1; ++vertex) {
        const hkLong offset = static_cast<hkLong>(vertex) - m_startVertex;
        const hkUint16* influenceStarts = m_boneInfluenceStartPerVertex.begin();
        const int influenceCount = influenceStarts[offset + 1] - influenceStarts[offset];
        if (influenceCount == 0)
            continue;
        if (m_skinPositions) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::POSITION);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::POSITION);
        }
        if (m_skinNormals) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::NORMAL);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::NORMAL);
        }
        if (m_skinTangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::TANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::TANGENT);
        }
        if (m_skinBitangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::BITANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::BITANGENT);
        }
    }
}
}   // namespace ns_hclSkinOperator_getBufferUsage

// @f4 0x141e36d80
namespace ns_hclSkinOperator_getTransformSetUsage {
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t* codes;
    int count;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint32_t unk6c;
};

void hclTransformSetUsageTracker_flagTransformRead(void* context, uint32_t value, uint32_t code, uint8_t flag);

void hclSkinOperator_getTransformSetUsage(Owner* owner, void* context)
{
    for (int index = 0; index < owner->count; ++index)
    {
        uint8_t code = owner->codes[index * 2];
        hclTransformSetUsageTracker_flagTransformRead(context, owner->unk6c, code, 0);
    }
}
}   // namespace ns_hclSkinOperator_getTransformSetUsage

// @f4 0x141e4eaf0
namespace ns_hclSkinOperator_executeCpu_DualQuaternionSkinning {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char string_92[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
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

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class DualQuaternionSkinning;

void hclBuffer_operator_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_hclSkinOperatorCpu_13(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_14(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_15(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_16(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_17(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_18(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_19(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_20(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_21(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_22(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_23(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_24(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4eaf0
template <>
void hclSkinOperator::executeCpu<DualQuaternionSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_operator_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_operator_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_hclSkinOperatorCpu_13(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_hclSkinOperatorCpu_14(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_15(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_16(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_hclSkinOperatorCpu_17(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_18(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_19(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_hclSkinOperatorCpu_20(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_21(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_22(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_hclSkinOperatorCpu_23(parameters);
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_24(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = string_92;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace ns_hclSkinOperator_executeCpu_DualQuaternionSkinning

// @f4 0x141e4ee90
namespace ns_hclSkinOperator_executeCpu_LinearBlendSkinning {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char string_92[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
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

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class LinearBlendSkinning;

void hclBuffer_operator_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_hclSkinOperatorCpu(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_2(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_3(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_4(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_5(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_6(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_7(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_8(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_9(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_10(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_11(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_12(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4ee90
template <>
void hclSkinOperator::executeCpu<LinearBlendSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_operator_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_operator_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_hclSkinOperatorCpu(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_hclSkinOperatorCpu_2(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_3(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_4(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_hclSkinOperatorCpu_5(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_6(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_7(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_hclSkinOperatorCpu_8(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_9(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_10(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_hclSkinOperatorCpu_11(parameters);
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_12(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = string_92;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace ns_hclSkinOperator_executeCpu_LinearBlendSkinning
