// Functions of Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141e26140
namespace ns_hclGatherAllVerticesOperator_execute_simd_PN {
struct hclVectorBuffer
{
    hkVector4f* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint8 uiUnknown0C; // meaning unknown
    hkUint32 uiUnknown10; // meaning unknown
};

struct hclTriangleBuffer
{
    void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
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
};

class hclOperator : public hkReferencedObject
{
    hkStringPtr uiUnknown10; // meaning unknown
    hkUint32 uiUnknown18; // meaning unknown
};

class hclGatherAllVerticesOperator : public hclOperator
{
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;

protected:
    void _execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26140
void hclGatherAllVerticesOperator::_execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int count = m_vertexInputFromVertexOutput.getSize();
    const hkVector4f* positions = meshIn.m_positions.uiUnknown00;
    const hkVector4f* normals = meshIn.m_normals.uiUnknown00;
    const hkUint8 positionStride = meshIn.m_positions.uiUnknown0C;
    const hkUint8 normalStride = meshIn.m_normals.uiUnknown0C;
    hkVector4f* outPositions = meshOut.m_positions.uiUnknown00;
    hkVector4f* outNormals = meshOut.m_normals.uiUnknown00;

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    const hkUint8 outPositionStride = meshOut.m_positions.uiUnknown0C;
    const hkUint8 outNormalStride = meshOut.m_normals.uiUnknown0C;
    for (unsigned int i = 0; i < count; ++i)
    {
        const int vertex = m_vertexInputFromVertexOutput[i];
        if (vertex >= 0)
        {
            const hkVector4f* position = hkAddByteOffset(positions, vertex * positionStride);
            transform.transformPosition(*position, *outPositions);
            const hkVector4f* normal = hkAddByteOffset(normals, vertex * normalStride);
            transform.transformDirection(*normal, *outNormals);
        }
        outPositions = hkAddByteOffset(outPositions, outPositionStride);
        outNormals = hkAddByteOffset(outNormals, outNormalStride);
    }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_simd_PN

// @f4 0x141e26340
namespace ns_hclGatherAllVerticesOperator_execute_float_P {
// Buffer member names below are inferred from setup and use.
struct hclVectorBuffer
{
    hkVector4f* vectors;
    hkUint32 numVectors;
    hkUint8 strideBytes;
    hkUint32 bufferFlags;
};

struct hclTriangleBuffer
{
    void* triangles;
    hkUint32 numTriangles;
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
};

class hclOperator : public hkReferencedObject
{
    hkStringPtr operatorName; // Inferred from construction with the operator name.
    hkUint32 operatorKind; // Inferred from the CPU dispatcher.
};

class hclGatherAllVerticesOperator : public hclOperator
{
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkBool m_gatherNormals;
    hkBool m_partialGather;

protected:
    void _execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26340
void hclGatherAllVerticesOperator::_execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int count = m_vertexInputFromVertexOutput.getSize();
    const hkUint8* inPositions = reinterpret_cast<const hkUint8*>(meshIn.m_positions.vectors);
    const hkUint8 inStride = meshIn.m_positions.strideBytes;
    hkUint8* outPositions = reinterpret_cast<hkUint8*>(meshOut.m_positions.vectors);
    const hkUint8 outStride = meshOut.m_positions.strideBytes;

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    for (unsigned int i = 0; i < count; ++i)
    {
        const int input = m_vertexInputFromVertexOutput[i];
        if (input >= 0)
        {
            const float* source = reinterpret_cast<const float*>(inPositions + input * inStride);
            hkVector4f position;
            position.set(source[0], source[1], source[2], 0.0f);
            transform.transformPosition(position, position);
            float* target = reinterpret_cast<float*>(outPositions);
            target[0] = position(0);
            target[1] = position(1);
            target[2] = position(2);
        }
        outPositions += outStride;
    }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_float_P

// @f4 0x141e264f0
namespace ns_hclGatherAllVerticesOperator_execute_float_PN {
struct hclVectorBuffer {
  void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  unsigned m_flags;
};
struct hclTriangleBuffer {
  const void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
  hclVectorBuffer m_positions;
  hclTriangleBuffer m_triangles;
  hclVectorBuffer m_normals, m_tangents, m_biTangents;
  hkMatrix4f m_worldFromMesh, m_meshFromWorld;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
protected:
  hkStringPtr m_name;
  hkEnum<hclOperatorType, unsigned> m_type;
};
class hclGatherAllVerticesOperator : public hclOperator {
protected:
  hkArray<short> m_vertexInputFromVertexOutput;
  void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
};

// src: PC_PDB_2019 0x141e264f0
void hclGatherAllVerticesOperator::_execute_float_PN(const hclBuffer &meshIn,
                                                     const hclBuffer &meshOut) const {
  const char *positions = static_cast<const char *>(meshIn.m_positions.m_bufferStart);
  const char *normals = static_cast<const char *>(meshIn.m_normals.m_bufferStart);
  hkUint8 positionStride = meshIn.m_positions.m_stride, normalStride = meshIn.m_normals.m_stride;
  char *outPosition = static_cast<char *>(meshOut.m_positions.m_bufferStart);
  char *outNormal = static_cast<char *>(meshOut.m_normals.m_bufferStart);
  hkUint8 outPositionStride = meshOut.m_positions.m_stride, outNormalStride = meshOut.m_normals.m_stride;
  hkMatrix4f outputFromInput;
  outputFromInput.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
  unsigned count = m_vertexInputFromVertexOutput.getSize();
  for (unsigned i = 0; i < count; ++i) {
    int input = m_vertexInputFromVertexOutput[i];
    if (input >= 0) {
      const float *p = reinterpret_cast<const float *>(positions + input * positionStride);
      hkVector4f position, transformed;
      position.set(p[0], p[1], p[2], 0.0f);
      outputFromInput.transformPosition(position, transformed);
      float *destPosition = reinterpret_cast<float *>(outPosition);
      destPosition[0] = transformed(0);
      destPosition[1] = transformed(1);
      destPosition[2] = transformed(2);

      const float *n = reinterpret_cast<const float *>(normals + input * normalStride);
      hkVector4f normal;
      normal.set(n[0], n[1], n[2], 0.0f);
      outputFromInput.transformDirection(normal, transformed);
      float *destNormal = reinterpret_cast<float *>(outNormal);
      destNormal[0] = transformed(0);
      destNormal[1] = transformed(1);
      destNormal[2] = transformed(2);
    }
    outPosition += outPositionStride;
    outNormal += outNormalStride;
  }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_float_PN

// @f4 0x141e26760
namespace ns_hclOperator_ctor_hclOperatorType {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned int u18;
};

extern void* hclOperator_vftable[];
void hkStringPtr_ctor_char(void*, unsigned int);

Object* hclOperator_ctor_hclOperatorType(Object* apThis, unsigned int auiArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_ctor_char(&apThis->k10, 0);
	apThis->u18 = (unsigned int)auiArg1;
	return apThis;
}
}   // namespace ns_hclOperator_ctor_hclOperatorType
