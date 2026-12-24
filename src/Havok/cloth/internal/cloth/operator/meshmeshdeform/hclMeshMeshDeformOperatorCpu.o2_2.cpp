// Functions of Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eb3c40
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_meshMesDeformGeneric_FloatMeshMeshDeformOutput_EmptyMeshMeshDeformOutput {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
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

class hclMeshMeshDeformOperator
{
public:
    struct TriangleVertexPair
    {
        hkVector4f m_localPosition;
        hkVector4f m_localNormal;
        hkUint16 m_triangleIndex;
        hkReal m_weight;
    };
};

struct hclMeshMeshDeformParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    const unsigned short* m_influenceStartPerVertex;
};

struct hclMeshMeshDeformBlendParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    hkUint32 m_numInfluences;
};

class FloatMeshMeshDeformOutput
{
public:
    static __forceinline void store(void* __restrict dst, hkVector4fParameter v)
    {
        v.store3(static_cast<hkFloat32*>(dst));
    }

    static __forceinline void prefetch(const void* ptr)
    {
        hkMath::prefetch128(ptr);
    }
};

class EmptyMeshMeshDeformOutput
{
public:
    static __forceinline void store(void* __restrict, hkVector4fParameter)
    {
    }

    static __forceinline void prefetch(const void*)
    {
    }
};

template <typename PosOutput, typename NormalOutput>
static __forceinline void blendGeneric(
    const hclMeshMeshDeformBlendParameters& parameters,
    void* __restrict outPosition,
    void* __restrict outNormal)
{
    hkVector4f posAcc;
    posAcc.setZero();
    hkVector4f normalAcc;
    normalAcc.setZero();

    const hkMatrix4f* triangleTransforms = parameters.m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* influence = parameters.m_influences;
    hkUint32 numInfluences = parameters.m_numInfluences;

    for (hkUint32 i = 0; i < numInfluences; ++i)
    {
        hkMath::prefetch128(influence + 1);
        const hkMatrix4f& transform = triangleTransforms[influence->m_triangleIndex];

        hkVector4f transformedPos;
        transform.transformPosition(influence->m_localPosition, transformedPos);

        hkVector4f transformedNormal;
        transform.transformDirection(influence->m_localNormal, transformedNormal);

        // Q14: unaligned load4 + runtime getComponent(0) produces the masked movups + shufps/orps broadcast
        hkVector4f weightVec;
        weightVec.load4(&influence->m_weight);
        hkSimdFloat32 weight = weightVec.getComponent(0);

        transformedPos.mul(weight);
        posAcc.add(transformedPos);
        transformedNormal.mul(weight);
        normalAcc.add(transformedNormal);

        ++influence;
    }

    PosOutput::store(outPosition, posAcc);

    hkVector4f normalizedNormal = normalAcc;
    normalizedNormal.fastNormalize3();
    NormalOutput::store(outNormal, normalizedNormal);
}

template <typename PosOutput, typename NormalOutput>
void _meshMesDeformGeneric(const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer)
{
    char* __restrict posPtr = static_cast<char*>(buffer.m_positions.m_bufferStart);
    char* __restrict normalPtr = static_cast<char*>(buffer.m_normals.m_bufferStart);
    hkUint32 posStride = buffer.m_positions.m_stride;
    hkUint32 numVertices = buffer.m_positions.m_numElements;
    hkUint32 normalStride = buffer.m_normals.m_stride;
    const hkMatrix4f* triangleTransforms = parameters.m_triangleTransforms;

    for (hkUint32 i = 0; i < numVertices; ++i)
    {
        PosOutput::prefetch(posPtr + 4 * posStride);
        NormalOutput::prefetch(normalPtr + 4 * normalStride);

        hkUint32 start = parameters.m_influenceStartPerVertex[i];
        hkUint32 end = parameters.m_influenceStartPerVertex[i + 1];
        int numInfluences = static_cast<int>(end) - static_cast<int>(start);
        if (numInfluences > 0)
        {
            // Q14: passing blend parameters through the inlined helper emits the unsigned test/je inner loop guard
            hclMeshMeshDeformBlendParameters blendParams;
            blendParams.m_triangleTransforms = triangleTransforms;
            blendParams.m_influences = &parameters.m_influences[start];
            blendParams.m_numInfluences = static_cast<hkUint32>(numInfluences);
            blendGeneric<PosOutput, NormalOutput>(blendParams, posPtr, normalPtr);
        }

        posPtr += posStride;
        normalPtr += normalStride;
    }
}

