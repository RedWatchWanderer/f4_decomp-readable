// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <xmmintrin.h>
#include "shared/NiColorA.h"
#include "NiPoint2.h"

// @f4 0x14029b800  shared/tempeffects/BSDismemberUtils.cpp:388
typedef unsigned short VertexIndex;
typedef unsigned __int64 FaceKey;
struct NiPoint3 {
    float x, y, z;
    void operator=(const NiPoint3 &rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
    }
};
struct BoneIndices {
    unsigned char components[4];
};
extern const NiColorA NiColorA_WHITE;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint2 NiPoint2_ZERO;
struct __declspec(align(16)) NiPoint3A {
    NiPoint3 direction;
    float w;
    NiPoint3A &operator=(const NiPoint3A &rhs) {
        _mm_store_ps(&direction.x, _mm_load_ps(&rhs.direction.x));
        return *this;
    }
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3 &p) { direction = p; }
    bool near(const NiPoint3 &p, float epsilon) const {
        NiPoint3A other(p);
        __m128 delta = _mm_sub_ps(_mm_load_ps(&direction.x), _mm_load_ps(&other.direction.x));
        __m128 magnitude = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), delta), delta);
        return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(epsilon))) & 7) == 7;
    }
};
struct VertexData {
    NiColorA Color, BoneWeights;
    NiPoint3A Position, Normal, Binormal, Tangent;
    __declspec(align(16)) NiPoint2 TexCoord0, TexCoord1;
    __declspec(align(16)) BoneIndices uiBoneIndex;
    __declspec(align(16)) VertexIndex uiOriginalIndex, uiMyIndex;
    __declspec(align(16)) float fEyeData;

    VertexData() {
        Color = NiColorA_WHITE;
        {
            NiColorA zero = {0.0f, 0.0f, 0.0f, 0.0f};
            BoneWeights = zero;
        }
        Tangent.direction = NiPoint3_ZERO;
        Binormal = Tangent;
        Normal = Tangent;
        Position = Tangent;

        TexCoord0 = TexCoord1 = NiPoint2_ZERO;
        memset(uiBoneIndex.components, 0, sizeof(uiBoneIndex.components));
        memset(&fEyeData, 0, sizeof(fEyeData));
    }
};
struct EdgeIntersect {
    FaceKey faces[64];
    VertexIndex low, high, vertex, count;
};
struct MeatCapData {
    NiPoint3 positions[2048], normals[2048], tangents[2048], bitangents[2048];
    NiPoint2 uv[2048], uv2[2048];
    NiColorA colors[2048], boneWeights[2048];
    BoneIndices bones[2048];
    float attributes[2048];
    VertexIndex indices[6144], sourceIndices[2048];
    unsigned char vertexWorkspace[0x3a000 - 0x38000];
    EdgeIntersect edges[6144];
    VertexIndex triangleGroups[2048], indexCount, vertexCount;
    unsigned meshState, edgeCount;
};
struct SplittingPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};
extern SplittingPlane *NiPlane_ctor_NiPoint3(SplittingPlane *, const NiPoint3 &, const NiPoint3 &);
extern float BSDismember_EdgePlaneIntersect(const SplittingPlane &, const VertexData &, const VertexData &,
                           VertexData &);
extern void BSDismember_StoreTriData(VertexData &, VertexData &, VertexData &, MeatCapData &,
                          unsigned char);
extern void BSDismember_VertexData_dtor(VertexData *);
static inline FaceKey faceOf(const VertexData &a, const VertexData &b, const VertexData &c) {
    return (((FaceKey(c.uiOriginalIndex) << 16) | b.uiOriginalIndex) << 16) | a.uiOriginalIndex;
}
static inline VertexIndex lower(VertexIndex a, VertexIndex b) { return a < b ? a : b; }
static inline VertexIndex higher(VertexIndex a, VertexIndex b) { return a > b ? a : b; }
static inline void reuseEdge(MeatCapData &mesh, unsigned i, const VertexData &a,
                             const VertexData &b, VertexData &result, FaceKey face) {
    if (mesh.edges[i].low == lower(a.uiOriginalIndex, b.uiOriginalIndex) &&
        mesh.edges[i].high == higher(a.uiOriginalIndex, b.uiOriginalIndex)) {
        result.uiMyIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = face;
            ++mesh.edges[i].count;
        }
    }
}
static inline void reusePosition(MeatCapData &mesh, VertexIndex i, VertexData &result,
                                 float &fraction, float epsilon, const VertexData &a,
                                 const VertexData &b, const VertexData &c) {
    if (result.Position.near(mesh.positions[mesh.edges[i].vertex], epsilon)) {
        result.uiMyIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = faceOf(a, b, c);
            ++mesh.edges[i].count;
        }
        fraction = FLT_MAX;
    }
}

