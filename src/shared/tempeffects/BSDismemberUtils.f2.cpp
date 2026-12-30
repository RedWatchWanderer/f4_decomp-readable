// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14029b800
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
struct NiColorA {
    float x, y, z, w;
};
struct NiPoint2 {
    float u, v;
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
    NiColorA color, boneWeights;
    NiPoint3A position, normal, tangent, bitangent;
    __declspec(align(16)) NiPoint2 uv, uv2;
    __declspec(align(16)) BoneIndices bones;
    __declspec(align(16)) VertexIndex sourceIndex, meshIndex;
    __declspec(align(16)) float attribute;

    VertexData() {
        color = NiColorA_WHITE;
        {
            NiColorA zero = {0.0f, 0.0f, 0.0f, 0.0f};
            boneWeights = zero;
        }
        bitangent.direction = NiPoint3_ZERO;
        tangent = bitangent;
        normal = bitangent;
        position = bitangent;

        uv = uv2 = NiPoint2_ZERO;
        memset(bones.components, 0, sizeof(bones.components));
        memset(&attribute, 0, sizeof(attribute));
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
    NiPoint3 normal;
    float distance;
};
extern SplittingPlane *NiPlane_ctor_NiPoint3(SplittingPlane *, const NiPoint3 &, const NiPoint3 &);
extern float BSDismember_EdgePlaneIntersect(const SplittingPlane &, const VertexData &, const VertexData &,
                           VertexData &);
extern void BSDismember_StoreTriData(VertexData &, VertexData &, VertexData &, MeatCapData &,
                          unsigned char);
extern void BSDismember_VertexData_dtor(VertexData *);
static inline FaceKey faceOf(const VertexData &a, const VertexData &b, const VertexData &c) {
    return (((FaceKey(c.sourceIndex) << 16) | b.sourceIndex) << 16) | a.sourceIndex;
}
static inline VertexIndex lower(VertexIndex a, VertexIndex b) { return a < b ? a : b; }
static inline VertexIndex higher(VertexIndex a, VertexIndex b) { return a > b ? a : b; }
static inline void reuseEdge(MeatCapData &mesh, unsigned i, const VertexData &a,
                             const VertexData &b, VertexData &result, FaceKey face) {
    if (mesh.edges[i].low == lower(a.sourceIndex, b.sourceIndex) &&
        mesh.edges[i].high == higher(a.sourceIndex, b.sourceIndex)) {
        result.meshIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = face;
            ++mesh.edges[i].count;
        }
    }
}
static inline void reusePosition(MeatCapData &mesh, VertexIndex i, VertexData &result,
                                 float &fraction, float epsilon, const VertexData &a,
                                 const VertexData &b, const VertexData &c) {
    if (result.position.near(mesh.positions[mesh.edges[i].vertex], epsilon)) {
        result.meshIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = faceOf(a, b, c);
            ++mesh.edges[i].count;
        }
        fraction = FLT_MAX;
    }
}

void BSDismember_DoFacePlaneCut(const __m128 &origin, const __m128 &normal, VertexData &a, VertexData &b,
                   VertexData &c, MeatCapData &mesh) {
    __m128 point = origin, direction = normal;
    SplittingPlane plane;
    NiPlane_ctor_NiPoint3(&plane, *reinterpret_cast<const NiPoint3 *>(&direction),
                  *reinterpret_cast<const NiPoint3 *>(&point));
    VertexData ab, bc, ca;
    ab.sourceIndex = bc.sourceIndex = ca.sourceIndex = 0xffff;
    ab.meshIndex = bc.meshIndex = ca.meshIndex = 0xffff;
    const FaceKey face = faceOf(a, b, c);
    for (unsigned i = 0; i < mesh.edgeCount; ++i) {
        reuseEdge(mesh, i, a, b, ab, face);
        reuseEdge(mesh, i, b, c, bc, face);
        reuseEdge(mesh, i, c, a, ca, face);
    }
    float u = FLT_MAX, v = FLT_MAX, w = FLT_MAX;
    if (ab.meshIndex == 0xffff)
        u = BSDismember_EdgePlaneIntersect(plane, a, b, ab);
    if (bc.meshIndex == 0xffff)
        v = BSDismember_EdgePlaneIntersect(plane, b, c, bc);
    if (ca.meshIndex == 0xffff)
        w = BSDismember_EdgePlaneIntersect(plane, c, a, ca);
    for (VertexIndex i = 0; i < mesh.edgeCount; ++i) {
        const float epsilon = 0.01f;
        reusePosition(mesh, i, ab, u, epsilon, a, b, c);
        reusePosition(mesh, i, bc, v, epsilon, a, b, c);
        reusePosition(mesh, i, ca, w, epsilon, a, b, c);
    }
    BSDismember_StoreTriData(a, ab, ca, mesh, 4);
    BSDismember_StoreTriData(ab, b, bc, mesh, 4);
    BSDismember_StoreTriData(ca, bc, c, mesh, 4);
    BSDismember_StoreTriData(ab, bc, ca, mesh, 4);
    if (u != FLT_MAX) {
        mesh.edges[mesh.edgeCount].low = lower(a.sourceIndex, b.sourceIndex);
        mesh.edges[mesh.edgeCount].high = higher(a.sourceIndex, b.sourceIndex);
        mesh.edges[mesh.edgeCount].vertex = ab.meshIndex;
        if (u >= 0 && u <= 1) {
            mesh.edges[mesh.edgeCount].faces[mesh.edges[mesh.edgeCount].count] = faceOf(a, b, c);
            ++mesh.edges[mesh.edgeCount].count;
        }
        ++mesh.edgeCount;
    }
    if (v != FLT_MAX) {
        mesh.edges[mesh.edgeCount].low = lower(b.sourceIndex, c.sourceIndex);
        mesh.edges[mesh.edgeCount].high = higher(b.sourceIndex, c.sourceIndex);
        mesh.edges[mesh.edgeCount].vertex = bc.meshIndex;
        if (v >= 0 && v <= 1) {
            mesh.edges[mesh.edgeCount].faces[mesh.edges[mesh.edgeCount].count] = faceOf(a, b, c);
            ++mesh.edges[mesh.edgeCount].count;
        }
        ++mesh.edgeCount;
    }
    if (w != FLT_MAX) {
        mesh.edges[mesh.edgeCount].low = lower(c.sourceIndex, a.sourceIndex);
        mesh.edges[mesh.edgeCount].high = higher(c.sourceIndex, a.sourceIndex);
        mesh.edges[mesh.edgeCount].vertex = ca.meshIndex;
        if (w >= 0 && w <= 1) {
            mesh.edges[mesh.edgeCount].faces[mesh.edges[mesh.edgeCount].count] = faceOf(a, b, c);
            ++mesh.edges[mesh.edgeCount].count;
        }
        ++mesh.edgeCount;
    }
    BSDismember_VertexData_dtor(&ca);
    BSDismember_VertexData_dtor(&bc);
    BSDismember_VertexData_dtor(&ab);
}
