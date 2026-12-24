// Functions of Havok/common/base/math/vector/hkFourTransposedPointsf in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141802600
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkFourTransposedPointsf_copyVertexData {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x141802600
void hkFourTransposedPointsf_copyVertexData(const hkVector4f* src, int numVerts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& pointsOut)
{
    int vertexCount = numVerts;
    const int numTransposed = (vertexCount + 3) >> 2;
    const int numFull = numVerts >> 2;
    const int oldSize = pointsOut.getSize();
    pointsOut.expandBy(numTransposed);
    hkFourTransposedPointsf* __restrict out = pointsOut.begin() + oldSize;
    for (int i = 0; i < numFull; ++i)
    {
        hkVector4f v0 = src[0];
        hkVector4f v1 = src[1];
        hkVector4f v2 = src[2];
        hkVector4f v3 = src[3];
        _MM_TRANSPOSE4_PS(v0.m_quad, v1.m_quad, v2.m_quad, v3.m_quad);
        out[i].m_vertices[0] = v0;
        out[i].m_vertices[1] = v1;
        out[i].m_vertices[2] = v2;
        src += 4;
    }
    const int remainder = numVerts - numFull * 4;
    hkVector4f verts[4];
    if (remainder)
    {
        for (int i = 0; i < remainder; ++i)
            verts[i] = src[i];
        for (ptrdiff_t i = remainder; i < 4; ++i)
            verts[i] = src[remainder - 1];
        hkVector4f v0 = verts[0];
        hkVector4f v1 = verts[1];
        hkVector4f v2 = verts[2];
        hkVector4f v3 = verts[3];
        _MM_TRANSPOSE4_PS(v0.m_quad, v1.m_quad, v2.m_quad, v3.m_quad);
        out[numFull].m_vertices[0] = v0;
        out[numFull].m_vertices[1] = v1;
        out[numFull].m_vertices[2] = v2;
    }
}
}   // namespace ns_hkFourTransposedPointsf_copyVertexData
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141802c70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkFourTransposedPointsf_set {
// src: PC_PDB_2019 0x141802c70
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Common/Base/Math/Vector/hkFourTransposedPointsf.inl (set);
// HK_TRANSPOSE4f from Common/Base/Math/Types/Sse/hkSseMathTypes.h expands to _MM_TRANSPOSE4_PS.
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdInternal (release), used for logic only.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf
{
public:
    void set(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4fParameter vD);

public:
    hkVector4f m_vertices[3];
};

void hkFourTransposedPointsf::set(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4fParameter vD)
{
    hkVector4f v0 = vA;
    hkVector4f v1 = vB;
    hkVector4f v2 = vC;
    hkVector4f v3 = vD;

    _MM_TRANSPOSE4_PS(v0.m_quad, v1.m_quad, v2.m_quad, v3.m_quad);

    m_vertices[0] = v0;
    m_vertices[1] = v1;
    m_vertices[2] = v2;
}
}   // namespace ns_hkFourTransposedPointsf_set
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