void BSDismember_DoFacePlaneCut(const __m128 &arCutPos, const __m128 &arCutNormal, VertexData &arV0, VertexData &arV1,
                   VertexData &arV2, MeatCapData &apMeatCapData) {
    __m128 p = arCutPos, n = arCutNormal;
    SplittingPlane cutplane;
    NiPlane_ctor_NiPoint3(&cutplane, *reinterpret_cast<const NiPoint3 *>(&n),
                  *reinterpret_cast<const NiPoint3 *>(&p));
    VertexData eV0, eV1, eV2;
    eV0.uiOriginalIndex = eV1.uiOriginalIndex = eV2.uiOriginalIndex = 0xffff;
    eV0.uiMyIndex = eV1.uiMyIndex = eV2.uiMyIndex = 0xffff;
    const FaceKey face = faceOf(arV0, arV1, arV2);
    for (unsigned i = 0; i < apMeatCapData.edgeCount; ++i) {
        reuseEdge(apMeatCapData, i, arV0, arV1, eV0, face);
        reuseEdge(apMeatCapData, i, arV1, arV2, eV1, face);
        reuseEdge(apMeatCapData, i, arV2, arV0, eV2, face);
    }
    float fisect0 = FLT_MAX, fisect1 = FLT_MAX, fisect2 = FLT_MAX;
    if (eV0.uiMyIndex == 0xffff)
        fisect0 = BSDismember_EdgePlaneIntersect(cutplane, arV0, arV1, eV0);
    if (eV1.uiMyIndex == 0xffff)
        fisect1 = BSDismember_EdgePlaneIntersect(cutplane, arV1, arV2, eV1);
    if (eV2.uiMyIndex == 0xffff)
        fisect2 = BSDismember_EdgePlaneIntersect(cutplane, arV2, arV0, eV2);
    for (VertexIndex i = 0; i < apMeatCapData.edgeCount; ++i) {
        const float epsilon = 0.01f;
        reusePosition(apMeatCapData, i, eV0, fisect0, epsilon, arV0, arV1, arV2);
        reusePosition(apMeatCapData, i, eV1, fisect1, epsilon, arV0, arV1, arV2);
        reusePosition(apMeatCapData, i, eV2, fisect2, epsilon, arV0, arV1, arV2);
    }
    BSDismember_StoreTriData(arV0, eV0, eV2, apMeatCapData, 4);
    BSDismember_StoreTriData(eV0, arV1, eV1, apMeatCapData, 4);
    BSDismember_StoreTriData(eV2, eV1, arV2, apMeatCapData, 4);
    BSDismember_StoreTriData(eV0, eV1, eV2, apMeatCapData, 4);
    if (fisect0 != FLT_MAX) {
        apMeatCapData.edges[apMeatCapData.edgeCount].low = lower(arV0.uiOriginalIndex, arV1.uiOriginalIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].high = higher(arV0.uiOriginalIndex, arV1.uiOriginalIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].vertex = eV0.uiMyIndex;
        if (fisect0 >= 0 && fisect0 <= 1) {
            apMeatCapData.edges[apMeatCapData.edgeCount].faces[apMeatCapData.edges[apMeatCapData.edgeCount].count] = faceOf(arV0, arV1, arV2);
            ++apMeatCapData.edges[apMeatCapData.edgeCount].count;
        }
        ++apMeatCapData.edgeCount;
    }
    if (fisect1 != FLT_MAX) {
        apMeatCapData.edges[apMeatCapData.edgeCount].low = lower(arV1.uiOriginalIndex, arV2.uiOriginalIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].high = higher(arV1.uiOriginalIndex, arV2.uiOriginalIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].vertex = eV1.uiMyIndex;
        if (fisect1 >= 0 && fisect1 <= 1) {
            apMeatCapData.edges[apMeatCapData.edgeCount].faces[apMeatCapData.edges[apMeatCapData.edgeCount].count] = faceOf(arV0, arV1, arV2);
            ++apMeatCapData.edges[apMeatCapData.edgeCount].count;
        }
        ++apMeatCapData.edgeCount;
    }
    if (fisect2 != FLT_MAX) {
        apMeatCapData.edges[apMeatCapData.edgeCount].low = lower(arV2.uiOriginalIndex, arV0.uiOriginalIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].high = higher(arV2.uiOriginalIndex, arV0.uiOriginalIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].vertex = eV2.uiMyIndex;
        if (fisect2 >= 0 && fisect2 <= 1) {
            apMeatCapData.edges[apMeatCapData.edgeCount].faces[apMeatCapData.edges[apMeatCapData.edgeCount].count] = faceOf(arV0, arV1, arV2);
            ++apMeatCapData.edges[apMeatCapData.edgeCount].count;
        }
        ++apMeatCapData.edgeCount;
    }
    BSDismember_VertexData_dtor(&eV2);
    BSDismember_VertexData_dtor(&eV1);
    BSDismember_VertexData_dtor(&eV0);
}