// src: PC_PDB_2019 0x141eb3c40
template void _meshMesDeformGeneric<FloatMeshMeshDeformOutput, EmptyMeshMeshDeformOutput>(
    const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer);
}   // namespace ns_meshMesDeformGeneric_FloatMeshMeshDeformOutput_EmptyMeshMeshDeformOutput
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141eb3d60
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_meshMesDeformGeneric_SimdMeshMeshDeformOutput_SimdMeshMeshDeformOutput {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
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

class hclMeshMeshDeformOperator
{
public:
    struct TriangleVertexPair
    {
        hkVector4f m_localPosition;
        hkVector4f m_localNormal;
        hkUint16 m_triangleIndex;
        hkReal m_weight;
    };
};

struct hclMeshMeshDeformParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    const unsigned short* m_influenceStartPerVertex;
};

struct hclMeshMeshDeformBlendParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    hkUint32 m_numInfluences;
};

class SimdMeshMeshDeformOutput
{
public:
    static __forceinline void store(void* __restrict dst, hkVector4fParameter v)
    {
        // Q14: direct hkVector4f store matches the transformDirection operand order and aligned movaps store
        *static_cast<hkVector4f*>(dst) = v;
    }

    static __forceinline void prefetch(const void* ptr)
    {
        hkMath::prefetch128(ptr);
    }
};

template <typename PosOutput, typename NormalOutput>
static __forceinline void blendGeneric(
    const hclMeshMeshDeformBlendParameters& parameters,
    void* __restrict outPosition,
    void* __restrict outNormal)
{
    hkVector4f posAcc;
    posAcc.setZero();
    hkVector4f normalAcc;
    normalAcc.setZero();

    const hkMatrix4f* triangleTransforms = parameters.m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* influence = parameters.m_influences;
    hkUint32 numInfluences = parameters.m_numInfluences;

    for (hkUint32 i = 0; i < numInfluences; ++i)
    {
        hkMath::prefetch128(influence + 1);
        const hkMatrix4f& transform = triangleTransforms[influence->m_triangleIndex];

        hkVector4f transformedPos;
        transform.transformPosition(influence->m_localPosition, transformedPos);

        hkVector4f transformedNormal;
        transform.transformDirection(influence->m_localNormal, transformedNormal);

        // Q14: unaligned load4 + runtime getComponent(0) produces the masked movups + shufps/orps broadcast
        hkVector4f weightVec;
        weightVec.load4(&influence->m_weight);
        hkSimdFloat32 weight = weightVec.getComponent(0);

        // Q14: mul then add on pos before normal matches the movaps/mulps/addps accumulation schedule
        transformedPos.mul(weight);
        posAcc.add(transformedPos);
        transformedNormal.mul(weight);
        normalAcc.add(transformedNormal);

        ++influence;
    }

    PosOutput::store(outPosition, posAcc);

    // Q14: normalizing a local copy preserves normalAcc in xmm7 and keeps mulps xmm1, xmm7 / movaps [r9], xmm1
    hkVector4f normalizedNormal = normalAcc;
    normalizedNormal.fastNormalize3();
    NormalOutput::store(outNormal, normalizedNormal);
}

template <typename PosOutput, typename NormalOutput>
void _meshMesDeformGeneric(const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer)
{
    char* __restrict posPtr = static_cast<char*>(buffer.m_positions.m_bufferStart);
    char* __restrict normalPtr = static_cast<char*>(buffer.m_normals.m_bufferStart);
    hkUint32 posStride = buffer.m_positions.m_stride;
    hkUint32 numVertices = buffer.m_positions.m_numElements;
    hkUint32 normalStride = buffer.m_normals.m_stride;
    const hkMatrix4f* triangleTransforms = parameters.m_triangleTransforms;

    for (hkUint32 i = 0; i < numVertices; ++i)
    {
        PosOutput::prefetch(posPtr + 4 * posStride);
        NormalOutput::prefetch(normalPtr + 4 * normalStride);

        hkUint32 start = parameters.m_influenceStartPerVertex[i];
        hkUint32 end = parameters.m_influenceStartPerVertex[i + 1];
        int numInfluences = static_cast<int>(end) - static_cast<int>(start);
        if (numInfluences > 0)
        {
            // Q14: passing blend parameters through the inlined helper emits the unsigned test/je inner loop guard
            hclMeshMeshDeformBlendParameters blendParams;
            blendParams.m_triangleTransforms = triangleTransforms;
            blendParams.m_influences = &parameters.m_influences[start];
            blendParams.m_numInfluences = static_cast<hkUint32>(numInfluences);
            blendGeneric<PosOutput, NormalOutput>(blendParams, posPtr, normalPtr);
        }

        posPtr += posStride;
        normalPtr += normalStride;
    }
}

// src: PC_PDB_2019 0x141eb3d60
template void _meshMesDeformGeneric<SimdMeshMeshDeformOutput, SimdMeshMeshDeformOutput>(
    const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer);
}   // namespace ns_meshMesDeformGeneric_SimdMeshMeshDeformOutput_SimdMeshMeshDeformOutput
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
